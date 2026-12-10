#!/usr/bin/env python3
"""按板端 ARITH_AFFINE 参数，用 tflite 的两个输入复现 Add_45，检查板端输出。"""
from pathlib import Path
import numpy as np
from ai_edge_litert.interpreter import Interpreter

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")

# 板端 Add_45_init11 (network.c:3730-3771)
A, B, C = 20367, 29785, -18655
SHIFT_X, SHIFT_Y, SHIFT_O, C_SHIFT = 0, 0, 15, 4

itp = Interpreter(model_path=str(TFLITE), experimental_preserve_all_tensors=True)
itp.allocate_tensors()
det = itp.get_tensor_details()
raw = np.fromfile(D / "epoch000_Input_2_out_0.bin", np.uint8).reshape(1,256,256,3)
itp.set_tensor(itp.get_input_details()[0]["index"], raw)
itp.invoke()

x = np.asarray(itp.get_tensor(272)).astype(np.int32)  # in1: 0x34270000
y = np.asarray(itp.get_tensor(275)).astype(np.int32)  # in2: from Conv2D_42 off_bias
o = np.asarray(itp.get_tensor(276)).astype(np.int32)  # tflite 正确输出
board = np.fromfile(D / "epoch011_Add_45_out_0.bin", np.uint8).astype(np.int8).astype(np.int32)

def shift_round(v, s):
    # ARM 饱和/舍入：round(v / 2^s)
    return (v + (1 << (s-1))) >> s if s > 0 else v

# affine: acc = A*x + B*y + (C << C_shift); out = round(acc >> shift_o)
acc = A*x + B*y + (C << C_SHIFT)
calc = shift_round(acc, SHIFT_O)
calc = np.clip(calc, -128, 127)

print("=" * 84)
print("按 network.c 的 ARITH_AFFINE 参数复现 Add_45")
print("=" * 84)
print(f"A={A} B={B} C={C} C_shift={C_SHIFT} shift_o={SHIFT_O}")
print(f"tflite 正确输出: shape={o.shape} range=[{o.min()},{o.max()}] uniq={len(np.unique(o))}")
print(f"仿射公式复现  : shape={calc.shape} range=[{calc.min()},{calc.max()}] uniq={len(np.unique(calc))}")
d = np.abs(calc.reshape(-1) - o.reshape(-1))
print(f"仿射复现 vs tflite 输出: max|err|={d.max()} mean={d.mean():.3f} "
      f"一致={(d==0).mean()*100:.2f}%")
print(f"仿射复现 vs 板端输出: 一致={(calc.ravel()==board.ravel()).mean()*100:.3f}% "
      f"corr={np.corrcoef(calc.ravel(),board.ravel())[0,1]:+.5f}")
print(f"\n板端输出 range=[{board.min()},{board.max()}] uniq={len(np.unique(board))}")
print("DONE")
