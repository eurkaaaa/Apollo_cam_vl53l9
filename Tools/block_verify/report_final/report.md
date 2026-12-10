# 逐 block 验证报告

- 生成时间：2026-12-08 12:43:00
- 模型：`C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx`
- ELF：`D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf`
- 输入：`Input_2_out_0`
- 规模：53 个 block / 65 个张量 / 8.65 MB，差异字节 6,303,649
- 状态分布：DIFF 41、EXACT 2、SKIP 22

## 首个实质分歧

**epoch 11**（该 block 的 `Add_45_out_0` 开始与理论值不符，逐字节命中率 0.01%）

> 之后的所有 block 误差继续向下游传播，因此根因优先看这一块及其前一块。

## 逐 block 明细

| epoch | 张量 | 类型 | 字节 | 布局 | 差异字节 | 命中率 | MAE | 最大误差 | 状态 |
|---:|---|---|---:|---|---:|---:|---:|---:|---|
| 0 | `Input_2_out_0` | uint8 | 196608 | asis[CHW] | 0 | 100.00% | 0.0 | 0 | EXACT |
| 1 | `Identity_1_out_0` | float32 | 109120 | - | - | - | - | - | SKIP |
| 2 | `Quantize_7_out_0` | int8 | 196608 | NHWC | 0 | 100.00% | 0.0 | 0 | EXACT |
| 11 | `Add_45_out_0` | int8 | 98304 | NHWC | 98299 | 0.01% | 92.908 | 196 | DIFF |
| 17 | `Add_72_out_0` | int8 | 32768 | NHWC | 32444 | 0.99% | 72.919 | 207 | DIFF |
| 20 | `Add_87_out_0` | int8 | 32768 | asis[C16HW16] | 32532 | 0.72% | 71.472 | 178 | DIFF |
| 27 | `Add_117_out_0` | int8 | 16384 | NHWC | 16292 | 0.56% | 85.587 | 191 | DIFF |
| 30 | `Add_132_out_0` | int8 | 16384 | asis[C16HW16] | 16358 | 0.16% | 92.015 | 187 | DIFF |
| 33 | `Add_147_out_0` | int8 | 16384 | NHWC | 16319 | 0.40% | 70.382 | 180 | DIFF |
| 39 | `Add_174_out_0` | int8 | 24576 | NHWC | 24501 | 0.31% | 79.289 | 187 | DIFF |
| 42 | `Add_189_out_0` | int8 | 24576 | NHWC | 24556 | 0.08% | 96.286 | 163 | DIFF |
| 50 | `Add_219_out_0` | int8 | 10240 | NHWC | 10222 | 0.18% | 81.276 | 156 | DIFF |
| 53 | `Add_234_out_0` | int8 | 10240 | asis[C20HW20] | 10231 | 0.09% | 84.551 | 156 | DIFF |
| 59 | `Resize_428_out_0` | int8 | 32768 | asis[HWC] | 32470 | 0.91% | 21.284 | 143 | DIFF |
| 60 | `Add_429_out_0` | int8 | 32768 | NHWC | 32683 | 0.26% | 79.477 | 175 | DIFF |
| 66 | `Conv2D_312_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 68 | `Resize_492_out_0` | int8 | 131072 | NHWC | 128386 | 2.05% | 110.3 | 255 | DIFF |
| 69 | `Add_493_out_0` | int8 | 131072 | asis[HWC] | 130917 | 0.12% | 103.712 | 183 | DIFF |
| 74 | `Transpose_305_out_0` | int8 | 1280 | asis[CHW] | 1276 | 0.31% | 117.155 | 174 | DIFF |
| 75 | `Transpose_295_out_0` | int8 | 25920 | asis[CHW] | 25897 | 0.09% | 125.575 | 214 | DIFF |
| 75 | `Transpose_307_out_0` | int8 | 1280 | asis[CHW] | 1276 | 0.31% | 117.155 | 174 | DIFF |
| 76 | `Conv2D_497_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 76 | `Transpose_297_out_0` | int8 | 25920 | asis[CHW] | 25897 | 0.09% | 125.575 | 214 | DIFF |
| 77 | `Conv2D_317_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 82 | `Conv2D_320_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 84 | `Conv2D_505_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 85 | `Conv2D_483_out_0` | fxp16 | 65536 | - | - | - | - | - | SKIP |
| 86 | `Transpose_479_out_0` | int8 | 103680 | asis[CHW] | 103554 | 0.12% | 115.964 | 213 | DIFF |
| 87 | `Transpose_481_out_0` | int8 | 103680 | HWC | 103544 | 0.13% | 115.678 | 215 | DIFF |
| 88 | `Transpose_489_out_0` | int8 | 5120 | asis[CHW] | 5120 | 0.00% | 114.336 | 158 | DIFF |
| 88 | `Conv2D_369_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 89 | `Transpose_491_out_0` | int8 | 5120 | asis[CHW] | 5120 | 0.00% | 114.336 | 158 | DIFF |
| 91 | `Conv2D_328_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 95 | `Conv2D_333_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 95 | `Conv2D_372_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 98 | `Transpose_558_out_0` | int8 | 20480 | asis[CHW] | 20372 | 0.53% | 98.793 | 195 | DIFF |
| 99 | `Transpose_560_out_0` | int8 | 20480 | asis[CHW] | 20372 | 0.53% | 98.793 | 195 | DIFF |
| 100 | `Conv2D_336_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 101 | `Transpose_543_out_0` | int8 | 414720 | NHWC | 414466 | 0.06% | 107.436 | 216 | DIFF |
| 102 | `Transpose_545_out_0` | int8 | 414720 | HWC | 414478 | 0.06% | 107.304 | 216 | DIFF |
| 105 | `Conv2D_344_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 106 | `Conv2D_380_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 109 | `Transpose_355_out_0` | int8 | 6480 | NHWC | 6462 | 0.28% | 108.605 | 213 | DIFF |
| 109 | `Conv2D_362_out_0` | fxp16 | 640 | - | - | - | - | - | SKIP |
| 109 | `Conv2D_352_out_0` | fxp16 | 480 | - | - | - | - | - | SKIP |
| 109 | `Transpose_365_out_0` | int8 | 320 | asis[CHW] | 320 | 0.00% | 118.881 | 170 | DIFF |
| 110 | `Transpose_357_out_0` | int8 | 6480 | asis[CHW] | 6472 | 0.12% | 108.708 | 214 | DIFF |
| 110 | `Conv2D_385_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 110 | `Transpose_367_out_0` | int8 | 320 | asis[CHW] | 320 | 0.00% | 118.881 | 170 | DIFF |
| 113 | `Conv2D_388_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 118 | `Conv2D_396_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 122 | `Conv2D_404_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 126 | `Conv2D_422_out_0` | fxp16 | 160 | - | - | - | - | - | SKIP |
| 126 | `Transpose_425_out_0` | int8 | 80 | asis[CHW] | 80 | 0.00% | 106.787 | 166 | DIFF |
| 127 | `Transpose_415_out_0` | int8 | 1620 | asis[CHW] | 1618 | 0.12% | 121.585 | 212 | DIFF |
| 127 | `Conv2D_412_out_0` | fxp16 | 120 | - | - | - | - | - | SKIP |
| 127 | `Transpose_427_out_0` | int8 | 80 | asis[CHW] | 80 | 0.00% | 106.787 | 166 | DIFF |
| 128 | `Concat_561_out_0` | int8 | 27280 | asis[CHW] | 27257 | 0.08% | 111.628 | 189 | DIFF |
| 129 | `Dequantize_563_out_0` | float32 | 109120 | HWC | 106379 | 2.51% | 6.122033559122331e+37 | 3.4026938617879213e+38 | DIFF |
| 130 | `Transpose_417_out_0` | int8 | 1620 | asis[CHW] | 1618 | 0.12% | 121.585 | 212 | DIFF |
| 131 | `Concat_546_out_0` | int8 | 552420 | asis[CHW] | 552418 | 0.00% | 76.5 | 212 | DIFF |
| 132 | `Softmax_547_out_0` | int8 | 552420 | HWC | 417108 | 24.49% | 116.862 | 255 | DIFF |
| 133 | `Dequantize_549_out_0` | float32 | 2209680 | HWC | 1407333 | 36.31% | 4.288045107442849e+37 | 3.3895831093960248e+38 | DIFF |
| 134 | `Transpose_564_out_0` | float32 | 109120 | asis[CHW] | 109081 | 0.04% | 60627922.325 | 76067008.86961502 | DIFF |
| 135 | `Transpose_550_out_0` | float32 | 2209680 | asis[CHW] | 1919521 | 13.13% | 1.737147506334807e+37 | 3.3968782864822662e+38 | DIFF |
