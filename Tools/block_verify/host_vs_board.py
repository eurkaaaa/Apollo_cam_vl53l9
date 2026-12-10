#!/usr/bin/env python3
"""
host_vs_board.py - 用 PC 上的 ST C-model 逐层比对板端 dump

PC 侧数据来源：bv_runner.exe 跑出的 activations 全量快照
              + 同一次 generate 产出的 network_c_info.json（给 offset/size/format）
板端侧数据来源：GDB 断点 dump 的 epochNNN_<tensor>.bin

与"用 ONNX 当参考"的区别：这里两侧都应该走 ST 的定点实现，不掺杂量化算法差异。

【重要前提 / 2026-12-08 核实】
只有在 bv_runner.exe 是用 **非 --native-float** 的定点 C-model 生成时，本工具才有意义。
当前 host_model/run1_activations.bin 经核实是 float32 位模式（头 16 字节
00 00 00 00 00 00 00 00 60 25 0B 3B ... = IEEE754 小端），即 bv_runner 用了
--native-float 浮点模型；而板端 dump 是 INT8 定点值。两侧实现不同，直接逐字节比
会得到"连输入 E0 都只有 0.25% 一致"的**假 DIFF**，不能作为板端错误的证据。

另外 c_info 的 offset_start 是每个内存池内部偏移（10 个池都从 0 开始），
本工具原来直接拿它索引单块 activations 也是错的。

【正确做法】
要拿到真正的同构参考，必须用不带 --native-float 重新 generate C-model 并重编译
bv_runner；在那之前，本工具输出仅供参考，判读时请先确认 activations 的 dtype：
float32 位模式 → 结果无效。
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

import numpy as np

SUFFIX = re.compile(r"_(output_array|weights_array|input_array|scratch\d*_array)$")
BOARD_FILE = re.compile(r"^epoch(\d+)_(.+)\.bin$")
DTYPE = {"STAI_FORMAT_S8": np.int8, "STAI_FORMAT_U8": np.uint8,
         "STAI_FORMAT_FLOAT": np.float32, "STAI_FORMAT_Q": np.int16}


def load_host(cinfo_path: Path) -> dict[str, dict]:
    d = json.loads(cinfo_path.read_text(encoding="utf-8"))
    out: dict[str, dict] = {}
    for b in d["buffers"]:
        if b.get("is_param") or b.get("size_bytes", 0) <= 0:
            continue
        if b.get("offset_start") is None:
            continue
        key = SUFFIX.sub("", b["name"])
        out[key] = {
            "name": b["name"],
            "offset": int(b["offset_start"]),
            "bytes": int(b["size_bytes"]),
            "dtype": DTYPE.get(b["format"], np.uint8),
            "shape": b.get("shape"),
        }
    return out


def compare(a: np.ndarray, b: np.ndarray) -> dict:
    n = min(a.size, b.size)
    a, b = a[:n], b[:n]
    if a.dtype.kind in "iu":
        diff = int((a.view(np.uint8) != b.view(np.uint8)).sum())
    else:
        diff = int((a.view(np.uint32) != b.view(np.uint32)).sum())
    return {"n": n, "diff": diff, "pct": 100.0 * (1 - diff / n) if n else 0.0}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--host-activations", required=True, help="bv_runner 输出的 *_activations.bin")
    ap.add_argument("--host-cinfo", required=True, help="同一份 generate 的 network_c_info.json")
    ap.add_argument("--board-dir", required=True, help="板端 dump 目录")
    ap.add_argument("--out-json", default=None)
    args = ap.parse_args()

    act = np.fromfile(args.host_activations, dtype=np.uint8)
    host = load_host(Path(args.host_cinfo))
    print(f"PC activations {act.size} B，索引到 {len(host)} 个逻辑张量")

    # 前置检查：float32 C-model (--native-float) 与板端 INT8 dump 不可比。
    # 判据：INT8 模型的输入区开头就是 8 位图像字节（非 0）；float32 模型的
    # 输入区开头是归一化浮点，第一张量前 8 字节常为 0.0f 的位模式 00 00 00 00。
    probe = act[:8]
    first_word_zero = probe.size >= 4 and bytes(probe[:4]) == b"\x00\x00\x00\x00"
    if first_word_zero:
        w = np.frombuffer(bytes(act[8:12]), dtype="<f4")[0] if act.size >= 12 else 0
        print("\n" + "!" * 78)
        print("[致命] activations 输入区开头是 IEEE754 float32 位模式 "
              f"(第 2 个 word ≈ {w:.6g})，说明 bv_runner 用的是 --native-float 浮点模型。")
        print("       板端 dump 是 INT8 定点值，两者实现不同，逐字节比对结果无效。")
        print("       请重新 generate 不带 --native-float 的 C-model 再跑 bv_runner。")
        print("!" * 78 + "\n")

    bdir = Path(args.board_dir)
    rows = []
    for f in sorted(bdir.glob("epoch*_*.bin")):
        m = BOARD_FILE.match(f.name)
        if not m:
            continue
        epoch, tname = int(m.group(1)), m.group(2)
        h = host.get(tname)
        raw = np.frombuffer(f.read_bytes(), dtype=np.uint8)
        if h is None:
            rows.append({"epoch": epoch, "tensor": tname, "bytes": raw.size,
                         "status": "NO_HOST", "pct": None})
            continue
        if h["bytes"] > act.size or h["offset"] + h["bytes"] > act.size:
            rows.append({"epoch": epoch, "tensor": tname, "bytes": raw.size,
                         "status": "OUT_OF_RANGE", "pct": None})
            continue
        seg = act[h["offset"]: h["offset"] + h["bytes"]].view(h["dtype"])
        r = compare(seg.view(np.uint8), raw)
        rows.append({
            "epoch": epoch, "tensor": tname, "bytes": raw.size,
            "host_name": h["name"], "offset": h["offset"],
            "diff": r["diff"], "pct": round(r["pct"], 3),
            "status": "EXACT" if r["diff"] == 0 else ("GOOD" if r["pct"] >= 99 else "DIFF"),
        })

    rows.sort(key=lambda r: r["epoch"])
    print(f"\n{'epoch':>5} {'张量':<32} {'字节':>8} {'差异B':>8} {'一致%':>8}  状态")
    print("-" * 84)
    for r in rows:
        pct = f"{r['pct']:.2f}" if r["pct"] is not None else "-"
        diff = str(r.get("diff", "-"))
        print(f"{r['epoch']:>5} {r['tensor'][:32]:<32} {r['bytes']:>8} {diff:>8} {pct:>8}  {r['status']}")

    matched = [r for r in rows if r["status"] in ("EXACT", "GOOD", "DIFF")]
    bad = [r for r in matched if r["status"] == "DIFF"]
    print(f"\n可比 {len(matched)} 个 | 精确一致 {sum(1 for r in matched if r['status']=='EXACT')} | "
          f"≥99% {sum(1 for r in matched if r['status']=='GOOD')} | 分歧 {len(bad)}")
    if bad:
        f0 = bad[0]
        print(f">>> 首个分歧：epoch {f0['epoch']}  {f0['tensor']}  一致率 {f0['pct']}%")

    if args.out_json:
        Path(args.out_json).write_text(json.dumps(rows, ensure_ascii=False, indent=1), encoding="utf-8")
        print(f"明细已写入 {args.out_json}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
