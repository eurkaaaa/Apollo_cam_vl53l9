#!/usr/bin/env python3
"""用量化 tflite 直接取 Add_45 的两个输入，模拟加法，检查板端输出的关系。"""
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

def T(idx):
    return np.asarray(itp.get_tensor(idx))

in1 = T(272)   # block_1_project, scale 0.377554864 zp 11
in2 = T(275)   # block_2_project, int8
out_ref = T(276)  # block_2_add, scale 0.607432544 zp 5
print("tflite Add_45 相关张量:")
for n, a in [("in1 idx272", in1), ("in2 idx275", in2), ("out idx276", out_ref)]:
    print(f"  {n:12s} shape={a.shape} dtype={a.dtype} uniq={len(np.unique(a))} "
          f"min={a.min()} max={a.max()} mean={a.mean():.2f}")
print(f"\n验证 out == in1 + in2 (整数域): max|err|={np.abs(out_ref.astype(int)-in1.astype(int)-in2.astype(int)).max()}")

board = np.fromfile(D / "epoch011_Add_45_out_0.bin", np.uint8).astype(np.int8)
print(f"\n板端 OUT: uniq={len(np.unique(board))} min={board.min()} max={board.max()} mean={board.mean():.2f}")

def cmp(tag, ref):
    if ref.size != board.size:
        return
    for lay, v in [("NHWC", ref.ravel()), ("NCHW", np.transpose(ref,(0,3,1,2)).ravel())]:
        same = (v.astype(np.int8) == board).mean()*100
        c = np.corrcoef(v.astype(np.float32), board.astype(np.float32))[0,1]
        print(f"  board vs {tag:22s} [{lay}]: 一致={same:6.3f}% corr={c:+.5f}")
print("\n板端输出 vs tflite 各张量:")
cmp("in1", in1); cmp("in2", in2); cmp("out", out_ref)
# 输出值集合对比
for tag, a in [("in1",in1),("in2",in2),("out",out_ref)]:
    inter = set(board.tolist()) & set(np.asarray(a).ravel().tolist())
    print(f"  值集合交集 board∩{tag}: {len(inter)} 个 -> {sorted(inter)[:20]}")
print("\n板端输出值集合:", sorted(set(board.tolist())))
print("tflite out 值集合:", sorted(set(np.asarray(out_ref).ravel().tolist())))
print("DONE")
