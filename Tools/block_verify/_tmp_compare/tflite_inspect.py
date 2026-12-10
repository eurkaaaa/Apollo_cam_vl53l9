#!/usr/bin/env python3
"""探查量化 tflite 的结构：输入、张量名、量化参数、与 c_info 的可对应性。"""
from pathlib import Path
import json
from ai_edge_litert.interpreter import Interpreter

TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")
print(f"tflite: {TFLITE} ({TFLITE.stat().st_size} B)")
itp = Interpreter(model_path=str(TFLITE))
itp.allocate_tensors()
inp = itp.get_input_details()
out = itp.get_output_details()
print("\n=== 输入 ===")
for d in inp:
    print(f"  idx={d['index']} name={d['name']!r} shape={d['shape']} dtype={d['dtype']} "
          f"quant={d.get('quantization')} qrange={d.get('quantization_parameters')}")
print("\n=== 输出 ===")
for d in out:
    print(f"  idx={d['index']} name={d['name']!r} shape={d['shape']} dtype={d['dtype']} "
          f"quant={d.get('quantization')}")

details = itp.get_tensor_details()
print(f"\n=== 全部张量 {len(details)} 个 ===")
# 统计 dtype / 量化
from collections import Counter
print("dtype 分布:", Counter(str(d["dtype"].__name__) for d in details))
print("有名张量数:", sum(1 for d in details if d.get("name")))
print("前 40 个张量:")
for d in details[:40]:
    q = d.get("quantization_parameters") or {}
    print(f"  idx={d['index']:4d} name={str(d.get('name',''))[:45]:45s} shape={str(d['shape']):22s} "
          f"dtype={d['dtype'].__name__:8s} scales={str(q.get('scales'))[:40]:40s} zp={str(q.get('zero_points'))[:20]}")

print("\n=== 找与 c_info 关键张量同名/近似的 ===")
keys = ["Conv2D_30", "Conv2D_42", "Add_45", "Dequantize_32", "Dequantize_44",
        "Input_2", "Quantize_7", "Resize_428", "Softmax_547", "Transpose_550"]
for k in keys:
    hits = [d for d in details if k.lower() in str(d.get("name","")).lower()]
    print(f"  {k:20s}: {len(hits)} 命中" + (f" -> {[h['name'] for h in hits[:3]]}" if hits else ""))

print("\n=== 名称样本（最后 30 个）===")
for d in details[-30:]:
    print(f"  idx={d['index']:4d} {str(d.get('name',''))[:60]:60s} {str(d['shape']):22s} {d['dtype'].__name__}")
