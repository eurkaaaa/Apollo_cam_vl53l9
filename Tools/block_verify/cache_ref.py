#!/usr/bin/env python3
"""
cache_ref.py -- 把 PC 端 ONNX 每一层的输出缓存成 .bin，与板端 dump 一一对应。

目的：验证「网络结构没变、只是权重加载失败/错位时，每层输出的数据块大小应
一致，只是内容乱」。缓存后可直接用 fc / 十六进制工具对比两端同层文件。

输出目录（默认 pc_ref_cache/）：
  - epochNNN_TensorName.bin   每层参考值（按板端 dtype/scale/zp 量化）
  - size_check.csv / .md       板端 dump vs PC 端 字节数对照表

布局：
  默认 asis（ONNX 原生展平）。加 --match-board 则用板端 dump 自动挑命中率
  最高的布局存盘，两端同层文件可直接逐字节 fc（注意：若数据本身已乱，
  自动布局探测不可靠，此时以 size_check 的字节数为准）。

用法（必须用 senior venv，系统 python 无 onnxruntime）：
  D:/pystudy/pystudy/senior/venv/Scripts/python.exe cache_ref.py
  D:/pystudy/pystudy/senior/venv/Scripts/python.exe cache_ref.py --match-board
"""
import argparse
import csv
import json
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

# 复用 verify_blocks 的对齐/量化逻辑，保证与比对脚本口径一致
from verify_blocks import (  # noqa: E402
    OnnxReference, align_candidates, quantize_ref, DTYPE_MIN, DTYPE_MAX, DEFAULT_INPUT,
)

DEFAULT_MANIFEST = HERE / "blocks_manifest.json"
DEFAULT_ONNX = Path(r"C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx")
DEFAULT_BOARD = HERE / "dumps"
DEFAULT_OUT = HERE / "pc_ref_cache"


def to_board_array(ref, word):
    """把 ONNX 浮点/整型参考对齐成板端 dtype 的一维数组（asis 布局）。"""
    dtype = word["dtype"]
    ref = np.asarray(ref)
    if dtype in ("int8", "uint8"):
        if ref.dtype.kind == "f":
            scale = word.get("scale")
            if not scale:
                return None, "无 scale，无法量化"
            q = quantize_ref(ref, scale, word.get("zero_point", 0), dtype)
        else:
            q = ref.astype(np.int8 if dtype == "int8" else np.uint8)
    elif dtype == "float32":
        if ref.dtype.kind == "f":
            q = ref.astype(np.float32)
        else:
            return None, "板端 float32 但参考为整型"
    else:
        return None, f"不支持的 dtype {dtype}"
    return np.ascontiguousarray(q).reshape(-1), None


def pick_layout(arr_flat, word, board_raw, dump_dtype_bytes):
    """--match-board：用板端 dump 逐字节命中率挑最佳布局，返回 (布局标签, 一维数组)。"""
    # 重建可 transpose 的 ndarray：从量化后的一维无法还原多维，需重新量化原始 ref
    # 故这里接收的是"已展平"数组，只做 asis；真正的多布局在 main 里用原始 ref 处理。
    return "asis", arr_flat


def main() -> int:
    ap = argparse.ArgumentParser(description="缓存 PC 端 ONNX 各层输出，与板端 dump 对照")
    ap.add_argument("--manifest", default=str(DEFAULT_MANIFEST))
    ap.add_argument("--model", default=str(DEFAULT_ONNX))
    ap.add_argument("--board-dir", default=str(DEFAULT_BOARD),
                    help="板端 dump 目录（用于读输入 + 大小对照）")
    ap.add_argument("--input-bin", default=None,
                    help="额外指定输入 bin；默认统一用板端 dump 自带的 E0 输入（板端不用改）")
    ap.add_argument("--out-dir", default=str(DEFAULT_OUT))
    ap.add_argument("--epochs", default=None, help="只缓存指定 epoch，如 0,2,11,132-135")
    ap.add_argument("--match-board", action="store_true",
                    help="用板端 dump 自动选最佳布局存盘（可直接 fc 比字节）")
    args = ap.parse_args()

    manifest = json.loads(Path(args.manifest).read_text(encoding="utf-8"))
    board_dir = Path(args.board_dir)
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    # ---- 输入 ----
    input_name = manifest.get("input")
    e0_file = None
    for t in manifest["blocks"][0]["tensors"]:
        if t["name"] == input_name:
            e0_file = t["file"]
            break
    if args.input_bin:
        raw = Path(args.input_bin).read_bytes()
        src = args.input_bin
    elif e0_file and (board_dir / e0_file).is_file():
        raw = (board_dir / e0_file).read_bytes()
        src = str(board_dir / e0_file)
    else:
        print("[error] 找不到输入：指定 --input-bin 或确认板端 E0 dump 存在", file=sys.stderr)
        return 2
    print(f"输入: {src} ({len(raw)} B)")

    # ---- 一次推理，拿到所有层输出 ----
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
    words = []
    for b in blocks:
        for t in b["tensors"]:
            words.append({**t, "epoch": b["epoch"]})

    engine = OnnxReference(Path(args.model), [t["name"] for t in words if t.get("onnx_tensor")])
    if engine.missing:
        print(f"[warn] ONNX 中缺 {len(engine.missing)} 个张量: {engine.missing[:5]}")
    shape = [d if isinstance(d, int) and d > 0 else 1 for d in engine.input_shape]
    need = int(np.prod(shape))
    if len(raw) != need:
        print(f"[warn] 输入 {len(raw)}B != 模型期望 {need}B，按最小长度对齐")
        raw = raw[:need].ljust(need, b"\0")
    feed = np.frombuffer(raw, dtype=np.uint8).reshape(shape)
    ref_map = engine.run(feed)
    print(f"参考推理完成: {len(ref_map)} 个张量可用")

    # ---- 逐层缓存 + 大小对照 ----
    rows = []
    saved = 0
    for w in words:
        board_path = board_dir / w["file"]
        board_sz = board_path.stat().st_size if board_path.is_file() else None

        ref = ref_map.get(w["name"])
        if ref is None:
            rows.append((w["epoch"], w["name"], w["dtype"], board_sz, None, "NO_REF", "-"))
            continue
        if w.get("materialized") is False or w["dtype"] == "fxp16":
            rows.append((w["epoch"], w["name"], w["dtype"], board_sz, None, "SKIP", "-"))
            continue

        ref = np.asarray(ref)
        dtype = w["dtype"]
        layout = "asis"

        if args.match_board and board_path.is_file():
            # 用板端 dump 枚举布局，选逐字节命中率最高的（与 verify_blocks 同口径）
            board_raw = board_path.read_bytes()
            bdtype = np.int8 if dtype == "int8" else (np.uint8 if dtype == "uint8" else np.float32)
            bsize = np.dtype(bdtype).itemsize
            board_arr = np.frombuffer(board_raw, dtype=bdtype)
            # 先量化成板端 dtype 的原始多维
            if dtype in ("int8", "uint8"):
                if ref.dtype.kind == "f" and w.get("scale"):
                    refq = quantize_ref(ref, w["scale"], w.get("zero_point", 0), dtype)
                else:
                    refq = ref.astype(bdtype)
            else:
                refq = ref.astype(np.float32)
            best = None
            board_u8 = board_arr.view(np.uint8)
            for label, cand in align_candidates(refq, w["layout"], w.get("block", 1)):
                cand = np.ascontiguousarray(cand)
                if cand.size != board_arr.size:
                    continue
                diff = int((cand.view(np.uint8) != board_u8).sum())
                if best is None or diff < best[1]:
                    best = (label, diff, cand)
            if best is not None:
                layout, _, flat = best[0], best[1], best[2]
                out = np.ascontiguousarray(flat).view(np.uint8).tobytes()
            else:
                out, layout = b"", "NO_LAYOUT_MATCH"
        else:
            flat, err = to_board_array(ref, w)
            if flat is None:
                rows.append((w["epoch"], w["name"], dtype, board_sz, None, "SKIP", err or "-"))
                continue
            out = flat.view(np.uint8).tobytes()

        (out_dir / w["file"]).write_bytes(out)
        saved += 1
        pc_sz = len(out)
        match = "OK" if (board_sz is not None and board_sz == pc_sz) else (
            "NO_BOARD_DUMP" if board_sz is None else "SIZE_DIFF")
        rows.append((w["epoch"], w["name"], dtype, board_sz, pc_sz, match, layout))

    # ---- 报告 ----
    csv_path = out_dir / "size_check.csv"
    with csv_path.open("w", newline="", encoding="utf-8-sig") as f:
        wr = csv.writer(f)
        wr.writerow(["epoch", "tensor", "dtype", "board_bytes", "pc_bytes", "size_match", "layout"])
        wr.writerows(rows)

    ok = sum(1 for r in rows if r[5] == "OK")
    sizediff = sum(1 for r in rows if r[5] == "SIZE_DIFF")
    md = [
        "# PC 端各层输出缓存 -- 大小对照", "",
        f"- 输入：`{src}`",
        f"- 参考模型：`{args.model}`",
        f"- 板端 dump：`{board_dir}`",
        f"- 缓存目录：`{out_dir}`（{saved} 个 .bin）",
        f"- 布局模式：`{'match-board（可直接 fc 比字节）' if args.match_board else 'asis（ONNX 原生展平）'}`",
        "",
        f"**字节数一致 {ok} 层 / 不一致 {sizediff} 层**（其余为 NO_REF / SKIP / 无板端 dump）", "",
        "> 结构没变时字节数应全部一致；若某层 SIZE_DIFF，说明两端对该层的 shape/dtype 认知不同。",
        "> 字节数一致但内容 DIFF，则指向权重内容错位（与权重寻址越界的判断吻合）。", "",
        "| epoch | 张量 | 类型 | 板端字节 | PC字节 | 大小 | 布局 |",
        "|---:|---|---|---:|---:|---|---|",
    ]
    for r in rows:
        md.append(f"| {r[0]} | {r[1]} | {r[2]} | {r[3] if r[3] is not None else '-'} | "
                  f"{r[4] if r[4] is not None else '-'} | {r[5]} | {r[6]} |")
    (out_dir / "size_check.md").write_text("\n".join(md), encoding="utf-8")

    print(f"\n缓存 {saved} 个 .bin -> {out_dir}")
    print(f"字节数一致 {ok} 层 / 不一致 {sizediff} 层")
    print(f"对照表: {csv_path}")
    print(f"        {out_dir / 'size_check.md'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
