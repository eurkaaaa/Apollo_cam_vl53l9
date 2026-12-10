# 逐 block 验证报告

- 生成时间：2026-12-08 17:51:16
- 模型：`C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx`
- ELF：`D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf`
- 输入：`Input_2_out_0`
- 规模：53 个 block / 69 个张量 / 9.27 MB，差异字节 6,298,498
- 状态分布：DIFF 41、EXACT 2、MISSING 2、NO_REF 1、SIZE_MISMATCH 1、SKIP 22

## 首个实质分歧

**epoch 11**（该 block 的 `Add_45_out_0` 开始与理论值不符，逐字节命中率 0.00%）

> 之后的所有 block 误差继续向下游传播，因此根因优先看这一块及其前一块。

## 逐 block 明细

| epoch | 角色 | 张量 | 类型 | 字节 | 布局 | 差异字节 | 命中率 | MAE | 最大误差 | 状态 |
|---:|---|---|---|---:|---|---:|---:|---:|---:|---|
| 0 | output | `Input_2_out_0` | uint8 | 196608 | asis[CHW] | 0 | 100.00% | 0.0 | 0 | EXACT |
| 1 | output | `Identity_1_out_0` | float32 | 109120 | - | - | - | - | - | SKIP |
| 2 | output | `Quantize_7_out_0` | int8 | 196608 | NHWC | 0 | 100.00% | 0.0 | 0 | EXACT |
| 11 | input | `Conv2D_42_zero_off_out_73` | uint8 | 589824 | - | - | - | - | - | NO_REF |
| 11 | input | `Conv2D_30_off_bias_out_52` | int8 | 32768 | - | - | - | - | - | SIZE_MISMATCH |
| 11 | output | `Add_45_out_0` | int8 | 98304 | asis[HWC] | 98304 | 0.00% | 93.057 | 181 | DIFF |
| 17 | input | `Conv2D_69_zero_off_out_127` | uint8 | - | - | - | - | - | - | MISSING |
| 17 | input | `Conv2D_57_off_bias_out_106` | int8 | - | - | - | - | - | - | MISSING |
| 17 | output | `Add_72_out_0` | int8 | 32768 | NHWC | 32439 | 1.00% | 72.765 | 201 | DIFF |
| 20 | output | `Add_87_out_0` | int8 | 32768 | asis[C16HW16] | 32540 | 0.70% | 71.327 | 192 | DIFF |
| 27 | output | `Add_117_out_0` | int8 | 16384 | NHWC | 16300 | 0.51% | 85.501 | 184 | DIFF |
| 30 | output | `Add_132_out_0` | int8 | 16384 | NHWC | 16353 | 0.19% | 91.709 | 182 | DIFF |
| 33 | output | `Add_147_out_0` | int8 | 16384 | asis[C16HW16] | 16330 | 0.33% | 70.693 | 175 | DIFF |
| 39 | output | `Add_174_out_0` | int8 | 24576 | asis[C24HW24] | 24506 | 0.28% | 79.954 | 201 | DIFF |
| 42 | output | `Add_189_out_0` | int8 | 24576 | asis[C24HW24] | 24561 | 0.06% | 96.263 | 171 | DIFF |
| 50 | output | `Add_219_out_0` | int8 | 10240 | asis[C20HW20] | 10223 | 0.17% | 81.277 | 167 | DIFF |
| 53 | output | `Add_234_out_0` | int8 | 10240 | NHWC | 10237 | 0.03% | 84.443 | 151 | DIFF |
| 59 | output | `Resize_428_out_0` | int8 | 32768 | NHWC | 32588 | 0.55% | 21.229 | 144 | DIFF |
| 60 | output | `Add_429_out_0` | int8 | 32768 | NHWC | 32679 | 0.27% | 79.4 | 204 | DIFF |
| 66 | output | `Conv2D_312_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 68 | output | `Resize_492_out_0` | int8 | 131072 | NHWC | 128438 | 2.01% | 110.64 | 255 | DIFF |
| 69 | output | `Add_493_out_0` | int8 | 131072 | asis[HWC] | 130921 | 0.12% | 103.678 | 173 | DIFF |
| 74 | output | `Transpose_305_out_0` | int8 | 1280 | NHWC | 1277 | 0.23% | 116.517 | 176 | DIFF |
| 75 | output | `Transpose_295_out_0` | int8 | 25920 | NHWC | 25896 | 0.09% | 125.638 | 211 | DIFF |
| 75 | output | `Transpose_307_out_0` | int8 | 1280 | HWC | 1278 | 0.16% | 116.639 | 178 | DIFF |
| 76 | output | `Conv2D_497_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 76 | output | `Transpose_297_out_0` | int8 | 25920 | asis[CHW] | 25898 | 0.08% | 125.706 | 211 | DIFF |
| 77 | output | `Conv2D_317_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 82 | output | `Conv2D_320_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 84 | output | `Conv2D_505_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 85 | output | `Conv2D_483_out_0` | fxp16 | 65536 | - | - | - | - | - | SKIP |
| 86 | output | `Transpose_479_out_0` | int8 | 103680 | asis[CHW] | 103553 | 0.12% | 115.977 | 215 | DIFF |
| 87 | output | `Transpose_481_out_0` | int8 | 103680 | asis[CHW] | 103553 | 0.12% | 115.977 | 215 | DIFF |
| 88 | output | `Transpose_489_out_0` | int8 | 5120 | asis[CHW] | 5120 | 0.00% | 114.649 | 158 | DIFF |
| 88 | output | `Conv2D_369_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 89 | output | `Transpose_491_out_0` | int8 | 5120 | asis[CHW] | 5120 | 0.00% | 114.649 | 158 | DIFF |
| 91 | output | `Conv2D_328_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 95 | output | `Conv2D_333_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 95 | output | `Conv2D_372_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 98 | output | `Transpose_558_out_0` | int8 | 20480 | asis[CHW] | 20371 | 0.53% | 98.845 | 193 | DIFF |
| 99 | output | `Transpose_560_out_0` | int8 | 20480 | asis[CHW] | 20371 | 0.53% | 98.845 | 193 | DIFF |
| 100 | output | `Conv2D_336_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 101 | output | `Transpose_543_out_0` | int8 | 414720 | NHWC | 414466 | 0.06% | 107.483 | 217 | DIFF |
| 102 | output | `Transpose_545_out_0` | int8 | 414720 | HWC | 414485 | 0.06% | 107.315 | 218 | DIFF |
| 105 | output | `Conv2D_344_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 106 | output | `Conv2D_380_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 109 | output | `Transpose_355_out_0` | int8 | 6480 | asis[CHW] | 6469 | 0.17% | 108.575 | 208 | DIFF |
| 109 | output | `Conv2D_362_out_0` | fxp16 | 640 | - | - | - | - | - | SKIP |
| 109 | output | `Conv2D_352_out_0` | fxp16 | 480 | - | - | - | - | - | SKIP |
| 109 | output | `Transpose_365_out_0` | int8 | 320 | asis[CHW] | 320 | 0.00% | 118.903 | 172 | DIFF |
| 110 | output | `Transpose_357_out_0` | int8 | 6480 | asis[CHW] | 6469 | 0.17% | 108.575 | 208 | DIFF |
| 110 | output | `Conv2D_385_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 110 | output | `Transpose_367_out_0` | int8 | 320 | asis[CHW] | 320 | 0.00% | 118.903 | 172 | DIFF |
| 113 | output | `Conv2D_388_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 118 | output | `Conv2D_396_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 122 | output | `Conv2D_404_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 126 | output | `Conv2D_422_out_0` | fxp16 | 160 | - | - | - | - | - | SKIP |
| 126 | output | `Transpose_425_out_0` | int8 | 80 | asis[CHW] | 79 | 1.25% | 106.85 | 167 | DIFF |
| 127 | output | `Transpose_415_out_0` | int8 | 1620 | asis[CHW] | 1618 | 0.12% | 121.449 | 211 | DIFF |
| 127 | output | `Conv2D_412_out_0` | fxp16 | 120 | - | - | - | - | - | SKIP |
| 127 | output | `Transpose_427_out_0` | int8 | 80 | asis[CHW] | 79 | 1.25% | 106.85 | 167 | DIFF |
| 128 | output | `Concat_561_out_0` | int8 | 27280 | HWC | 27247 | 0.12% | 111.505 | 193 | DIFF |
| 129 | output | `Dequantize_563_out_0` | float32 | 109120 | HWC | 106450 | 2.45% | 6.122033559122331e+37 | 3.4026938617879213e+38 | DIFF |
| 130 | output | `Transpose_417_out_0` | int8 | 1620 | asis[CHW] | 1618 | 0.12% | 121.449 | 211 | DIFF |
| 131 | output | `Concat_546_out_0` | int8 | 552420 | HWC | 552419 | 0.00% | 76.962 | 209 | DIFF |
| 132 | output | `Softmax_547_out_0` | int8 | 552420 | HWC | 417488 | 24.43% | 116.86 | 255 | DIFF |
| 133 | output | `Dequantize_549_out_0` | float32 | 2209680 | HWC | 1406882 | 36.33% | 4.277209435321326e+37 | 3.3895831093960248e+38 | DIFF |
| 134 | output | `Transpose_564_out_0` | float32 | 109120 | asis[CHW] | 109085 | 0.03% | 60627922.324 | 76067008.84673041 | DIFF |
| 135 | output | `Transpose_550_out_0` | float32 | 2209680 | asis[CHW] | 1914148 | 13.37% | 1.7156798826698686e+37 | 3.3963866408734737e+38 | DIFF |
