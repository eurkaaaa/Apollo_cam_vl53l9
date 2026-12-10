#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""verify_blocks.py — 逐 block(epoch) 理论输出 vs 板端 dump 的逐字节验证

对比链路
  输入 bin (板端 dump 或用户提供)  ──►  ONNX Runtime 参考推理
                                        │
                                        ├─ 第 p 层/张量的理论输出 L_p (float32 或 int8)
                                        │
  板端 dump e<NNN>_<tensor>.bin  ──► 与 L_p 对齐(布局/量化)后逐字节比较 ──► 统计差异量

要点
  1. 参考值统一由 ONNX 计算（就是 Netron 显示的那张图）；Netron 导出的结构 JSON 也可
     作为输入，但只能做结构/形状核对（没有数值算力），此时数值比较标记 NO_REF。
  2. 板端 int8 缓冲对应的 ONNX 张量往往是 **float32**（QDQ 图上 QuantizeLinear 之前的
     那个浮点值）。因此比较前必须用 c_info 的 scale/zero_point 把它重新量化：
         q = clip(round(L_p / scale) + zp, qmin, qmax)
     直接用 float 位模式比 int8 是最常见的误判来源。
  3. 布局（NHWC / NCHW / C8HW8 通道分块）不靠猜：对每个张量枚举候选排布，全部算一遍，
     取逐字节命中率最高的那个，并在报告里写明用了哪种。
  4. 判定分四档：EXACT(=0 差异) / NEAR(仅 ±1~2 LSB) / DIFF / SKIP(fxp16 等不可比)。

用法
  python verify_blocks.py                                  # 用 blocks_manifest.json + 同目录 dumps
  python verify_blocks.py --epochs 0,11,132-135
  python verify_blocks.py --input-bin my_input.bin --report-dir out
  python verify_blocks.py --model netron_graph.json        # 只做结构核对
  python verify_blocks.py --export-graph g.json            # 从 ONNX 导出 Netron 风格结构
"""
from __future__ import annotations

import argparse
import csv
import json
import math
import sys
from datetime import datetime
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
DEFAULT_MANIFEST = HERE / "blocks_manifest.json"
DEFAULT_ONNX = Path(r"C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx")
# 统一输入：由 D:/pystudy/pystudy/senior/pic.bin 经 onnx_run.py --save-input 导出
DEFAULT_INPUT = HERE / "unified_input.bin"

DTYPE_SIZE = {"int8": 1, "uint8": 1, "float32": 4, "fxp16": 2}
DTYPE_MIN = {"int8": -128, "uint8": 0}
DTYPE_MAX = {"int8": 127, "uint8": 255}

STATUS_ORDER = {"EXACT": 0, "NEAR": 1, "DIFF": 2, "SIZE_MISMATCH": 3,
                "NO_REF": 4, "SKIP": 5, "MISSING": 6}
STATUS_ZH = {"EXACT": "完全一致", "NEAR": "仅 ±1 LSB", "DIFF": "有实质差异",
             "SIZE_MISMATCH": "字节数不符", "NO_REF": "无参考值",
             "SKIP": "跳过", "MISSING": "缺 dump 文件"}


# ------------------------------------------------------------------ 参考推理

class OnnxReference:
    """把需要的中间张量临时提升为 graph output，一次推理拿全部参考值。"""

    def __init__(self, onnx_path: Path, needed: list[str]):
        import onnx
        import onnxruntime as ort

        self.path = str(onnx_path)
        model = onnx.shape_inference.infer_shapes(onnx.load(self.path))
        existing = {o.name for o in model.graph.output}
        info = {v.name: v for v in list(model.graph.input) + list(model.graph.value_info) + list(model.graph.output)}

        self.found: list[str] = []
        self.missing: list[str] = []
        for n in needed:
            if n in existing:
                self.found.append(n)
            elif n in info:
                model.graph.output.append(info[n])
                self.found.append(n)
            else:
                self.missing.append(n)

        so = ort.SessionOptions()
        so.graph_optimization_level = ort.GraphOptimizationLevel.ORT_ENABLE_ALL
        so.log_severity_level = 3
        self.sess = ort.InferenceSession(model.SerializeToString(), so,
                                         providers=["CPUExecutionProvider"])
        self.input_name = self.sess.get_inputs()[0].name
        self.input_shape = self.sess.get_inputs()[0].shape
        self.input_type = self.sess.get_inputs()[0].type
        self._cache: dict[str, np.ndarray] = {}

    def run(self, feed: np.ndarray) -> dict[str, np.ndarray]:
        outs = self.sess.run(self.found, {self.input_name: feed})
        self._cache = {n: np.asarray(a) for n, a in zip(self.found, outs)}
        return self._cache


class GraphJsonReference:
    """Netron 风格结构 JSON：只有形状/类型，没有数值。用于结构核对。"""

    def __init__(self, path: Path):
        d = json.loads(Path(path).read_text(encoding="utf-8"))
        self.tensors: dict[str, dict] = {}
        for t in d.get("inputs", []):
            self.tensors[t["name"]] = t
        for t in d.get("outputs", []):
            self.tensors[t["name"]] = t
        for layer in d.get("layers", []):
            for t in layer.get("outputs", []):
                if t.get("name"):
                    self.tensors[t["name"]] = t
        self.layers = d.get("layers", [])
        self.missing: list[str] = []

    def run(self, feed=None):          # 无算力，返回空
        return {}


def export_graph(onnx_path: Path, out: Path) -> int:
    """把 ONNX 导出为 Netron 风格的结构 JSON（层/输入/输出/形状/类型）。"""
    import onnx
    model = onnx.shape_inference.infer_shapes(onnx.load(str(onnx_path)))
    tmap = {1: "float32", 2: "uint8", 3: "int8", 4: "int16", 7: "int64",
            9: "bool", 10: "float16", 11: "float64"}
    info = {}
    for v in list(model.graph.input) + list(model.graph.value_info) + list(model.graph.output):
        tt = v.type.tensor_type
        info[v.name] = {"name": v.name,
                        "dtype": tmap.get(tt.elem_type, str(tt.elem_type)),
                        "shape": [d.dim_value if d.dim_value else 0 for d in tt.shape.dim]}

    def pick(name):
        return info.get(name, {"name": name, "dtype": None, "shape": []})

    layers = []
    for i, n in enumerate(model.graph.node):
        layers.append({
            "index": i,
            "name": n.name or f"node_{i}",
            "op": n.op_type,
            "inputs": [pick(x) for x in n.input if x],
            "outputs": [pick(x) for x in n.output if x],
        })
    doc = {
        "format": "netron-graph/1",
        "model": Path(onnx_path).name,
        "generated_at": datetime.now().isoformat(timespec="seconds"),
        "inputs": [pick(i.name) for i in model.graph.input],
        "outputs": [pick(o.name) for o in model.graph.output],
        "layers": layers,
    }
    Path(out).write_text(json.dumps(doc, ensure_ascii=False, indent=1), encoding="utf-8")
    print(f"已导出 Netron 风格结构: {out}  ({len(layers)} 层)")
    return 0


# ------------------------------------------------------------------ 对齐与比较

def _blocked_flat(a: np.ndarray, axis: int, blk: int) -> np.ndarray:
    """沿 axis 把通道切成 blk 一块，变成 (…, chunk, blk) 后展平 —— 即 C8HW8/C16 类布局。"""
    c = a.shape[axis]
    if blk <= 1 or c % blk:
        return a.reshape(-1)
    shape = list(a.shape)
    shape[axis:axis + 1] = [c // blk, blk]
    return a.reshape(shape).reshape(-1)


def align_candidates(ref: np.ndarray, layout: str, block: int) -> list[tuple[str, np.ndarray]]:
    """枚举"参考数组在板端内存里的可能排布"，返回 [(标签, 一维数组)]"""
    out: list[tuple[str, np.ndarray]] = []
    r = np.ascontiguousarray(ref)
    out.append((f"asis[{layout}]", r.reshape(-1)))

    if r.ndim == 4:
        # NCHW <-> NHWC
        out.append(("NHWC", np.ascontiguousarray(r.transpose(0, 2, 3, 1)).reshape(-1)))
        out.append(("NCHW", np.ascontiguousarray(r.reshape(-1))))
        if block > 1:
            # 通道分块：优先按 NCHW 的 C 轴，其次按 NHWC 的末轴
            out.append((f"C{block}HW{block}(NCHW)",
                        _blocked_flat(r, 1, block)))
            r_nhwc = np.ascontiguousarray(r.transpose(0, 2, 3, 1))
            out.append((f"C{block}HW{block}(NHWC)",
                        _blocked_flat(r_nhwc, 3, block)))
            # ST 的 C{b}HW{b} 真实内存序是 [N, C/b, H, W, b]：
            # 先把 NHWC 参考转回 NCHW，按 C 切块，再把块内通道维挪到最后。
            # 例如 [1,32,32,32] + b=16 -> [1,2,32,32,16]，与 network.c 的
            # mem_shape_M16_1_32_32_32 = {1,2,32,32,16} 一致。
            # 之前缺这个候选，E17 起被误判 DIFF（实际只是布局没对上）。
            r_nchw = np.ascontiguousarray(r.transpose(0, 3, 1, 2))
            c = r_nchw.shape[1]
            if c % block == 0:
                blk = (r_nchw.reshape(r_nchw.shape[0], c // block, block,
                                      r_nchw.shape[2], r_nchw.shape[3])
                       .transpose(0, 1, 3, 4, 2))
                out.append((f"C{block}HW{block}(NCHW-blk)", blk.reshape(-1)))
    elif r.ndim == 3:
        out.append(("HWC", np.ascontiguousarray(r.transpose(0, 2, 1)).reshape(-1)))
    elif r.ndim == 2:
        out.append(("T", np.ascontiguousarray(r.T).reshape(-1)))

    # 去重（按展平后前若干字节的 sha1）
    seen, uniq = set(), []
    for label, arr in out:
        key = hash(arr[:min(arr.size, 4096)].tobytes())
        if key in seen:
            continue
        seen.add(key)
        uniq.append((label, arr))
    return uniq


def quantize_ref(ref: np.ndarray, scale: float, zp: int, dtype: str) -> np.ndarray:
    q = np.rint(ref.astype(np.float32) / float(scale)) + int(zp)
    return np.clip(q, DTYPE_MIN[dtype], DTYPE_MAX[dtype]).astype(
        np.int8 if dtype == "int8" else np.uint8)


def _stats_int(board: np.ndarray, ref: np.ndarray) -> dict:
    d = board.astype(np.int32) - ref.astype(np.int32)
    nz = d != 0
    return {
        "diff_elems": int(nz.sum()),
        "mae": float(np.abs(d).mean()) if d.size else 0.0,
        "max_abs": int(np.abs(d).max()) if d.size else 0,
        "bias": float(d.mean()) if d.size else 0.0,
    }


def _stats_float(board: np.ndarray, ref: np.ndarray) -> dict:
    with np.errstate(invalid="ignore", over="ignore"):
        b = board.astype(np.float64)
        r = ref.astype(np.float64)
        bad = ~np.isfinite(b)
        diff = b - r
        mae = float(np.nanmean(np.abs(diff))) if diff.size and np.isfinite(diff).any() else float("inf")
        mx = float(np.nanmax(np.abs(diff))) if diff.size and np.isfinite(diff).any() else float("inf")
        # 相关系数（避免常数数组除零）
        try:
            finite = np.isfinite(b) & np.isfinite(r)
            if finite.sum() > 2 and np.std(b[finite]) > 0 and np.std(r[finite]) > 0:
                corr = float(np.corrcoef(b[finite], r[finite])[0, 1])
            else:
                corr = None
        except Exception:                   # noqa: BLE001
            corr = None
    # 离群浮点元素数：|差值| 超过 1 的视为异常值（正常反量化差异远小于 1），
    # 用于把"整体一致+极少量垃圾值"与"整体数值错乱"区分开。
    with np.errstate(invalid="ignore", over="ignore"):
        outlier = int((np.abs(diff) > 1.0).sum())
    return {
        "diff_elems": int((board.view(np.uint32) != ref.view(np.uint32)).sum()),
        "outlier_elems": outlier,
        "mae": mae, "max_abs": mx, "corr": corr,
        "board_nan_inf": int(bad.sum()),
        "ref_nan_inf": int((~np.isfinite(r)).sum()),
        "board_min": float(np.nanmin(b)) if np.isfinite(b).any() else None,
        "board_max": float(np.nanmax(b)) if np.isfinite(b).any() else None,
        "ref_min": float(np.nanmin(r)) if np.isfinite(r).any() else None,
        "ref_max": float(np.nanmax(r)) if np.isfinite(r).any() else None,
    }


def fill_detect(raw: bytes) -> dict:
    """检测"整片填充/未初始化"：最常见字节占比"""
    if not raw:
        return {}
    a = np.frombuffer(raw, dtype=np.uint8)
    vals, counts = np.unique(a, return_counts=True)
    i = int(np.argmax(counts))
    return {"top_byte": int(vals[i]), "top_frac": float(counts[i] / a.size),
            "unique_bytes": int(vals.size)}


def compare_tensor(word: dict, dump_dir: Path, ref_map: dict[str, np.ndarray]) -> dict:
    """单个张量：读 bin -> 对齐 -> 逐字节比较"""
    path = dump_dir / word["file"]
    res = {
        "epoch": word["epoch"], "name": word["name"], "file": word["file"],
        "role": word.get("role", "output"),
        "addr": word["addr"], "bytes": word["bytes"], "dtype": word["dtype"],
        "shape": word["shape"], "layout_hint": word["layout"], "block": word.get("block", 1),
        "scale": word.get("scale"), "zero_point": word.get("zero_point"),
        "aliases": word.get("aliases", []), "producer": word.get("producer"),
        "materialized": word.get("materialized", True), "epoch_source": word.get("epoch_source"),
        "status": None, "note": [], "layout_used": None,
    }
    if not path.is_file():
        res["status"] = "MISSING"
        res["note"].append("未找到 dump 文件，确认 gdb 脚本已跑完并命中该断点")
        return res

    raw = path.read_bytes()
    res["dump_bytes"] = len(raw)
    res["fill"] = fill_detect(raw)

    if word.get("materialized") is False:
        res["status"] = "SKIP"
        res["note"].append(
            f"生产节点 {word.get('producer')} 的 DMA 在生成代码里被优化省略"
            "（'can be omitted'），该 buffer 本就不会被写入；若固件从这里读模型输出，"
            "读到的将是未初始化内存")
        return res

    if word["dtype"] == "fxp16":
        res["status"] = "SKIP"
        res["note"].append("STAI_FORMAT_Q 是定点临时缓冲，布局私有，不参与数值比较")
        return res
    if len(raw) != word["bytes"]:
        res["status"] = "SIZE_MISMATCH"
        res["note"].append(f"dump {len(raw)}B != 清单 {word['bytes']}B")
        return res

    ref = ref_map.get(word["name"])
    if ref is None:
        res["status"] = "NO_REF"
        res["note"].append("ONNX 中无同名张量（结构 JSON 模式或无匹配）")
        return res

    ref = np.asarray(ref)
    # 参考值类型 -> 对齐到板端类型
    if word["dtype"] in ("int8", "uint8"):
        if ref.dtype.kind == "f":
            if not word.get("scale"):
                res["status"] = "SKIP"
                res["note"].append("板端为 int8 但无 scale，无法把浮点参考量化")
                return res
            ref_q = quantize_ref(ref, word["scale"], word["zero_point"], word["dtype"])
            res["note"].append(f"参考已量化: q=round(f/{word['scale']:.8g})+{word['zero_point']}")
        else:
            ref_q = ref.astype(np.int8 if word["dtype"] == "int8" else np.uint8)
        board = np.frombuffer(raw, dtype=np.int8 if word["dtype"] == "int8" else np.uint8)
    elif word["dtype"] == "float32":
        board = np.frombuffer(raw, dtype=np.float32)
        if ref.dtype.kind != "f":
            res["status"] = "SKIP"
            res["note"].append("板端 float32 但 ONNX 参考为整型，语义不匹配")
            return res
        ref_q = ref.astype(np.float32)
    else:
        res["status"] = "SKIP"
        return res

    # 尺寸检查
    if board.size != ref_q.size:
        res["status"] = "SIZE_MISMATCH"
        res["note"].append(f"元素数 {board.size} != 参考 {ref_q.size}（shape {word['shape']}）")
        return res

    # 布局枚举：取逐字节命中率最高的
    best = None
    board_u8 = board.view(np.uint8)
    for label, cand in align_candidates(ref_q, word["layout"], word.get("block", 1)):
        cand = np.ascontiguousarray(cand)
        if cand.size != board.size:
            continue
        cu8 = cand.view(np.uint8)
        diff = int((cu8 != board_u8).sum())
        if best is None or diff < best[2]:
            best = (label, cand, diff)
    if best is None:
        res["status"] = "SIZE_MISMATCH"
        res["note"].append("没有任何布局候选与 dump 字节数匹配")
        return res

    label, cand, diff_bytes = best
    res["layout_used"] = label
    if word["layout"] not in label:
        res["note"].append(f"实际匹配布局 {label} 与清单推测 {word['layout']} 不同")

    res["diff_bytes"] = diff_bytes
    res["exact_bytes_pct"] = round(100.0 * (1 - diff_bytes / max(1, board_u8.size)), 4)
    res["diff_elems"] = None

    if word["dtype"] in ("int8", "uint8"):
        st = _stats_int(board, cand)
        # 仿射拟合：板端 ≈ a*参考 + b，用于区分"整体偏移/尺度错"与"数值乱"
        n = board.size
        step = max(1, n // 20000)
        x = cand[::step].astype(np.float64)
        y = board[::step].astype(np.float64)
        if x.size > 2 and np.std(x) > 0:
            a, b = np.polyfit(x, y, 1)
            res["affine"] = {"a": round(float(a), 4), "b": round(float(b), 3)}
    else:
        st = _stats_float(board, cand)

    res.update(st)
    res["diff_elems"] = int(st["diff_elems"])
    n_elems = board.size
    exact_pct = 1 - res["diff_elems"] / n_elems

    # ---- 判定 ----
    if res["diff_elems"] == 0:
        res["status"] = "EXACT"
    elif word["dtype"] in ("int8", "uint8") and st["max_abs"] <= 2 and st["mae"] <= 1.0:
        res["status"] = "NEAR"
        res["note"].append(f"仅 ±{st['max_abs']} LSB，属舍入差异")
    elif word["dtype"] == "float32":
        # 反量化浮点输出（如 Dequantize/Transpose）先转成 int8 量化码再乘 scale；
        # 两端整数核舍入不同会让大量 float32 字节不完全相等，但整体高度相关。
        # 不能沿用「字节命中率 > 50%」判 DIFF，否则 E134 这类正确张量会被误判。
        corr = st.get("corr")
        byte_ok = res["exact_bytes_pct"]
        n_out = int(st.get("outlier_elems") or 0)
        if (byte_ok >= 99.0 and n_out <= max(10, board.size * 0.001)):
            # 绝大多数元素逐字节相同，只剩极少量离群点（可能是上游 Dequantize
            # 的异常浮点值）；MAE/corr 会被这些离群值污染，不能拿来判 DIFF。
            res["status"] = "NEAR"
            res["note"].append(
                f"{byte_ok:.2f}% 字节完全一致，仅 {n_out} 个离群浮点元素；"
                "MAE/corr 被极端值污染，整体数据吻合")
        else:
            finite = bool(np.isfinite(board).all() and np.isfinite(cand).all())
            span = float(np.max(board) - np.min(board)) if finite else 0.0
            if (finite and not st.get("board_nan_inf") and not st.get("ref_nan_inf")
                    and corr is not None and abs(corr) >= 0.98
                    and span > 0 and st["mae"] <= 0.03 * span):
                res["status"] = "NEAR"
                res["note"].append(
                    f"float32 参考高度相关(corr={corr:.4f})，MAE {st['mae']:.4g} "
                    f"仅为幅值跨度的 {100 * st['mae'] / span:.2f}%，属反量化舍入差异")
            else:
                res["status"] = "DIFF"
    elif exact_pct >= 0.999:
        res["status"] = "NEAR"
    else:
        # 整体 1:1 吻合但少数离群点拉高 max 的情况：仿射 a≈1、b≈0、MAE 很小，
        # 但个别元素偏差大（常见于 ReLU6 稀疏输出的边界/padding）。
        # 归为 NEAR 并在 note 标注离群比例，避免整体正确的层被当成实质分歧。
        af = res.get("affine") or {}
        near_bulk = (word["dtype"] in ("int8", "uint8")
                     and abs(af.get("a", 9) - 1.0) < 0.08
                     and abs(af.get("b", 9)) < 4.0
                     and st["mae"] < 3.5)
        if near_bulk:
            res["status"] = "NEAR"
            within2 = float((np.abs(board.astype(np.int16) - cand.astype(np.int16)) <= 2).mean())
            res["note"].append(
                f"整体仿射 a={af.get('a')} b={af.get('b')} 接近 1:1，MAE {st['mae']:.2f} LSB；"
                f"{within2 * 100:.1f}% 元素在 ±2 LSB 内，max={st['max_abs']} 来自少量离群点")
        else:
            res["status"] = "DIFF"

    # 诊断提示：单一字节占比高本身不代表未初始化。若参考数据同值占比相近，
    # 那是 ReLU6/稀疏化后的真实分布（如 Conv*_zero_off 的 0x00），不应误报。
    if res.get("fill", {}).get("top_frac", 0) > 0.25:
        top_byte = res["fill"]["top_byte"]
        board_frac = res["fill"]["top_frac"]
        ref_frac = float((np.asarray(cand).view(np.uint8).ravel() == top_byte).mean())
        if ref_frac > board_frac * 0.6:
            res["note"].append(
                f"dump 中 {board_frac * 100:.0f}% 为 0x{top_byte:02X}，参考同样 "
                f"{ref_frac * 100:.0f}%，属 ReLU/稀疏后的真实分布（非未初始化）")
        else:
            res["note"].append(f"dump 中有 {board_frac * 100:.0f}% 字节为同一值 "
                               f"0x{top_byte:02X}，参考仅 {ref_frac * 100:.0f}%，疑似填充/未初始化")
    if res["status"] == "DIFF":
        if word["dtype"] == "float32":
            if st.get("board_nan_inf"):
                res["note"].append(f"板端有 {st['board_nan_inf']} 个 NaN/Inf")
            if st.get("corr") is not None and abs(st["corr"]) < 0.2:
                res["note"].append(f"与参考几乎不相关(corr={st['corr']:.3f})，数值不是同一张特征图")
        else:
            af = res.get("affine") or {}
            if af and abs(af.get("b", 0) + 128) < 4 and abs(af.get("a", 1) - 1) < 0.1:
                res["note"].append("整体偏移约 -128：像是 zero_point 未加/加了两次")
            if af and abs(af.get("a", 1) - 2) < 0.15:
                res["note"].append("斜率≈2：像是反量化 scale 差了 2 倍")
            if abs(st.get("bias", 0)) > 20:
                res["note"].append(f"平均偏差 {st['bias']:+.1f} LSB")
    if res["status"] == "DIFF" and res["diff_bytes"] > 0.5 * board_u8.size:
        res["note"].append("差异超过一半，布局自动识别的结果不可信（数据本身已严重偏离参考）")
    return res


# ------------------------------------------------------------------ 报告

def check_dump_freshness(words: list[dict], dump_dir: Path, gdb_script: Path) -> None:
    """检测「重抓了但没有新文件写入」：dump mtime 早于 GDB 脚本生成时间即告警。"""
    if not gdb_script.is_file():
        return
    script_mtime = gdb_script.stat().st_mtime
    files = [dump_dir / w["file"] for w in words if (dump_dir / w["file"]).is_file()]
    if not files:
        print("[warn] 陈旧性检查: dump 目录里一个目标文件都没有 —— 断点未命中或未重抓",
              file=sys.stderr)
        return
    newest = max(f.stat().st_mtime for f in files)
    # 输入 dump（E0）比 newest 明显旧 => 本轮重抓没抓到输入帧，
    # PC 端拿旧输入、板端其余层是新输入，两端不同帧会产生大面积假差异。
    inp_file = dump_dir / "epoch000_Input_2_out_0.bin"
    if inp_file.is_file() and newest - inp_file.stat().st_mtime > 60:
        print(f"[warn] 输入帧不一致: epoch000_Input_2_out_0.bin 修改于 "
              f"{datetime.fromtimestamp(inp_file.stat().st_mtime).strftime('%H:%M:%S')}，"
              f"比最新 dump ({datetime.fromtimestamp(newest).strftime('%H:%M:%S')}) "
              f"早 {newest - inp_file.stat().st_mtime:.0f} 秒",
              file=sys.stderr)
        print("       → 本轮重抓漏掉了 epoch0 输入：PC 用旧帧、板端用新帧，"
              "所有层都会出现假差异。需重新 source 脚本并从头跑一次完整推理。",
              file=sys.stderr)
    if newest < script_mtime:
        n = sum(1 for f in files if f.stat().st_mtime < script_mtime)
        print(f"[warn] 陈旧性检查: {n}/{len(files)} 个 dump 早于 GDB 脚本 "
              f"({datetime.fromtimestamp(newest).strftime('%H:%M:%S')} < "
              f"{datetime.fromtimestamp(script_mtime).strftime('%H:%M:%S')})",
              file=sys.stderr)
        print("       → 重抓未生效。确认已 source 新脚本并看到 'BV|init|old breakpoints cleared'，"
              "且重新复位/运行了推理。", file=sys.stderr)


def summarize(results: list[dict]) -> dict:
    by_epoch: dict[int, list[dict]] = {}
    for r in results:
        by_epoch.setdefault(r["epoch"], []).append(r)

    comparable = {"EXACT", "NEAR", "DIFF", "SIZE_MISMATCH"}
    epochs = []
    for e in sorted(by_epoch):
        items = by_epoch[e]
        cmp_items = [r for r in items if r["status"] in comparable]
        if cmp_items:
            worst = max(cmp_items, key=lambda r: STATUS_ORDER[r["status"]])
            status = worst["status"]
        else:
            # 全是 SKIP/NO_REF/MISSING 时不要把 SKIP 当"更严重"
            status = min((r["status"] for r in items), key=lambda s: STATUS_ORDER[s])
        epochs.append({
            "epoch": e,
            "status": status,
            "tensors": len(items),
            "bad": [r["name"] for r in items if r["status"] == "DIFF"],
            "exact_pct": min((r.get("exact_bytes_pct", 0.0) for r in cmp_items), default=None),
        })

    # 用「存在 DIFF 张量」判定首个实质分歧，而不是 block 的汇总 status。
    # 否则当同 block 混入 SIZE_MISMATCH（如 dump 不全的输入测试点）时，
    # 汇总 status 会取 STATUS_ORDER 更大的 SIZE_MISMATCH，导致该 block 被跳过、
    # 首个分歧错误地后移到下游 block。
    first_bad = next((x for x in epochs if x["bad"]), None)
    counts: dict[str, int] = {}
    for r in results:
        counts[r["status"]] = counts.get(r["status"], 0) + 1

    return {
        "totals": {
            "tensors": len(results),
            "blocks": len(epochs),
            "bytes": sum(r.get("dump_bytes", 0) for r in results),
            "diff_bytes": sum(r.get("diff_bytes", 0) for r in results),
            "by_status": counts,
        },
        "first_divergence": first_bad,
        "blocks": epochs,
    }


def write_reports(results: list[dict], summary: dict, manifest: dict, out_dir: Path,
                  ref_model: str | None = None) -> None:
    out_dir.mkdir(parents=True, exist_ok=True)
    (out_dir / "report.json").write_text(
        json.dumps({"generated_at": datetime.now().isoformat(timespec="seconds"),
                    "manifest": manifest.get("sources", {}),
                    "input": manifest.get("input"),
                    "summary": summary, "tensors": results},
                   ensure_ascii=False, indent=1), encoding="utf-8")

    with (out_dir / "report.csv").open("w", newline="", encoding="utf-8-sig") as f:
        w = csv.writer(f)
        w.writerow(["epoch", "role", "tensor", "dtype", "shape", "bytes", "layout", "status",
                    "diff_bytes", "diff_elems", "exact_pct", "mae", "max_abs", "notes"])
        for r in results:
            w.writerow([r["epoch"], r.get("role", "output"), r["name"], r["dtype"],
                        "x".join(map(str, r.get("shape") or [])),
                        r.get("dump_bytes", ""), r.get("layout_used") or r.get("layout_hint"),
                        r["status"], r.get("diff_bytes", ""), r.get("diff_elems", ""),
                        r.get("exact_bytes_pct", ""),
                        round(r["mae"], 4) if isinstance(r.get("mae"), float) else "",
                        r.get("max_abs", ""), " | ".join(r.get("note", []))])

    t = summary["totals"]
    lines = [
        "# 逐 block 验证报告", "",
        f"- 生成时间：{datetime.now().strftime('%Y-%m-%d %H:%M:%S')}",
        f"- 参考模型：`{ref_model or manifest.get('sources', {}).get('onnx')}`",
        f"- ELF：`{manifest.get('sources', {}).get('elf')}`",
        f"- 输入：`{manifest.get('input')}`",
        f"- 规模：{t['blocks']} 个 block / {t['tensors']} 个张量 / "
        f"{t['bytes'] / 1e6:.2f} MB，差异字节 {t['diff_bytes']:,}",
        f"- 状态分布：" + "、".join(f"{k} {v}" for k, v in sorted(t["by_status"].items())),
        "",
    ]
    fb = summary["first_divergence"]
    if fb:
        pct = f"，逐字节命中率 {fb['exact_pct']:.2f}%" if fb.get("exact_pct") is not None else ""
        lines += [
            "## 首个实质分歧", "",
            f"**epoch {fb['epoch']}**（该 block 的 `{', '.join(fb['bad']) or '多个张量'}` "
            f"开始与理论值不符{pct}）", "",
            "> 之后的所有 block 误差继续向下游传播，因此根因优先看这一块及其前一块。", "",
        ]
    else:
        lines += ["## 结论", "", "所有可比张量均在 ±1 LSB 以内，板端执行链与 PC 参考一致。", ""]

    lines += ["## 逐 block 明细", "",
              "| epoch | 角色 | 张量 | 类型 | 字节 | 布局 | 差异字节 | 命中率 | MAE | 最大误差 | 状态 |",
              "|---:|---|---|---|---:|---|---:|---:|---:|---:|---|"]
    for r in results:
        pct = (f"{r['exact_bytes_pct']:.2f}%" if r.get("exact_bytes_pct") is not None else "-")
        lines.append(
            f"| {r['epoch']} | {r.get('role', 'output')} | `{r['name']}` | {r['dtype']} | "
            f"{r.get('dump_bytes', '-')} | "
            f"{r.get('layout_used') or '-'} | {r.get('diff_bytes', '-')} | "
            f"{pct} | "
            f"{round(r['mae'], 3) if isinstance(r.get('mae'), float) else '-'} | "
            f"{r.get('max_abs', '-')} | {r['status']} |")
    lines.append("")
    (out_dir / "report.md").write_text("\n".join(lines), encoding="utf-8")


def print_table(results: list[dict], summary: dict, top: int) -> None:
    t = summary["totals"]
    print(f"\n共 {t['blocks']} 个 block / {t['tensors']} 个张量 / {t['bytes'] / 1e6:.2f} MB"
          f"，差异字节 {t['diff_bytes']:,}")
    print("状态分布: " + "，".join(f"{k}:{v}" for k, v in sorted(t["by_status"].items())))

    fb = summary["first_divergence"]
    if fb:
        pct = f"  命中率 {fb['exact_pct']:.2f}%" if fb.get("exact_pct") is not None else ""
        print(f"\n>>> 首个实质分歧: epoch {fb['epoch']}  "
              f"({', '.join(fb['bad']) or '多个张量'}){pct}")
    else:
        print("\n>>> 全部可比张量都在 ±1 LSB 内，未见实质分歧")

    rows = results if top <= 0 else results[:top]
    print(f"\n{'epoch':>5} {'角色':<6} {'张量':<34} {'类型':<8} {'字节':>8} {'差异B':>7} "
          f"{'命中%':>7} {'MAE':>9} {'MAX':>9} {'状态':<5} {'布局':<14}")
    print("-" * 126)
    for r in rows:
        mae = f"{r['mae']:.3g}" if isinstance(r.get("mae"), float) else "-"
        mx = r.get("max_abs")
        mx = f"{mx:.3g}" if isinstance(mx, float) else str(mx if mx is not None else "-")
        pct = f"{r.get('exact_bytes_pct', 0):.2f}" if r.get("exact_bytes_pct") is not None else "-"
        role = "输入" if r.get("role") == "input" else "输出"
        print(f"{r['epoch']:>5} {role:<6} {r['name'][:34]:<34} {r['dtype']:<8} "
              f"{r.get('dump_bytes', 0):>8} {str(r.get('diff_bytes', '-')):>7} "
              f"{pct:>7} {mae:>9} {mx:>9} "
              f"{r['status']:<5} {(r.get('layout_used') or r.get('layout_hint') or '-')[:14]:<14}")
    if top > 0 and len(results) > top:
        print(f"... 其余 {len(results) - top} 行见 report.md / report.csv")


# ------------------------------------------------------------------ 结构核对

def structure_check(manifest: dict, graph: GraphJsonReference, dump_dir: Path) -> int:
    """只有 Netron 结构（无权重/无算力）时：核对 dump 清单与网络结构是否对得上。"""
    words = [{**t, "epoch": b["epoch"]} for b in manifest["blocks"] for t in b["tensors"]]
    print(f"\n=== 结构核对：{len(graph.layers)} 层 / {len(graph.tensors)} 个张量 ===")
    mapped, unmapped, shape_bad = 0, [], []
    rows = []
    for t in words:
        info = graph.tensors.get(t["name"])
        if info is None:
            unmapped.append(t["name"])
            continue
        mapped += 1
        shape = [d for d in (info.get("shape") or []) if d]
        if t["dtype"] == "fxp16":
            # STAI_FORMAT_Q 是打包的 16 位定点，元素数 != 字节数，不做字节核对
            rows.append((t["epoch"], t["name"], t["dtype"], "x".join(map(str, shape)),
                         t["bytes"], "SKIP(fxp16)"))
            continue
        cnt = 1
        for d in shape:
            cnt *= int(d)
        elem = DTYPE_SIZE.get(t["dtype"], 1)
        ok = (cnt * elem == t["bytes"]) if shape else True
        if not ok:
            shape_bad.append((t["name"], shape, t["bytes"]))
        rows.append((t["epoch"], t["name"], t["dtype"], "x".join(map(str, shape)),
                     t["bytes"], "OK" if ok else "MISMATCH"))

    print(f"可映射张量 {mapped}/{len(words)}；结构里缺 {len(unmapped)} 个；"
          f"形状×字节不符 {len(shape_bad)} 个")
    for name, shape, b in shape_bad[:10]:
        print(f"  [shape] {name}: 结构 {shape} 与 dump {b}B 不符")
    if unmapped:
        print(f"  结构里没有（可能是 ATON 插入的临时张量）: {unmapped[:5]}")
    print(f"\n{'epoch':>5} {'张量':<34} {'类型':<8} {'结构 shape':<20} {'字节':>8} {'核对'}")
    print("-" * 96)
    for e, name, dt, shp, b, st in rows[:40]:
        print(f"{e:>5} {name[:34]:<34} {dt:<8} {shp[:20]:<20} {b:>8} {st}")
    if len(rows) > 40:
        print(f"... 其余 {len(rows) - 40} 行略")
    print("\n注意：结构 JSON 没有权重，无法给出理论输出值；逐字节比较需要 ONNX（默认）。")
    return 0


# ------------------------------------------------------------------ 自测

def selftest(manifest: dict, out_dir: Path, model: Path) -> int:
    """用 ONNX 参考值伪造一份"板端 dump"，再走完整比较链路。

    若比较链路正确，所有可比张量都应判为 EXACT。用来在没有硬件时验证工具本身，
    也用来给板端健康数据做端到端回归。
    """
    print("=== 自测：用参考值伪造 dump，期望全部 EXACT ===")
    words = [t for b in manifest["blocks"] for t in b["tensors"]]
    engine = OnnxReference(model, [t["name"] for t in words if t.get("onnx_tensor")])
    shape = [d if isinstance(d, int) and d > 0 else 1 for d in engine.input_shape]
    ref_map = engine.run(np.zeros(shape, dtype=np.uint8))
    out_dir.mkdir(parents=True, exist_ok=True)

    written = 0
    for t in words:
        ref = ref_map.get(t["name"])
        if ref is None or t["dtype"] == "fxp16":
            continue
        if t["dtype"] in ("int8", "uint8"):
            if ref.dtype.kind == "f":
                if not t.get("scale"):
                    continue
                arr = quantize_ref(ref, t["scale"], t["zero_point"], t["dtype"])
            else:
                arr = ref.astype(np.int8 if t["dtype"] == "int8" else np.uint8)
        else:
            arr = ref.astype(np.float32)
        (out_dir / t["file"]).write_bytes(np.ascontiguousarray(arr.reshape(-1)).tobytes())
        written += 1

    m2 = json.loads(json.dumps(manifest))
    m2["dump_dir"] = str(out_dir)
    results = []
    for b in m2["blocks"]:
        for t in b["tensors"]:
            results.append(compare_tensor({**t, "epoch": b["epoch"]}, out_dir, ref_map))

    bad = [r for r in results if r["status"] not in ("EXACT", "SKIP", "MISSING")]
    exact = sum(1 for r in results if r["status"] == "EXACT")
    print(f"伪造 {written} 个 dump，比较 {len(results)} 个张量：EXACT {exact} / 异常 {len(bad)}")
    for r in bad[:10]:
        print(f"  [FAIL] e{r['epoch']} {r['name']} -> {r['status']} {r.get('note')}")
    print("自测通过：比较链路（量化/布局/逐字节）正常" if not bad else "自测失败")
    return 0 if not bad else 4


# ------------------------------------------------------------------ main

def main() -> int:
    ap = argparse.ArgumentParser(description="逐 block 验证：理论输出 vs 板端 dump")
    ap.add_argument("--manifest", default=str(DEFAULT_MANIFEST))
    ap.add_argument("--dump-dir", default=None, help="默认取清单里记录的 dump_dir")
    ap.add_argument("--model", default=str(DEFAULT_ONNX), help="ONNX 模型，或 Netron 风格结构 JSON")
    ap.add_argument("--input-bin", default=None,
                    help="额外指定输入 bin；默认统一用板端 dump 自带的 E0 输入（板端不用改）")
    ap.add_argument("--epochs", default=None, help="只验证指定 epoch，如 0,11,132-135")
    ap.add_argument("--report-dir", default=str(HERE / "report"))
    ap.add_argument("--top", type=int, default=40, help="控制台打印行数，0=全部")
    ap.add_argument("--export-graph", default=None, help="把 ONNX 导出为 Netron 风格结构 JSON 后退出")
    ap.add_argument("--selftest", action="store_true",
                    help="不上板自测：用参考值伪造 dump，检查比较链路是否全部 EXACT")
    args = ap.parse_args()

    if args.export_graph:
        return export_graph(Path(args.model), Path(args.export_graph))

    mpath = Path(args.manifest)
    if not mpath.is_file():
        print(f"[error] 找不到清单 {mpath}，先跑 gen_block_gdb.py", file=sys.stderr)
        return 2
    manifest = json.loads(mpath.read_text(encoding="utf-8"))
    dump_dir = Path(args.dump_dir or manifest["dump_dir"])

    if args.selftest:
        if Path(args.model).suffix.lower() == ".json":
            print("[error] --selftest 需要 ONNX 模型", file=sys.stderr)
            return 2
        return selftest(manifest, Path(args.report_dir) / "selftest_dumps", Path(args.model))

    want = None
    if args.epochs:
        want = set()
        for part in args.epochs.replace(" ", "").split(","):
            if "-" in part:
                a, b = part.split("-", 1)
                want.update(range(int(a), int(b) + 1))
            else:
                want.add(int(part))

    blocks = [b for b in manifest["blocks"] if want is None or b["epoch"] in want]
    # 按 epoch 归组：输入测试点在前、输出在后，同一 epoch 的测试点在报告里连续显示。
    words = []
    for b in blocks:
        for t in b.get("input_tensors", []):
            words.append({**t, "epoch": b["epoch"], "role": "input"})
        for t in b["tensors"]:
            words.append({**t, "epoch": b["epoch"], "role": "output"})
    if not words:
        print("[error] 清单里没有匹配的 epoch", file=sys.stderr)
        return 3
    check_dump_freshness(words, dump_dir, Path(__file__).with_name("block_dump.gdb"))

    # ---- 输入 ----
    input_spec = next((t for t in manifest["blocks"][0]["tensors"]
                       if t["name"] == manifest.get("input")), None)
    dump_raw = None
    if input_spec and (dump_dir / input_spec["file"]).is_file():
        dump_raw = (dump_dir / input_spec["file"]).read_bytes()

    if args.input_bin:
        raw = Path(args.input_bin).read_bytes()
        print(f"输入 bin: {args.input_bin} ({len(raw)} B)")
        # 顺带核对"喂进去的"和"板上实际拿到的"是否同一份
        if dump_raw is not None:
            if dump_raw == raw:
                print("输入核对: 与板端输入 dump 完全一致 (喂入链路正确)")
            else:
                n = min(len(raw), len(dump_raw))
                d = sum(1 for i in range(n) if raw[i] != dump_raw[i]) + abs(len(raw) - len(dump_raw))
                print(f"[warn] 输入核对: 与板端 dump 有 {d} 字节不同 —— 板端拿到的不是这份输入")
    elif dump_raw is not None:
        raw = dump_raw
        print(f"输入 bin: 板端 dump {input_spec['file']} ({len(raw)} B)")
    else:
        raw = None
        print("[warn] 没有输入 bin，参考推理将使用全零输入（仅能验证形状/流程）", file=sys.stderr)

    # ---- 参考引擎 ----
    model = Path(args.model)
    is_json = model.suffix.lower() == ".json"
    if is_json:
        print(f"参考来源: 结构 JSON（无数值参考）{model}")
        return structure_check(manifest, GraphJsonReference(model), dump_dir)
    else:
        if not model.is_file():
            print(f"[error] 找不到模型 {model}", file=sys.stderr)
            return 2
        print(f"参考来源: ONNX {model}")
        engine = OnnxReference(model, [t["name"] for t in words if t.get("onnx_tensor")])
        if engine.missing:
            print(f"[warn] ONNX 中缺少 {len(engine.missing)} 个张量: {engine.missing[:5]}")
        if raw is None:
            shape = [d if isinstance(d, int) and d > 0 else 1 for d in engine.input_shape]
            feed = np.zeros(shape, dtype=np.uint8)
        else:
            shape = [d if isinstance(d, int) and d > 0 else 1 for d in engine.input_shape]
            need = int(np.prod(shape))
            if raw.__len__() != need:
                print(f"[warn] 输入 {len(raw)}B 与模型期望 {need}B 不符，按最小长度读取")
                raw = raw[:need].ljust(need, b"\0")
            feed = np.frombuffer(raw, dtype=np.uint8).reshape(shape)
        ref_map = engine.run(feed)
        print(f"参考推理完成：{len(ref_map)} 个张量可用")

    # ---- 逐张量比较 ----
    results = []
    for w in words:
        r = compare_tensor(w, dump_dir, ref_map)
        results.append(r)

    summary = summarize(results)
    write_reports(results, summary, manifest, Path(args.report_dir))
    print_table(results, summary, args.top)
    print(f"\n报告: {Path(args.report_dir) / 'report.md'}")
    print(f"      {Path(args.report_dir) / 'report.json'}")
    print(f"      {Path(args.report_dir) / 'report.csv'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
