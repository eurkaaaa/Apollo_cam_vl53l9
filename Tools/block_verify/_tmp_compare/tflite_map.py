#!/usr/bin/env python3
"""用量化 scale 指纹把 c_info 张量映射到 tflite 张量索引。"""
from pathlib import Path
import json
import numpy as np
from ai_edge_litert.interpreter import Interpreter

TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")
CINFO = Path(r"C:\Users\haoli\.stm32cubemx\network_output\network_c_info.json")

itp = Interpreter(model_path=str(TFLITE)); itp.allocate_tensors()
det = itp.get_tensor_details()
info = json.load(open(CINFO, encoding="utf-8"))

def qfreq(d):
    q = d.get("quantization_parameters") or {}
    return q.get("scales"), q.get("zero_points")

def close(a, b, rtol=2e-3):
    return np.allclose(np.asarray(a, dtype=np.float64), np.asarray(b, dtype=np.float64), rtol=rtol, atol=1e-9)

print("=" * 90)
print("[A] 权重 scale 指纹映射：c_info weights -> tflite weight tensor")
print("=" * 90)
hit_map = {}
for b in info["buffers"]:
    nm = b.get("name", "")
    q = b.get("intq")
    if not (nm.endswith("_weights") and q and q.get("scales")):
        continue
    cs = q["scales"]
    if len(cs) < 4:
        continue
    found = []
    for d in det:
        ts, tz = qfreq(d)
        if ts is not None and len(ts) == len(cs) and close(cs, ts):
            found.append(d)
    if found:
        d = found[0]
        hit_map[nm] = d
        print(f"  {nm:34s} ({len(cs)}ch) -> idx={d['index']:4d} {d['name'][:72]}")
print(f"  映射成功 {len(hit_map)} 个权重张量")

print()
print("=" * 90)
print("[B] 激活 scale+zp 指纹匹配：c_info 激活 -> tflite 激活张量")
print("=" * 90)
act_keys = ["Input_2_out_0", "Quantize_7_out_0", "Conv2D_30_off_bias_out_52",
            "Conv2D_42_zero_off_out_73", "Add_45_out_0", "Identity_1_out_0",
            "Dequantize_563_out_0", "Softmax_547_out_0", "Transpose_550_out_0"]
for b in info["buffers"]:
    nm = b.get("name", "")
    if nm not in act_keys:
        continue
    q = b.get("intq")
    cs = q.get("scales") if q else None
    cz = q.get("offsets") if q else None
    shape = b.get("shape")
    fmt = b.get("format")
    hits = []
    for d in det:
        ts, tz = qfreq(d)
        if ts is None or len(ts) == 0:
            continue
        if len(ts) == 1 and cs and len(cs) >= 1 and close([cs[0]], ts) and \
           tz is not None and cz is not None and int(tz[0]) == int(cz[0]):
            hits.append(d)
    print(f"\n  {nm}: c_info shape={shape} fmt={fmt} scale={cs} zp={cz}")
    for d in hits[:6]:
        print(f"     -> idx={d['index']:4d} shape={str(d['shape']):24s} "
              f"dtype={d['dtype'].__name__:6s} {d['name'][:70]}")
    if not hits:
        print("     -> 无精确匹配（scale/zp）")
