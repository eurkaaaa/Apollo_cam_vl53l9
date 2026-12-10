# SSD MobileNetV2 FPNLite 100_256 — W8A16 模型转换

**日期**：2026-12-08
**动机**：原 `ssd_mobilenet_v2_fpnlite_100_256_int8.tflite` 在 STM32N6 板端推理输出垃圾，怀疑 int8 激活量化有问题；改用 W8A16（权重 int8 + 激活 int16）验证。

## 交付物

| 文件 | 说明 |
|---|---|
| `../../stm32ai-modelzoo/.../ssd_mobilenet_v2_fpnlite_100_256_w8a16.onnx` | **最终 w8a16 模型**（3,881,970 B，SHA256 `298ab625…`） |
| `out/ssd_mobilenet_v2_fpnlite_100_256_float.onnx` | 中间 float32 源模型（12.6 MB） |
| `make_float_onnx.py` | 从 stedgeai 的 int8 QDQ ONNX 还原 float ONNX |
| `quantize_w8a16.py` | 用 AMD Quark (ST fork) 做 W8A16 Qmn 量化 |
| `AMD-Quark/` | ST fork `qmn_16bits_patch` 分支（含 XInt16Spec） |
| `calib/` | 8 张校准输入（来自板端 E0 dump + 亮度/翻转增强） |
| `analyze_w8a16.txt` | stedgeai analyze 报告 |

## 为什么不能直接在 int8 tflite 上改

ST 生态里 **W8A16 = 权重 int8 + 激活 int16 的 QDQ ONNX（Qmn / power-of-two scale）**，必须**从 float 模型重新量化**：
- stedgeai 自身 `--quantize` 只能读已有的量化格式，不能把 int8 激活"升级"成 int16。
- 官方路径用 AMD Quark 的 ST fork，激活用 `XInt16Spec`、权重用 `XInt8Spec`（per-channel）、scale 为 2 的幂。

## 转换流水线（4 步）

1. **float 源**：h5 直接用 stedgeai `export-onnx` 失败（`SlicingOpLambda` 不支持）。改为从已有的 int8 QDQ ONNX（`C:/Users/haoli/.stm32cubemx/network_output/...int8_OE_3_3_0.onnx`）剥离所有 Q/DQ 节点：权重本来就是 float32，激活路径 Q/DQ 成对抵消，输入侧补一次 `x/127.5-1` 归一化 → 得到与 h5 等价的 float ONNX（286 节点）。
2. **环境**：senior venv（Py3.13.12）里 Quark 的 torch 扩展因缺 MSVC 编译失败；改为直接把源码加入 PYTHONPATH，并注释 `build_custom_ops.py` 末尾的 `_initialize_kernels()`（生成 QDQ 图不需要 custom ops 运行时）。补装纯 Python 依赖 joblib/scipy/sklearn/pandas 等。
3. **量化**：`quantize_w8a16.py`，关键配置 `XInt16Spec(激活) + XInt8Spec(权重, per-channel) + AlignConcat=True`（否则 FPN 的 5 路 Concat 后会出现 int16→int16 重量化，stedgeai 报 INTERNAL ERROR）。校准 8 张、MinMSE、power-of-two scale、bias int32。
4. **验证**：数值 + stedgeai analyze。

## 验证结果

**量化位宽**（检查 Q/DQ 节点的 zero_point initializer 类型）：
- 激活 `QuantizeLinear`/`DequantizeLinear`：223 个，zp = **int16** ✓
- 权重 `DequantizeLinear`：125 个，zp = **int8**，per-channel ✓
- bias：123 个 int32 ✓
- scale 全为 2 的幂（1/128、1/2048…）→ Qmn ✓

**数值精度**（同一板端 E0 输入 256×256×3，float vs w8a16，ONNX Runtime CPU）：
| 输出 | MAE | 最大误差 | 余弦相似度 |
|---|---|---|---|
| scores (6820×81) | 0.000079 | 0.536 | 0.99966 |
| boxes (6820×4) | 0.026 | 0.228 | 0.97490 |
| 第三路 (6820×4) | 0 | 0 | 1.0 |

`score>0.5` 数量：float 6817 / w8a16 6815。精度几乎无损。

**ST Edge AI 兼容性**（stedgeai 10.2.1, target stm32n6, `analyze`）：
- `EXIT=0`，无 INTERNAL ERROR，167/167 PASS。
- 后端算子出现 `sxor_s16_s16` / `smul_s16_f32` / `smul_f32_s16` → **N6 识别出 int16 激活**。
- 资源：macc=638,041,785，weights=12,514,556 B，activations=7,474,176 B（激活是 int8 版的约 2 倍，符合预期）。

## 部署到 Apollo_2 的注意事项（下一步）

1. 该模型是 **float32 输入**（不是原 int8 tflite 的 uint8 输入），但模型内部第一步 `Mul + Add` 已完成 `x/127.5-1`，所以**仍喂原始 0-255 像素**，只是 C 侧 buffer 类型要从 `AI_BUFFER_FORMAT_U8` 改为 FLOAT（或转换）。
2. 输出 3 路 float32，shape 与原模型一致（6820×81 / 6820×4 / 6820×4）。
3. 需要在 CubeMX/X-CUBE-AI 里把模型换成这个 ONNX，重新 generate + 编译 + 烧录。
4. **重要**：之前板端输出垃圾的根因更可能是权重文件错配（242/243 权重地址超出 `Apollo_2_Weights.bin` 末尾，见 2026-12-08 工作日志），而非激活量化本身。w8a16 模型用于验证"激活精度"假设；如果换模型后仍垃圾，应优先回去修权重烧录（改用 `network_atonbuf.xSPI2.raw`）。
