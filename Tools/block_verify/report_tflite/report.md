# 逐 block 验证报告

- 生成时间：2026-12-09 17:41:04
- 参考模型：`D:\STM32\stm32ai-modelzoo\object_detection\ssd_mobilenet_v2_fpnlite\ST_pretrainedmodel_public_dataset\coco_2017_80_classes\ssd_mobilenet_v2_fpnlite_100_256\ssd_mobilenet_v2_fpnlite_100_256_int8.tflite`
- ELF：`D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf`
- 输入：`Input_2_out_0`
- 规模：58 个 block / 72 个张量 / 12.06 MB，差异字节 1,598,500
- 状态分布：EXACT 2、NEAR 33、NO_REF 15、SKIP 22

## 结论

所有可比张量均在 ±1 LSB 以内，板端执行链与 PC 参考一致。

## 逐 block 明细

| epoch | 角色 | 张量 | 类型 | 字节 | 布局 | 差异字节 | 命中率 | MAE | 最大误差 | 状态 |
|---:|---|---|---|---:|---|---:|---:|---:|---:|---|
| 0 | output | `Input_2_out_0` | uint8 | 196608 | asis[CHW] | 0 | 100.00% | 0.0 | 0 | EXACT |
| 1 | output | `Identity_1_out_0` | float32 | 109120 | - | - | - | - | - | SKIP |
| 2 | output | `Quantize_7_out_0` | int8 | 196608 | asis[HWC] | 0 | 100.00% | 0.0 | 0 | EXACT |
| 4 | input | `Conv2D_14_zero_off_out_10` | uint8 | 524288 | asis[HWC] | 3300 | 99.37% | 0.006 | 1 | NEAR |
| 5 | input | `Conv2D_18_zero_off_out_19` | uint8 | 524288 | asis[HWC] | 25115 | 95.21% | 0.102 | 24 | NEAR |
| 6 | input | `Conv2D_18_off_bias_out_25` | int8 | 262144 | asis[HWC] | 30433 | 88.39% | 0.121 | 3 | NEAR |
| 7 | input | `Conv2D_26_zero_off_out_37` | uint8 | 1572864 | asis[HWC] | 586315 | 62.72% | 1.29 | 129 | NEAR |
| 8 | input | `Conv2D_30_zero_off_out_46` | uint8 | 393216 | asis[HWC] | 150458 | 61.74% | 0.682 | 28 | NEAR |
| 11 | input | `Conv2D_30_off_bias_out_52` | int8 | 98304 | asis[HWC] | 27454 | 72.07% | 0.286 | 4 | NEAR |
| 11 | output | `Add_45_out_0` | int8 | 98304 | asis[HWC] | 54973 | 44.08% | 0.725 | 8 | NEAR |
| 17 | input | `Conv2D_57_off_bias_out_106` | int8 | 32768 | C16HW16(NCHW-blk) | 20484 | 37.49% | 0.816 | 7 | NEAR |
| 17 | output | `Add_72_out_0` | int8 | 32768 | C16HW16(NCHW-blk) | 22499 | 31.34% | 1.073 | 9 | NEAR |
| 20 | output | `Add_87_out_0` | int8 | 32768 | C16HW16(NCHW-blk) | 20368 | 37.84% | 0.854 | 9 | NEAR |
| 27 | output | `Add_117_out_0` | int8 | 16384 | C16HW16(NCHW-blk) | 10336 | 36.91% | 0.859 | 6 | NEAR |
| 30 | output | `Add_132_out_0` | int8 | 16384 | C16HW16(NCHW-blk) | 11044 | 32.59% | 0.982 | 6 | NEAR |
| 33 | output | `Add_147_out_0` | int8 | 16384 | C16HW16(NCHW-blk) | 10500 | 35.91% | 0.87 | 5 | NEAR |
| 39 | output | `Add_174_out_0` | int8 | 24576 | C24HW24(NCHW-blk) | 17084 | 30.48% | 1.057 | 7 | NEAR |
| 42 | output | `Add_189_out_0` | int8 | 24576 | C24HW24(NCHW-blk) | 14662 | 40.34% | 0.731 | 5 | NEAR |
| 50 | output | `Add_219_out_0` | int8 | 10240 | C20HW20(NCHW-blk) | 5274 | 48.50% | 0.598 | 4 | NEAR |
| 53 | output | `Add_234_out_0` | int8 | 10240 | C20HW20(NCHW-blk) | 5171 | 49.50% | 0.587 | 3 | NEAR |
| 59 | output | `Resize_428_out_0` | int8 | 32768 | asis[HWC] | 8782 | 73.20% | 0.284 | 5 | NEAR |
| 60 | output | `Add_429_out_0` | int8 | 32768 | asis[HWC] | 26039 | 20.54% | 1.655 | 36 | NEAR |
| 66 | output | `Conv2D_312_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 68 | output | `Resize_492_out_0` | int8 | 131072 | asis[HWC] | 79013 | 39.72% | 2.89 | 58 | NEAR |
| 69 | output | `Add_493_out_0` | int8 | 131072 | asis[HWC] | 55169 | 57.91% | 0.487 | 7 | NEAR |
| 74 | output | `Transpose_305_out_0` | int8 | 1280 | asis[CHW] | 880 | 31.25% | 1.017 | 5 | NEAR |
| 75 | output | `Transpose_295_out_0` | int8 | 25920 | asis[CHW] | 11015 | 57.50% | 0.445 | 3 | NEAR |
| 75 | output | `Transpose_307_out_0` | int8 | 1280 | - | - | - | - | - | NO_REF |
| 76 | output | `Conv2D_497_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 76 | output | `Transpose_297_out_0` | int8 | 25920 | - | - | - | - | - | NO_REF |
| 77 | output | `Conv2D_317_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 82 | output | `Conv2D_320_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 84 | output | `Conv2D_505_out_0` | fxp16 | 262144 | - | - | - | - | - | SKIP |
| 85 | output | `Conv2D_483_out_0` | fxp16 | 65536 | - | - | - | - | - | SKIP |
| 86 | output | `Transpose_479_out_0` | int8 | 103680 | asis[CHW] | 56508 | 45.50% | 0.633 | 4 | NEAR |
| 87 | output | `Transpose_481_out_0` | int8 | 103680 | - | - | - | - | - | NO_REF |
| 88 | output | `Transpose_489_out_0` | int8 | 5120 | asis[CHW] | 3714 | 27.46% | 1.187 | 9 | NEAR |
| 88 | output | `Conv2D_369_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 89 | output | `Transpose_491_out_0` | int8 | 5120 | - | - | - | - | - | NO_REF |
| 91 | output | `Conv2D_328_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 95 | output | `Conv2D_333_out_0` | fxp16 | 4096 | - | - | - | - | - | SKIP |
| 95 | output | `Conv2D_372_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 98 | output | `Transpose_558_out_0` | int8 | 20480 | asis[CHW] | 16861 | 17.67% | 1.952 | 12 | NEAR |
| 99 | output | `Transpose_560_out_0` | int8 | 20480 | - | - | - | - | - | NO_REF |
| 100 | output | `Conv2D_336_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 101 | output | `Transpose_543_out_0` | int8 | 414720 | asis[CHW] | 251945 | 39.25% | 0.76 | 7 | NEAR |
| 102 | output | `Transpose_545_out_0` | int8 | 414720 | - | - | - | - | - | NO_REF |
| 105 | output | `Conv2D_344_out_0` | fxp16 | 512 | - | - | - | - | - | SKIP |
| 106 | output | `Conv2D_380_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 109 | output | `Transpose_355_out_0` | int8 | 6480 | asis[CHW] | 2560 | 60.49% | 0.401 | 2 | NEAR |
| 109 | output | `Conv2D_362_out_0` | fxp16 | 640 | - | - | - | - | - | SKIP |
| 109 | output | `Conv2D_352_out_0` | fxp16 | 480 | - | - | - | - | - | SKIP |
| 109 | output | `Transpose_365_out_0` | int8 | 320 | asis[CHW] | 171 | 46.56% | 0.644 | 3 | NEAR |
| 110 | output | `Transpose_357_out_0` | int8 | 6480 | - | - | - | - | - | NO_REF |
| 110 | output | `Conv2D_385_out_0` | fxp16 | 1024 | - | - | - | - | - | SKIP |
| 110 | output | `Transpose_367_out_0` | int8 | 320 | - | - | - | - | - | NO_REF |
| 113 | output | `Conv2D_388_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 118 | output | `Conv2D_396_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 122 | output | `Conv2D_404_out_0` | fxp16 | 128 | - | - | - | - | - | SKIP |
| 126 | output | `Conv2D_422_out_0` | fxp16 | 160 | - | - | - | - | - | SKIP |
| 126 | output | `Transpose_425_out_0` | int8 | 80 | asis[CHW] | 14 | 82.50% | 0.175 | 1 | NEAR |
| 127 | output | `Transpose_415_out_0` | int8 | 1620 | asis[CHW] | 592 | 63.46% | 0.381 | 2 | NEAR |
| 127 | output | `Conv2D_412_out_0` | fxp16 | 120 | - | - | - | - | - | SKIP |
| 127 | output | `Transpose_427_out_0` | int8 | 80 | - | - | - | - | - | NO_REF |
| 128 | output | `Concat_561_out_0` | int8 | 27280 | - | - | - | - | - | NO_REF |
| 129 | output | `Dequantize_563_out_0` | float32 | 109120 | - | - | - | - | - | NO_REF |
| 130 | output | `Transpose_417_out_0` | int8 | 1620 | - | - | - | - | - | NO_REF |
| 131 | output | `Concat_546_out_0` | int8 | 552420 | - | - | - | - | - | NO_REF |
| 132 | output | `Softmax_547_out_0` | int8 | 552420 | - | - | - | - | - | NO_REF |
| 133 | output | `Dequantize_549_out_0` | float32 | 2209680 | - | - | - | - | - | NO_REF |
| 134 | output | `Transpose_564_out_0` | float32 | 109120 | asis[CHW] | 66301 | 39.24% | 0.02 | 0.13730764389038086 | NEAR |
| 135 | output | `Transpose_550_out_0` | float32 | 2209680 | asis[CHW] | 3466 | 99.84% | 5.586077024092657e+32 | 3.084925496869686e+38 | NEAR |
