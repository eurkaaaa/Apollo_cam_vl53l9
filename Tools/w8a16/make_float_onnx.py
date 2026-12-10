"""
从 stedgeai 生成的 int8 QDQ ONNX 还原出纯 float ONNX。
思路：图里权重本来就是 float32，激活路径上的 QuantizeLinear/DequantizeLinear
成对出现且 scale/zp 一致（互相抵消）。把它们全部穿透（bypass），
输入侧只保留一次 p/127.5-1 归一化（对应 TF 预处理折叠）。

用法:
  python make_float_onnx.py <input_qdq.onnx> <output_float.onnx>
"""
import sys
import onnx
from onnx import helper, TensorProto, numpy_helper
import numpy as np

src, dst = sys.argv[1], sys.argv[2]
m = onnx.load(src)
g = m.graph

# 重命名映射：Q/DQ 节点的输出 -> 其输入（穿透）
bypass = {}
for n in g.node:
    if n.op_type in ("QuantizeLinear", "DequantizeLinear"):
        bypass[n.output[0]] = n.input[0]

def resolve(name):
    seen = set()
    while name in bypass and name not in seen:
        seen.add(name)
        name = bypass[name]
    return name

new_nodes = []
for n in g.node:
    if n.op_type in ("QuantizeLinear", "DequantizeLinear"):
        continue  # 丢弃 Q/DQ
    nn = onnx.NodeProto()
    nn.CopyFrom(n)
    for i in range(len(nn.input)):
        if nn.input[i] in bypass:
            nn.input[i] = resolve(nn.input[i])
    # 输出也可能被 Q/DQ 生产（一般不会，但保险）
    new_nodes.append(nn)

# 输入：原图 uint8 [1,256,256,3] 原始像素。改为 float32 并插入归一化 (x/127.5 - 1)
in_name = g.input[0].name
norm_out = "input_sub"
# 找到原来第一个消费 Input 的节点（Transpose），它现在应当消费 norm_out
for nn in new_nodes:
    for i in range(len(nn.input)):
        if nn.input[i] == in_name:
            nn.input[i] = norm_out

scale_t = numpy_helper.from_array(np.array(1.0 / 127.5, dtype=np.float32), name="norm_scale")
shift_t = numpy_helper.from_array(np.array(-1.0, dtype=np.float32), name="norm_shift")
# Mul + Add: (x * 1/127.5) + (-1)
mul_node = helper.make_node("Mul", [in_name, "norm_scale"], ["input_mul"])
add_node = helper.make_node("Add", ["input_mul", "norm_shift"], [norm_out])

norm_nodes = [mul_node, add_node]

# 新图
new_g = onnx.GraphProto()
new_g.name = g.name + "_float"
new_g.node.extend(norm_nodes)
new_g.node.extend(new_nodes)
new_g.initializer.extend([scale_t, shift_t])
new_g.initializer.extend(g.initializer)
# 输出保持
for o in g.output:
    new_g.output.append(o)
# 输入改为 float32
fi = onnx.ValueInfoProto()
fi.name = in_name
fi.type.tensor_type.elem_type = TensorProto.FLOAT
fi.type.tensor_type.shape.CopyFrom(g.input[0].type.tensor_type.shape)
new_g.input.append(fi)
# 不复制旧 value_info：Q/DQ 穿透后 dtype 全变了，留着会误导 ORT 类型推断
# for vi in g.value_info:
#     new_g.value_info.append(vi)
new_m = onnx.ModelProto()
new_m.CopyFrom(m)
new_m.graph.CopyFrom(new_g)
# opset 保持
onnx.checker.check_model(new_m)
onnx.save(new_m, dst)
print("[OK] saved", dst, "nodes", len(new_m.graph.node))
