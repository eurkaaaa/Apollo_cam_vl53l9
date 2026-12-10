import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HERE))
from verify_blocks_tflite import TfLiteReference, DEFAULT_TFLITE, DEFAULT_CINFO

ref = TfLiteReference(DEFAULT_TFLITE, DEFAULT_CINFO)
for n in ['Conv2D_30_off_bias_out_52', 'Dequantize_32_out_0',
          'Conv2D_42_zero_off_out_73', 'Add_45_out_0']:
    b = ref.byname.get(n)
    d = ref._find(n)
    if d:
        print(f'{n:36s} -> idx={d["index"]:3d} {d["name"][:50]} shape={list(d["shape"])}')
    else:
        print(f'{n:36s} -> FAIL; cinfo shape={b.get("shape") if b else None} fmt={b.get("format") if b else None}')
