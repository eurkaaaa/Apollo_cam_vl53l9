#!/usr/bin/env python3
"""Add_45 残差相加层的"是否算对"分析。

Add_45: out = Dequantize_32_out_0 + Dequantize_44_out_0   (ONNX float)

两个功能：
  A) PC 端：用 ONNX 把两个输入 + 输出都提升为 graph output，验证 out == in1 + in2，
     并给出三者各自的量化 int8 值域，作为"正常长什么样"的基准。
  B) 板端：把输出 dump 与两个输入 dump 比对（需先用 gen_block_gdb.py --probe-add45
     抓板端两个输入），判定输出更像谁、能否由输入经简单加/量化复现。

用法：
  python add45_probe.py                    # 只做 PC 端模拟（无需板端数据）
  python add45_probe.py --board            # 加做板端比对（需 probe_add45_*.bin）
"""
from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
DEFAULT_ONNX = Path(r"C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx")
DEFAULT_DUMPS = HERE / "dumps"

IN1 = "Dequantize_32_out_0"
IN2 = "Dequantize_44_out_0"
OUT = "Add_45_out_0"


def desc(name: str, a: np.ndarray):
    print(f"  {name:26s} shape={tuple(a.shape)} min={a.min():.6g} max={a.max():.6g} "
          f"mean={a.mean():.6g} std={a.std():.6g} 唯一值~{len(np.unique(a))}")


def main() -> int:
    ap = argparse.ArgumentParser(description="Add_45 加法是否算对的分析")
    ap.add_argument("--onnx", default=str(DEFAULT_ONNX))
    ap.add_argument("--dump-dir", default=str(DEFAULT_DUMPS))
    ap.add_argument("--board", action="store_true", help="加做板端 dump 比对")
    args = ap.parse_args()

    print("=" * 78)
    print("[A] PC 端 ONNX 模拟：验证 Add_45 的加法关系")
    print("=" * 78)
    try:
        from verify_blocks import OnnxReference
        ref = OnnxReference(Path(args.onnx), [IN1, IN2, OUT])
        print(f"  ONNX 张量可用: {ref.found}  缺失: {ref.missing}")
        if ref.missing:
            print("  [warn] 有张量不在 graph，PC 模拟不完整")
    except Exception as e:
        print(f"  [error] ONNX 加载失败: {e}")
        return 2

    # 用板端 E0 输入驱动（与逐层比对同源）
    e0 = Path(args.dump_dir) / "epoch000_Input_2_out_0.bin"
    if not e0.is_file():
        print("  [error] 找不到板端 E0 dump，无法驱动 ONNX")
        return 2
    raw = np.fromfile(str(e0), dtype=np.uint8)
    # 严格按模型声明的 shape / dtype 准备输入（该 ONNX 输入为 uint8）
    shape = [int(x) for x in ref.input_shape]
    dt = np.uint8 if "uint8" in ref.input_type else np.float32
    feed = raw.astype(dt).reshape(shape)
    print(f"  输入: 板端 E0 dump ({raw.size} B) -> shape={shape} dtype={dt.__name__}")

    try:
        out = ref.run(feed)
    except Exception as e:
        print(f"  [error] ONNX 推理失败: {e}")
        return 2

    a1 = out.get(IN1)
    a2 = out.get(IN2)
    ao = out.get(OUT)
    for n, a in [(IN1, a1), (IN2, a2), (OUT, ao)]:
        if a is not None:
            desc(n, a.ravel())
    if a1 is not None and a2 is not None and ao is not None:
        if a1.shape == a2.shape == ao.shape:
            err = np.abs(ao - (a1 + a2))
            print(f"  验证 out == in1 + in2 : max|err|={err.max():.3g} "
                  f"mean|err|={err.mean():.3g}  "
                  f"{'OK' if err.max() < 1e-3 else 'NOT EQUAL'}")
        # 输出与两个输入的相关系数（谁更相近）
        for n, a in [(IN1, a1), (IN2, a2)]:
            if a is not None and ao is not None and a.size == ao.size:
                c = np.corrcoef(a.ravel(), ao.ravel())[0, 1]
                print(f"  corr(OUT, {n}) = {c:.5f}")

    if not args.board:
        print("\n[提示] 加 --board 可用板端 dump 做同样的比对（需先抓 probe_add45_*）")
        return 0

    print("\n" + "=" * 78)
    print("[B] 板端比对：输出更像哪个输入 / 能否复现")
    print("=" * 78)
    dump = Path(args.dump_dir)
    op = dump / "epoch011_Add_45_out_0.bin"
    if not op.is_file():
        print("  [warn] 缺 epoch011_Add_45_out_0.bin")
        return 1
    oo = np.fromfile(str(op), dtype=np.uint8)
    desc("板端 OUT", oo)
    found = {}
    for tag, pat in [("in1", "probe_add45_in1_*.bin"), ("in2", "probe_add45_in2_*.bin")]:
        c = list(dump.glob(pat))
        if c:
            found[tag] = np.fromfile(str(c[0]), dtype=np.uint8)
            desc(f"板端 {tag} {c[0].name}", found[tag])
    if not found:
        print("  [warn] 未找到 probe_add45_in1/in2_*.bin，请先重新生成并上板抓取")
        return 1
    for tag, a in found.items():
        n = min(a.size, oo.size)
        if n == 0:
            continue
        same = (a[:n] == oo[:n]).mean() * 100
        corr = np.corrcoef(a[:n].astype(np.float32), oo[:n].astype(np.float32))[0, 1]
        print(f"  OUT vs {tag}: 逐字节一致 {same:.3f}%  corr={corr:.5f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
