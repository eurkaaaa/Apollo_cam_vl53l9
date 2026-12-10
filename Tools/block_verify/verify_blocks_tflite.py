#!/usr/bin/env python3
"""逐 block 验证（量化 tflite 参考版）。

与 verify_blocks.py 的区别：
  - 参考模型不是 ONNX 浮点图，而是 PC 端实际使用的 **量化 tflite**
    D:/STM32/stm32ai-modelzoo/.../ssd_mobilenet_v2_fpnlite_100_256_int8.tflite
  - tflite 中间层本身就是 int8/uint8，与板端 c_info 的 scale/zp 完全一致，
    因此不需要"浮点→手工量化"这一步，避免量化实现差异引入误差。
  - 通过 scale/zero_point + shape 指纹，把 c_info 张量名映射到 tflite tensor index
    （tflite 用 Keras 原名，如 model_1/block_2_add/add，与 c_info 的 Add_45_out_0 不同）。

用法:
  python verify_blocks_tflite.py                 # 全量
  python verify_blocks_tflite.py --epochs 0,2,11 # 只看关键层
  python verify_blocks_tflite.py --report-dir report_tflite
"""
from __future__ import annotations
import argparse
import json
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
DEFAULT_MANIFEST = HERE / "blocks_manifest.json"
DEFAULT_TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")
DEFAULT_CINFO = Path(r"C:\Users\haoli\.stm32cubemx\network_output\network_c_info.json")

from verify_blocks import (compare_tensor, summarize, write_reports, print_table,
                           check_dump_freshness)


def qfreq(d: dict):
    q = d.get("quantization_parameters") or {}
    s, z = q.get("scales"), q.get("zero_points")
    return (np.asarray(s, float) if s is not None else None,
            np.asarray(z, int) if z is not None else None)


def close(a, b, rtol=3e-3):
    return np.allclose(np.asarray(a, float), np.asarray(b, float),
                       rtol=rtol, atol=1e-9)


class TfLiteReference:
    """量化 tflite 参考：用 scale/zp + shape 指纹把 c_info 张量映射到 tflite index。"""

    def __init__(self, tflite_path: Path, cinfo_path: Path):
        from ai_edge_litert.interpreter import Interpreter
        self.path = tflite_path
        self.itp = Interpreter(model_path=str(tflite_path),
                               experimental_preserve_all_tensors=True)
        self.itp.allocate_tensors()
        self.details = self.itp.get_tensor_details()
        self.cinfo = json.load(open(cinfo_path, encoding="utf-8"))
        self.byname = {b["name"]: b for b in self.cinfo["buffers"]}
        self.map: dict[str, int] = {}
        # c_info U8(zp=0) 对应 tflite int8(zp=-128)：读出后需 +128 转成 uint8
        self.u8_offset: set[str] = set()
        self.unmapped: list[str] = []
        inp = self.itp.get_input_details()[0]
        self.input_shape = [int(d) if int(d) > 0 else 1 for d in inp["shape"]]
        self.input_type = "uint8" if inp["dtype"] == np.uint8 else "float32"

    # 显式名称映射：c_info 张量名 -> tflite tensor index。
    # 用于解决 scale/zp/shape 完全相同的 relu6 输出之间的指纹碰撞
    # （如 idx266 Conv1_relu 与 idx267 expanded_conv_depthwise_relu
    #   都是 [1,128,128,32] U8 zp=0 scale=0.02352941，仅靠量化指纹无法区分）。
    NAME_OVERRIDE: dict[str, int] = {
        "Conv2D_14_zero_off_out_10": 266,  # Conv1_relu（第一层卷积 3->32）
        "Conv2D_18_zero_off_out_19": 267,  # expanded_conv_depthwise_relu
        "Conv2D_18_off_bias_out_25": 268,  # expanded_conv_project
        "Conv2D_26_zero_off_out_37": 269,  # block_1_expand_relu
        "Conv2D_30_zero_off_out_46": 271,  # block_1_depthwise_relu
    }

    def _find(self, name: str):
        # 显式映射优先，绕过指纹碰撞
        if name in self.NAME_OVERRIDE:
            idx = self.NAME_OVERRIDE[name]
            for d in self.details:
                if d["index"] == idx:
                    return d
        b = self.byname.get(name)
        if not b:
            return None
        q = b.get("intq") or {}
        cs, cz = q.get("scales"), q.get("offsets")
        shape = b.get("shape")
        fmt = b.get("format")
        cands = []
        for d in self.details:
            ts, tz = qfreq(d)
            sh = list(d["shape"])
            # shape 对齐：tflite NHWC <-> c_info NCHW
            nchw = [sh[0], sh[3], sh[1], sh[2]] if len(sh) == 4 else sh
            shape_ok = (not shape) or (sh == shape) or (nchw == shape)
            if not shape_ok:
                continue
            if cs and ts is not None and len(ts) >= 1:
                if len(ts) == 1 and close([cs[0]], ts) and tz is not None and len(tz) >= 1 \
                        and int(tz[0]) == int(cz[0]):
                    cands.append((0, d))   # scale/zp 精确匹配，最优
                elif (len(ts) == 1 and close([cs[0]], ts) and tz is not None and len(tz) >= 1
                      and fmt == "STAI_FORMAT_U8" and int(cz[0]) == 0
                      and d["dtype"] == np.int8 and int(tz[0]) == -128):
                    # 板端 U8(zp=0) ↔ tflite int8(zp=-128)：同 scale，值相差 128
                    cands.append((1, d))
            elif fmt == "STAI_FORMAT_FLOAT":
                # 板端 float32 优先匹配 tflite 里真正的 float32 张量（rank 0）；
                # 只有 tflite 里没有同 shape 的 float32 时，才退回 int8 + scale/zp 反量化。
                # 否则会被同 shape 的 int8 中间张量抢走（如 E135 Transpose_550 被误配到
                # classes_concat/concat idx465，而正确参考是 idx467 softmax 反量化输出）。
                if d["dtype"] == np.float32:
                    cands.append((0, d))
                elif d["dtype"] == np.int8 and ts is not None:
                    cands.append((2, d))
        if not cands:
            # 退化：仅按 shape + dtype 匹配
            want_dtype = np.int8 if fmt == "STAI_FORMAT_S8" else (
                np.uint8 if fmt == "STAI_FORMAT_U8" else np.int8)
            for d in self.details:
                sh = list(d["shape"])
                nchw = [sh[0], sh[3], sh[1], sh[2]] if len(sh) == 4 else sh
                if d["dtype"] == want_dtype and (sh == shape or nchw == shape):
                    cands.append((3, d))
        cands.sort(key=lambda x: x[0])
        return cands[0][1] if cands else None

    def prepare(self, needed: list[str]):
        for n in needed:
            d = self._find(n)
            if d is not None:
                self.map[n] = d["index"]
                # 记录需要 +128 转换的 U8 张量
                b = self.byname.get(n, {})
                q = b.get("intq") or {}
                cz = q.get("offsets")
                ts, tz = qfreq(d)
                if (b.get("format") == "STAI_FORMAT_U8" and cz
                        and int(cz[0]) == 0 and tz is not None and len(tz)
                        and int(tz[0]) == -128):
                    self.u8_offset.add(n)
            else:
                self.unmapped.append(n)

    def run(self, feed: np.ndarray) -> dict[str, np.ndarray]:
        self.itp.set_tensor(self.itp.get_input_details()[0]["index"],
                            np.ascontiguousarray(feed.astype(np.uint8)))
        self.itp.invoke()
        out = {}
        for name, idx in self.map.items():
            a = np.asarray(self.itp.get_tensor(idx))
            b = self.byname.get(name, {})
            fmt = b.get("format")
            if name in self.u8_offset and a.dtype == np.int8:
                # tflite int8(zp=-128) -> 板端 U8(zp=0)：byte = q + 128
                out[name] = (a.astype(np.int16) + 128).astype(np.uint8)
            elif fmt == "STAI_FORMAT_FLOAT" and a.dtype == np.int8:
                q = a
                det = self.details[idx]
                ts, tz = qfreq(det)
                sc = float(ts[0]) if ts is not None and len(ts) else 1.0
                zp = int(tz[0]) if tz is not None and len(tz) else 0
                out[name] = ((q.astype(np.float32) - zp) * sc).astype(np.float32)
            else:
                out[name] = a
        return out


def main() -> int:
    ap = argparse.ArgumentParser(description="逐 block 验证（量化 tflite 参考版）")
    ap.add_argument("--manifest", default=str(DEFAULT_MANIFEST))
    ap.add_argument("--dump-dir", default=None)
    ap.add_argument("--tflite", default=str(DEFAULT_TFLITE))
    ap.add_argument("--cinfo", default=str(DEFAULT_CINFO))
    ap.add_argument("--input-bin", default=None,
                    help="默认用板端 dump 的 E0 输入（与板端同源）")
    ap.add_argument("--epochs", default=None)
    ap.add_argument("--report-dir", default=str(HERE / "report_tflite"))
    ap.add_argument("--top", type=int, default=40)
    args = ap.parse_args()

    manifest = json.loads(Path(args.manifest).read_text(encoding="utf-8"))
    dump_dir = Path(args.dump_dir or manifest["dump_dir"])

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
    # 按 epoch 归组：输入测试点（Start 断点）在前、输出（End 断点）在后，
    # 同一个 epoch 的三个测试点在报告里连续显示，不被推到列表末尾。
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

    # 输入：默认用板端 E0 dump，保证与板端同源
    ins = next((t for t in manifest["blocks"][0]["tensors"]
                if t["name"] == manifest.get("input")), None)
    if args.input_bin:
        raw = Path(args.input_bin).read_bytes()
        print(f"输入 bin: {args.input_bin} ({len(raw)} B)")
    elif ins and (dump_dir / ins["file"]).is_file():
        raw = (dump_dir / ins["file"]).read_bytes()
        print(f"输入 bin: 板端 dump {ins['file']} ({len(raw)} B)")
    else:
        raw = None
        print("[warn] 没有输入 bin，参考推理将用全零输入", file=sys.stderr)

    print(f"参考模型: 量化 tflite {Path(args.tflite).name}")
    ref = TfLiteReference(Path(args.tflite), Path(args.cinfo))
    needed = sorted({t["name"] for t in words})
    ref.prepare(needed)
    print(f"tflite 张量映射: {len(ref.map)}/{len(needed)} 成功")
    if ref.unmapped:
        print(f"  未映射 {len(ref.unmapped)}: {ref.unmapped[:6]}")

    shape = ref.input_shape
    need = int(np.prod(shape))
    if raw is None:
        feed = np.zeros(shape, np.uint8)
    else:
        if len(raw) != need:
            print(f"[warn] 输入 {len(raw)}B != 期望 {need}B，截断/补齐")
            raw = raw[:need].ljust(need, b"\0")
        feed = np.frombuffer(raw, np.uint8).reshape(shape)
    ref_map = ref.run(feed)
    print(f"参考推理完成: {len(ref_map)} 个张量可用（原生 int8/uint8，无需手工量化）")

    results = [compare_tensor(w, dump_dir, ref_map) for w in words]
    summary = summarize(results)
    out_dir = Path(args.report_dir)
    write_reports(results, summary, manifest, out_dir,
                  ref_model=str(Path(args.tflite)))
    print_table(results, summary, args.top)
    print(f"\n报告: {out_dir / 'report.md'}")
    print(f"      {out_dir / 'report.json'}")
    print(f"      {out_dir / 'report.csv'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
