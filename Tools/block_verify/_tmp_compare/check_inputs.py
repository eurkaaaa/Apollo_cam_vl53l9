#!/usr/bin/env python3
"""间接检查 E11 两个输入：PC 端理论值 + core dump 残留。"""
from pathlib import Path
import numpy as np

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
ONNX = Path(r"C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx")
IN1, IN2, OUT = "Dequantize_32_out_0", "Dequantize_44_out_0", "Add_45_out_0"

print("=" * 82)
print("[A] PC 端 ONNX：E11 两个输入的理论值（板端 E0 驱动）")
print("=" * 82)
import sys
sys.path.insert(0, str(BV))
from verify_blocks import OnnxReference
ref = OnnxReference(ONNX, [IN1, IN2, OUT])
raw = np.fromfile(D / "epoch000_Input_2_out_0.bin", np.uint8)
feed = raw.astype(np.uint8).reshape([int(x) for x in ref.input_shape])
res = ref.run(feed)
f1, f2, fo = res[IN1].ravel(), res[IN2].ravel(), res[OUT].ravel()
print(f"  in1 float: min={f1.min():8.4f} max={f1.max():8.4f} mean={f1.mean():8.4f} std={f1.std():7.4f} unique={len(np.unique(f1))}")
print(f"  in2 float: min={f2.min():8.4f} max={f2.max():8.4f} mean={f2.mean():8.4f} std={f2.std():7.4f} unique={len(np.unique(f2))}")
print(f"  out float: min={fo.min():8.4f} max={fo.max():8.4f} mean={fo.mean():8.4f} std={fo.std():7.4f} unique={len(np.unique(fo))}")

# 按板端量化参数量化到实际存储字节
s1, z1 = 0.3775, 11      # in1 Conv2D_30 int8
s2, z2 = 0.0235, 0       # in2 Conv2D_42 uint8
so, zo = 0.607432544, 5  # out int8
q1 = np.clip(np.round(f1 / s1) + z1, -128, 127).astype(np.int8)
q2 = np.clip(np.round(f2 / s2) + z2, 0, 255).astype(np.uint8)
qo_ideal = np.clip(np.round(fo / so) + zo, -128, 127).astype(np.int8)
print()
print(f"  in1 量化 int8 (scale={s1}, zp={z1}): min={q1.min()} max={q1.max()} "
      f"mean={q1.astype(float).mean():.2f} unique={len(np.unique(q1))}")
print(f"  in2 量化 uint8(scale={s2}, zp={z2}): min={q2.min()} max={q2.max()} "
      f"mean={q2.astype(float).mean():.2f} unique={len(np.unique(q2))}")
print(f"  out 量化 int8 (scale={so:.6g}, zp={zo}): min={qo_ideal.min()} max={qo_ideal.max()} "
      f"mean={qo_ideal.astype(float).mean():.2f} unique={len(np.unique(qo_ideal))}")

# 用量化后的两个输入，在整数域复现 Add（反量化→相加→再量化）
deq = q1.astype(np.float32) * s1 + q2.astype(np.float32) * s2
qo_sim = np.clip(np.round(deq / so) + zo, -128, 127).astype(np.int8)
diff = np.abs(qo_sim.astype(np.int16) - qo_ideal.astype(np.int16))
print(f"\n  整数域模拟 Add: max|err|={diff.max()} 均值={diff.mean():.3f} "
      f"完全一致={(diff==0).mean()*100:.2f}%")

print()
print("=" * 82)
print("[B] core dump 中两个输入地址的残留（E135 时刻，已被后续 epoch 复用）")
print("=" * 82)
core = np.fromfile(D / "core_epoch135_sram.bin", np.uint8)
for name, addr, size in (("in1 @0x34270000", 0x34270000, 98304),
                         ("in2 @0x34100000", 0x34100000, 589824)):
    a = core[addr - 0x34100000 : addr - 0x34100000 + size]
    u = len(np.unique(a))
    print(f"  {name}: unique={u:3d} min={a.min()} max={a.max()} mean={a.mean():7.2f} "
          f"top={[(int(v),round(n/a.size*100,1)) for v,n in sorted([(v,int((a==v).sum())) for v in set(a.tolist())],key=lambda x:-x[1])[:4]]}")
    print(f"    与 PC 理论量化值对比: ", end="")
    pq = q1 if "in1" in name else q2
    pa = a[:pq.size]
    print(f"corr={np.corrcoef(pa.astype(float), pq.astype(float))[0,1]:+.5f} "
          f"逐字节一致={(pa.astype(np.uint8)==pq.astype(np.uint8)).mean()*100:.3f}%")
print("DONE")
