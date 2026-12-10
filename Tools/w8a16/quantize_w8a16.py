"""
把 float SSD MobileNetV2 FPNLite 量化为 ST Edge AI 兼容的 W8A16 Qmn QDQ ONNX。
- 权重: int8, per-channel, power-of-two scale (Qmn)
- 激活: int16, per-tensor, power-of-two scale (Qmn)
- bias: int32 量化

参考 ST 官方文档:
https://dev.st.com/edge-ai-docs/general/latest/en/docs/tutorials/how-to-quantize-a-model-in-16-bits-using-amd-quark.html

用法:
  PYTHONPATH=<AMD-Quark> python quantize_w8a16.py <float.onnx> <w8a16.onnx> <calib_dir>
"""
import sys, os
import numpy as np
import onnx
import onnxruntime as ort
from onnxruntime.quantization import CalibrationDataReader

sys.path.insert(0, r"D:/STM32/STM32CubeIDE/Apollo_2/Tools/w8a16/AMD-Quark")
from quark.onnx import (ModelQuantizer, QConfig, QLayerConfig,
                        XInt16Spec, XInt8Spec, QuantGranularity)

float_model, out_model, calib_dir = sys.argv[1], sys.argv[2], sys.argv[3]

INPUT_NAME = "Input_2_out_0"

class NumpyCalibReader(CalibrationDataReader):
    def __init__(self, input_name, files):
        self.input_name = input_name
        self.files = sorted(files)
        self.idx = 0
    def get_next(self):
        if self.idx >= len(self.files):
            return None
        arr = np.fromfile(self.files[self.idx], dtype=np.uint8).astype(np.float32).reshape(1, 256, 256, 3)
        self.idx += 1
        return {self.input_name: arr}
    def rewind(self):
        self.idx = 0

# 校验 float 模型输入名
s = ort.InferenceSession(float_model, providers=["CPUExecutionProvider"])
real_in = s.get_inputs()[0].name
print("[info] model input:", real_in)
calib_files = [os.path.join(calib_dir, f) for f in os.listdir(calib_dir) if f.endswith(".bin")]
print("[info] calibration samples:", len(calib_files))

# W8A16 Qmn 配置（ST 官方推荐）
weight_spec = XInt8Spec(symmetric=True, quant_granularity=QuantGranularity.Channel)
activation_spec = XInt16Spec(symmetric=True, quant_granularity=QuantGranularity.Tensor)
global_config = QLayerConfig(activation=activation_spec, weight=weight_spec)
qconfig = QConfig(
    global_config=global_config,
    extra_options={
        "ConvertClipToRelu": False,
        "RemoveQDQConvClip": False,
        "RemoveQDQConvRelu": False,
        "AlignConcat": True,               # 对齐 FPN Concat 各分支 scale，避免 int16->int16 重量化
        "ForceQuantizeNoInputCheck": True,
        "FoldRelu": True,
    },
    QuantizeBias=True,
    CalibMovingAverage=False,
)

reader = NumpyCalibReader(real_in, calib_files)
quantizer = ModelQuantizer(qconfig)
print("[info] quantizing (W8A16 Qmn) ...")
quantizer.quantize_model(float_model, out_model, calibration_data_reader=reader)
print("[info] saved:", out_model)

# 统计 Q/DQ dtype
m = onnx.load(out_model)
from collections import Counter
from onnx import TensorProto
name2type = {}
for vi in list(m.graph.value_info) + list(m.graph.input) + list(m.graph.output):
    if vi.type.HasField("tensor_type"):
        name2type[vi.name] = vi.type.tensor_type.elem_type
init = {i.name: i.data_type for i in m.graph.initializer}
dt = {TensorProto.INT8: "INT8", TensorProto.UINT8: "UINT8", TensorProto.INT16: "INT16",
      TensorProto.FLOAT: "FLOAT", TensorProto.INT32: "INT32", TensorProto.UINT16: "UINT16"}
qc = Counter()
for n in m.graph.node:
    if n.op_type == "QuantizeLinear":
        y = n.output[0]
        t = name2type.get(y, init.get(y))
        qc[dt.get(t, str(t))] += 1
print("[info] QuantizeLinear output dtypes:", dict(qc))
print("[info] total nodes:", len(m.graph.node))
