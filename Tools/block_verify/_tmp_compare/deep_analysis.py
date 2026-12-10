#!/usr/bin/env python3
"""不重采数据，基于已有 dump / core / raw 分析 E11 Add_45 输出异常来源。"""
from __future__ import annotations
import json
from pathlib import Path
from collections import Counter
import numpy as np

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
RAW = Path(r"C:/Users/haoli/.stm32cubemx/network_output/network_atonbuf.xSPI2.raw")

def stats(name, a):
    c = Counter(a.tolist())
    print(f"  {name:34s} size={a.size:7d} unique={len(c):5d} "
          f"min={int(a.min()):4d} max={int(a.max()):4d} mean={a.mean():7.2f} "
          f"top={[(v,round(n/a.size*100,2)) for v,n in c.most_common(5)]}")

def corr(a, b):
    n = min(a.size, b.size)
    if n < 2:
        return float("nan")
    x, y = a[:n].astype(np.float32), b[:n].astype(np.float32)
    if x.std() == 0 or y.std() == 0:
        return float("nan")
    return float(np.corrcoef(x, y)[0, 1])

print("=" * 82)
print("[1] E11 板端输出字节结构")
print("=" * 82)
out = np.fromfile(D / "epoch011_Add_45_out_0.bin", np.uint8)
stats("板端 OUT Add_45", out)
head = out[:4096]
print("  相邻偏移一致率（判断是否周期性搬运）:")
for lag in (1, 2, 4, 8, 16, 32, 64, 128, 256, 768):
    same = (head[:-lag] == head[lag:]).mean() * 100
    print(f"    lag={lag:4d}: {same:6.2f}%")
for m in (8, 16, 32, 64, 128):
    u = [len(set(out[i::m].tolist())) for i in range(m)]
    print(f"  按 mod {m:3d} 分组: 每组唯一值均值={np.mean(u):6.1f} 最小={min(u):3d} 最大={max(u):3d}")

print()
print("=" * 82)
print("[2] 从已完成的 core dump 还原 E11 两个输入地址")
print("=" * 82)
manifest = json.load(open(BV / "blocks_manifest.json", encoding="utf-8"))
spans = []
for blk in manifest["blocks"]:
    for t in blk["tensors"]:
        spans.append((t["addr"], t["addr"] + t["bytes"]))
sram = [(lo, hi) for lo, hi in spans if (lo >> 24) == 0x34]
sram_lo = min(lo for lo, _ in sram) & ~0xFFF
sram_hi = (max(hi for _, hi in sram) + 0xFFF) & ~0xFFF
print(f"  SRAM core 区间: 0x{sram_lo:08X}..0x{sram_hi:08X} ({sram_hi-sram_lo} B)")
core = np.fromfile(D / "core_epoch135_sram.bin", np.uint8)
print(f"  core_epoch135_sram.bin 实际 {core.size} B")
core_in1 = None
core_in2 = None
for name, addr, size in (("in1 Conv2D_30_out_52", 0x34270000, 98304),
                         ("in2 Conv2D_42_out_73", 0x34100000, 589824)):
    off = addr - sram_lo
    if 0 <= off and off + size <= core.size:
        a = core[off:off + size]
        stats(name, a)
        if "in1" in name:
            core_in1 = a
        else:
            core_in2 = a
    else:
        print(f"  {name}: 地址 0x{addr:08X} 不在 core 范围内 (off={off})")

if core_in1 is not None:
    print(f"  corr(板端OUT, core中in1) = {corr(out, core_in1):.5f}")
    print(f"  OUT vs core中in1 逐字节一致 {(out == core_in1[:out.size]).mean()*100:.3f}%")
if core_in2 is not None:
    print(f"  corr(板端OUT, core中in2) = {corr(out, core_in2):.5f}")
    print(f"  OUT vs core中in2 逐字节一致 {(out == core_in2[:out.size]).mean()*100:.3f}%")

print()
print("=" * 82)
print("[3] E11 输出是否直接来自权重 raw 的搬运")
print("=" * 82)
raw = np.fromfile(RAW, np.uint8)
rb = raw.tobytes()
print(f"  raw {raw.size} B")
for n in (8, 16, 32, 64):
    pat = out[:n].tobytes()
    idx = rb.find(pat)
    print(f"  OUT 前 {n:2d} B 在 raw 中首次出现: offset={idx if idx >= 0 else '未找到'}")
# 搜索输出中出现频次最高的字节串，看是否匹配权重里连续的一段重复
top_vals = [v for v, _ in Counter(out.tolist()).most_common(4)]
print(f"  输出高频字节: {top_vals}")
for v in top_vals:
    pat = bytes([v]) * 16
    idx = rb.find(pat)
    print(f"    连续16个 0x{v:02X}: raw offset={idx if idx >= 0 else '未找到'}")

print()
print("=" * 82)
print("[4] 与 PC 参考缓存的交叉比对")
print("=" * 82)
pc = np.fromfile(BV / "pc_ref_cache" / "epoch011_Add_45_out_0.bin", np.uint8)
stats("PC 参考 OUT(int8量化)", pc)
print(f"  corr(板端OUT, PC参考OUT) = {corr(out, pc):.5f}")
e0 = np.fromfile(D / "epoch000_Input_2_out_0.bin", np.uint8)
print(f"  corr(板端OUT, E0输入)   = {corr(out, e0[:out.size]):.5f}")
e2 = np.fromfile(D / "epoch002_Quantize_7_out_0.bin", np.uint8)
print(f"  corr(板端OUT, E2量化输入)= {corr(out, e2[:out.size]):.5f}")
print("DONE")
