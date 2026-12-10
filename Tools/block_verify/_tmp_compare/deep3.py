#!/usr/bin/env python3
"""确认 E11 输出的 768B 模板来自哪个 buffer。"""
from pathlib import Path
import numpy as np

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
RAW = Path(r"C:/Users/haoli/.stm32cubemx/network_output/network_atonbuf.xSPI2.raw")

out = np.fromfile(D / "epoch011_Add_45_out_0.bin", np.uint8)
tpl = out[:768]
print("模板(前64B):", tpl[:64].tolist())
print("模板唯一值:", sorted(set(tpl.tolist())))
# 通道间一致率
blk = out.reshape(128, 768)
eq = (blk == tpl).mean(axis=1) * 100
print(f"各通道与该模板一致率: min={eq.min():.2f}% max={eq.max():.2f}% mean={eq.mean():.2f}%")
print("明显不同的通道:", [(i, round(float(eq[i]),1)) for i in range(128) if eq[i] < 80][:20])

def scan(src, name, step=768):
    b = src.tobytes()
    t = tpl.tobytes()
    exact = b.find(t)
    # 近似：按 step 分块比
    n = min(src.size // step, 4000)
    best = []
    for i in range(n):
        w = src[i*step:(i+1)*step]
        d = np.abs(w.astype(np.int16) - tpl.astype(np.int16)).mean()
        if d < 40:
            best.append((float(d), i*step))
    best.sort()
    print(f"  {name}: exact={exact if exact>=0 else '未找到'} 近似(<40)候选={len(best)} "
          f"top5={[(round(d,2),o) for d,o in best[:5]]}")

print("\n[模板来源扫描]")
scan(np.fromfile(D / "epoch002_Quantize_7_out_0.bin", np.uint8), "E2 Quantize_7(196608B)")
core = np.fromfile(D / "core_epoch135_sram.bin", np.uint8)
scan(core, "core135 SRAM(2.42MB)")
scan(np.fromfile(RAW, np.uint8), "权重 raw(4.42MB)")
scan(np.fromfile(D / "probe_e011_Add_45_out_0_start.bin", np.uint8), "E11 start(执行前)")
# 全 core 任意偏移逐字节滑窗找 exact（只找前 8B 指纹，降低开销）
fp = tpl[:8].tobytes()
for name, data in [("core135 SRAM", core), ("raw", np.fromfile(RAW, np.uint8))]:
    bb = data.tobytes()
    pos = []
    st = 0
    while True:
        i = bb.find(fp, st)
        if i < 0: break
        pos.append(i)
        st = i + 1
        if len(pos) >= 10: break
    print(f"  模板前8B在{name}出现 {len(pos)} 次: {pos[:10]}")

print("\n[模板是否=某个已知常量模式]")
print("  值计数:", {int(v):int((tpl==v).sum()) for v in sorted(set(tpl.tolist()))})
print("  前128B每16字节一组:")
for i in range(0, 128, 16):
    print("   ", tpl[i:i+16].tolist())
print("DONE")
