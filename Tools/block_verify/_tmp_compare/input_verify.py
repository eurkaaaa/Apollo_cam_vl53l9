#!/usr/bin/env python3
"""验证 Add_45 两个输入：PC(tflite) 理论值 vs 板端所有可得快照。

板端可得快照：
  - probe_add45_in1/in2 (理想，本次缺失)
  - core_epoch135_sram.bin @0x34100000/0x34270000 (E135 时刻，已复用)
  - probe_e011_Add_45_out_0_start.bin (E11 入口，但抓的是输出地址 0x342E0000，不是输入)
  - epoch017/102 @0x34270000, epoch131 @0x34100000 (其他 epoch 写入，非 E11 输入)
结论：现有数据无法直接验证 E11 输入，需重抓。本脚本给出严谨的量化对照作为基准。
"""
from pathlib import Path
import numpy as np
from ai_edge_litert.interpreter import Interpreter

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")

itp = Interpreter(model_path=str(TFLITE), experimental_preserve_all_tensors=True)
itp.allocate_tensors()
det = itp.get_tensor_details()
raw = np.fromfile(D / "epoch000_Input_2_out_0.bin", np.uint8).reshape(1,256,256,3)
itp.set_tensor(itp.get_input_details()[0]["index"], raw)
itp.invoke()

# PC 理论输入（int8 原生）
pc_in1 = np.asarray(itp.get_tensor(272)).astype(np.int8)  # in1 @0x34270000 98304B
pc_in2 = np.asarray(itp.get_tensor(275)).astype(np.int8)  # in2 来自 Conv2D_42 off_bias 内部
pc_in2_u8 = np.asarray(itp.get_tensor(273)).astype(np.int8)  # 参考: Conv2D_42_zero_off 144ch 上游

print("=" * 84)
print("[PC] tflite 原生 E11 两个输入（这是板端应该收到的值）")
print("=" * 84)
for n, a in [("in1 idx272 @0x34270000(98304B)", pc_in1), ("in2 idx275 (from Conv2D_42 off_bias)", pc_in2)]:
    print(f"  {n:38s} shape={a.shape} uniq={len(np.unique(a)):4d} "
          f"range=[{a.min()},{a.max()}] mean={a.mean():7.2f}")
print(f"  in1 前32字节: {pc_in1.ravel()[:32].tolist()}")
print(f"  in2 前32字节: {pc_in2.ravel()[:32].tolist()}")

print()
print("=" * 84)
print("[板端] 现有可得的同址快照（都不是 E11 时刻的输入）")
print("=" * 84)
core = np.fromfile(D / "core_epoch135_sram.bin", np.uint8)
base = 0x34100000
for name, addr, size in [("0x34270000 @core135", 0x34270000, 98304),
                         ("0x34100000 @core135", 0x34100000, 589824)]:
    a = core[addr-base:addr-base+size]
    print(f"  {name:24s} uniq={len(np.unique(a)):4d} range=[{a.min()},{a.max()}] "
          f"mean={a.mean():7.2f} 前16={a[:16].tolist()}")

# 与 PC 理论对照
for tag, pc_ref in [("in1", pc_in1), ("in2", pc_in2)]:
    addr = 0x34270000 if tag=="in1" else 0x34100000
    a = core[addr-base:addr-base+pc_ref.size]
    pv = np.asarray(pc_ref).ravel().astype(np.int8)
    print(f"  core135[{tag}] vs PC理论: 一致={(a==pv.astype(np.uint8)).mean()*100:.3f}% "
          f"corr={np.corrcoef(a.astype(float),pv.astype(float))[0,1]:+.5f}")

print()
print("=" * 84)
print("[结论]")
print("=" * 84)
print("现有 dump 中没有 E11 入口处两个输入地址的快照，无法直接回答'PC和端侧输入是否一致'。")
print("需要重抓：block_dump.gdb 第845-847行已具备 dump 命令，只需跑一次源文件中 LL_ATON_Start_EpochBlock_11 断点。")
print("DONE")
