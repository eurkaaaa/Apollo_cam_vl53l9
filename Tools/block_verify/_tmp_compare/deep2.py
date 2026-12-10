#!/usr/bin/env python3
"""定位 E11 输出 per-channel 常数的来源。"""
from pathlib import Path
from collections import Counter
import numpy as np

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
RAW = Path(r"C:/Users/haoli/.stm32cubemx/network_output/network_atonbuf.xSPI2.raw")

out = np.fromfile(D / "epoch011_Add_45_out_0.bin", np.uint8)
pc = np.fromfile(BV / "pc_ref_cache" / "epoch011_Add_45_out_0.bin", np.uint8)

print("=" * 82)
print("[1] 每 768B 一个通道：通道内常数性")
print("=" * 82)
blk = out.reshape(128, 768)
uq = np.array([len(np.unique(b)) for b in blk])
print(f"  128 个通道内唯一值数: min={uq.min()} max={uq.max()} mean={uq.mean():.2f}")
print(f"  唯一值<=2 的通道数: {(uq<=2).sum()}/128")
ch = blk[:, 0]
print(f"  通道代表值(前32): {ch[:32].tolist()}")
print(f"  通道代表值唯一数: {len(np.unique(ch))}")

print()
print("=" * 82)
print("[2] 偏移修正：uint8 读出但真实是 int8（减128）后与 PC 参考比")
print("=" * 82)
def corr(a, b):
    n = min(a.size, b.size)
    x, y = a[:n].astype(np.float32), b[:n].astype(np.float32)
    if x.std() == 0 or y.std() == 0:
        return float("nan")
    return float(np.corrcoef(x, y)[0, 1])
for off, name in ((0, "原样uint8"), (128, "减128"), (-128, "加128")):
    v = out.astype(np.int16) - off
    print(f"  {name:10s}: corr vs PC(int8量化) = {corr(v, pc):+.5f}  "
          f"逐字节一致(模256) {(v.astype(np.uint8)==pc).mean()*100:.3f}%")

print()
print("=" * 82)
print("[3] 128 个通道常数串是否在权重 raw 中出现（bias/weight 指纹）")
print("=" * 82)
raw = np.fromfile(RAW, np.uint8)
rb = raw.tobytes()
for n in (16, 32, 64, 128):
    pat = ch[:n].tobytes()
    idx = rb.find(pat)
    print(f"  通道串前 {n:3d} B 在 raw 中: offset={idx if idx>=0 else '未找到'}"
          f"  (对应地址 0x{0x71000000+idx:08X})" if idx >= 0 else
          f"  通道串前 {n:3d} B 在 raw 中: 未找到")

# 在 raw 中按 128 步长滑窗找最匹配的一段（用前若干通道作指纹）
fp = ch[:16].astype(np.int16)
best = []
step = 128
for i in range(0, raw.size - 128, step):
    w = raw[i:i+16].astype(np.int16)
    d = np.abs(w - fp).mean()
    if d < 30:
        best.append((d, i))
best.sort()
print(f"  按128步长扫描 raw，通道串近似匹配候选 {len(best)} 个，最优前10:")
for d, i in best[:10]:
    print(f"    MAE={d:6.2f} raw_offset={i} addr=0x{0x71000000+i:08X}")

print()
print("=" * 82)
print("[4] E11 输出与 core dump 中两个输入的仿射关系（尝试还原）")
print("=" * 82)
core = np.fromfile(D / "core_epoch135_sram.bin", np.uint8)
sram_lo = 0x34100000
in2 = core[0x34100000-sram_lo:0x34100000-sram_lo+589824]
print(f"  core in2 有 {len(np.unique(in2))} 种值（E135 时刻，可能已被后续 epoch 复用）")
# 输出按通道常数展开后，看 in2 每通道均值是否有相关性
in2b = in2[:98304].reshape(128, 768)
in2mean = in2b.mean(axis=1)
print(f"  corr(通道常数, core in2 通道均值) = {corr(ch, in2mean):+.5f}")
print("DONE")
