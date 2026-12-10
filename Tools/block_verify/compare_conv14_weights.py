#!/usr/bin/env python3
"""定点比对第一层卷积 Conv2D_14 的权重：board dump vs raw 文件。

背景：E4 输入（Conv2D_14_zero_off_out_10，第一层卷积输出）判 DIFF，
且「13 个输出通道的结果 = 理论 ch3 的 100% 复制」，怀疑权重在运行时被读串。

本脚本只做一件事：从 board_weights.bin（GDB dump 的 0x71000000 整片）里
抠出 Conv2D_14_weights_inflated_1108 的 2304 字节，与 raw 文件的同段做：
  1. 逐字节一致率
  2. 32 个通道核是否重复（判断「ch3 的核被复读」的假设）
  3. 每个通道核 vs raw 对应核的匹配率

用法：
  python compare_conv14_weights.py
  python compare_conv14_weights.py --board dumps/board_weights.bin
"""
import argparse
import sys
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
RAW = Path(r"D:\STM32\STM32CubeIDE\Apollo_2\network_atonbuf.xSPI2.raw")
BOARD = HERE / "dumps" / "board_weights.bin"

# Conv2D_14_weights_inflated_1108: offset 4309488, size 2304, shape [32, 8, 3, 3]
OFFSET = 4309488
SIZE = 2304
CHANNELS = 32
KERNEL_LEN = 72  # 8*3*3


def load_kernels(buf: bytes) -> np.ndarray:
    """返回 [32, 72] 的 int8 核矩阵。"""
    a = np.frombuffer(buf, dtype=np.int8).reshape(CHANNELS, KERNEL_LEN)
    return a


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--board", default=str(BOARD))
    ap.add_argument("--raw", default=str(RAW))
    args = ap.parse_args()

    board_path = Path(args.board)
    raw_path = Path(args.raw)

    if not board_path.exists():
        print(f"[ERR] board dump 不存在: {board_path}")
        print("      请先运行 dump_weights.bat（或 CubeIDE 内 source dump_weights.gdb）")
        return 1
    if not raw_path.exists():
        print(f"[ERR] raw 文件不存在: {raw_path}")
        return 1

    board_bytes = board_path.read_bytes()
    raw_bytes = raw_path.read_bytes()

    print("=" * 70)
    print("第一层卷积 Conv2D_14_weights_inflated_1108 定点比对")
    print("=" * 70)
    print(f"offset = {OFFSET} (0x{OFFSET:X}), size = {SIZE} B, 32 通道 × 72 核参数")
    print(f"board 文件大小 = {len(board_bytes)} B")
    print(f"raw   文件大小 = {len(raw_bytes)} B")

    if len(board_bytes) < OFFSET + SIZE:
        print(f"[ERR] board dump 太小（{len(board_bytes)} B），不足以覆盖 offset {OFFSET}+{SIZE}")
        return 1
    if len(raw_bytes) < OFFSET + SIZE:
        print(f"[ERR] raw 文件太小（{len(raw_bytes)} B）")
        return 1

    b_seg = board_bytes[OFFSET:OFFSET + SIZE]
    r_seg = raw_bytes[OFFSET:OFFSET + SIZE]

    # 1. 逐字节一致率
    b_arr = np.frombuffer(b_seg, dtype=np.int8)
    r_arr = np.frombuffer(r_seg, dtype=np.int8)
    same = int((b_arr == r_arr).sum())
    print(f"\n[1] 逐字节一致率: {same}/{SIZE} = {same / SIZE * 100:.2f}%")

    # 2. 板端 32 通道核重复性
    b_k = load_kernels(b_seg)
    r_k = load_kernels(r_seg)
    print(f"\n[2] 板端 32 个通道核的唯一性:")
    uniq_b = len({k.tobytes() for k in b_k})
    uniq_r = len({k.tobytes() for k in r_k})
    print(f"    board: {uniq_b}/32 个唯一核   raw: {uniq_r}/32 个唯一核")
    if uniq_b < 32:
        print("    -> board 侧存在重复核！列出重复组：")
        for i in range(CHANNELS):
            dup = [j for j in range(CHANNELS) if j != i
                   and np.array_equal(b_k[i], b_k[j])]
            if dup:
                print(f"       board ch{i} 的核 == ch{dup}")

    # 3. 每个板端通道核 vs raw 各通道核的最佳匹配
    print(f"\n[3] 板端每通道核 最匹配 raw 的哪个通道（权重是否错位）:")
    for i in range(CHANNELS):
        best_j, best = -1, -1
        for j in range(CHANNELS):
            eq = int((b_k[i] == r_k[j]).sum())
            if eq > best:
                best_j, best = j, eq
        tag = "OK" if best_j == i and best == KERNEL_LEN else \
              ("SHIFT" if best == KERNEL_LEN else "BAD")
        print(f"    board ch{i:2d} -> raw ch{best_j:2d}  ({best}/{KERNEL_LEN})  {tag}")

    print("\n" + "=" * 70)
    if same == SIZE:
        print("结论: board 权重与 raw 完全一致 → 烧录正确，问题在运行时读权重(cache/寻址)。")
    elif uniq_b < 32:
        print("结论: board 权重出现重复核 → 烧录/寻址错位，flash 物理数据已串。")
    else:
        print("结论: board 权重与 raw 有差异但未整核重复，需进一步定位差异字节。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
