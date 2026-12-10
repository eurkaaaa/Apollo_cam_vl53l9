#!/usr/bin/env python3
"""用量化 tflite 的原生 int8 中间层，与板端 dump 逐字节比对（无需再手工量化）。"""
from pathlib import Path
import json
import numpy as np
from ai_edge_litert.interpreter import Interpreter

BV = Path(r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify")
D = BV / "dumps"
TFLITE = Path(r"D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite")
CINFO = Path(r"C:\Users\haoli\.stm32cubemx\network_output\network_c_info.json")

itp = Interpreter(model_path=str(TFLITE), experimental_preserve_all_tensors=True)
itp.allocate_tensors()
details = itp.get_tensor_details()
raw = np.fromfile(D / "epoch000_Input_2_out_0.bin", np.uint8).reshape(1, 256, 256, 3)
itp.set_tensor(itp.get_input_details()[0]["index"], raw)
itp.invoke()

info = json.load(open(CINFO, encoding="utf-8"))

def qfreq(d):
    q = d.get("quantization_parameters") or {}
    return q.get("scales"), q.get("zero_points")

def close(a, b, rtol=2e-3):
    return np.allclose(np.asarray(a, float), np.asarray(b, float), rtol=rtol, atol=1e-9)

def find_by_q(cs, cz, shape=None):
    hits = []
    for d in details:
        ts, tz = qfreq(d)
        if ts is None or len(ts) == 0 or tz is None or len(tz) == 0:
            continue
        if len(ts) == 1 and cs and close([cs[0]], ts) and int(tz[0]) == int(cz[0]):
            if shape:
                sh = list(d["shape"])
                nchw = [sh[0], sh[3], sh[1], sh[2]] if len(sh) == 4 else sh
                if sh != shape and nchw != shape:
                    continue
            hits.append(d)
    return hits

def variants(a):
    """tflite NHWC (1,H,W,C) 的所有展平候选（板端 dump 的具体排布未知）。"""
    x = np.asarray(a)
    out = {"NHWC": x.ravel()}
    if x.ndim == 4:
        out["NCHW"] = np.transpose(x, (0, 3, 1, 2)).ravel()
        out["HWC"] = np.reshape(x, (x.shape[1], x.shape[2], x.shape[3])).ravel()
    return out

print("=" * 92)
print("tflite 量化模型 vs 板端 dump —— E11 及关键层")
print("=" * 92)
for b in info["buffers"]:
    nm = b.get("name", "")
    if nm not in ["Input_2_out_0", "Quantize_7_out_0", "Conv2D_30_off_bias_out_52",
                  "Conv2D_42_zero_off_out_73", "Add_45_out_0"]:
        continue
    q = b.get("intq") or {}
    cs, cz = q.get("scales"), q.get("offsets")
    board_f = D / f"epoch{'000' if nm=='Input_2_out_0' else '002' if nm=='Quantize_7_out_0' else '011'}_{nm}.bin"
    if not board_f.is_file():
        print(f"\n[{nm}] 无板端 dump")
        continue
    board = np.fromfile(board_f, np.uint8)
    print(f"\n[{nm}] c_info shape={b['shape']} fmt={b['format']} scale={cs} zp={cz} bytes={b['size_bytes']}")
    hits = find_by_q(cs, cz, b["shape"]) if cs else []
    if not hits:
        # in2 U8 用 shape 匹配（tflite 里是 int8，scale 不同）
        hits = [d for d in details if list(d["shape"]) == [1,64,64,144] and d["dtype"] == np.int8]
        print(f"  (精确 scale/zp 无匹配，改用 shape=[1,64,64,144] 的 int8 张量: {[d['name'][:50] for d in hits]})")
    if not hits:
        print("  未找到 tflite 对应张量")
        continue
    for d in hits[:2]:
        t = itp.get_tensor(d["index"])
        print(f"  tflite idx={d['index']} {d['name'][:58]}")
        print(f"    shape={t.shape} dtype={t.dtype} uniq={len(np.unique(t))} min={t.min()} max={t.max()}")
        for lay, v in variants(t).items():
            if v.size != board.size:
                continue
            same = (v.astype(np.uint8) == board).mean() * 100
            print(f"    布局 {lay:5s}: 逐字节一致 {same:7.3f}%  "
                  f"corr={np.corrcoef(v.astype(np.float32), board.astype(np.float32))[0,1]:+.5f}")
print("\nDONE")
