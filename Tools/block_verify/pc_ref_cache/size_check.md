# PC 端各层输出缓存 -- 大小对照

- 输入：`D:\STM32\STM32CubeIDE\Apollo_2\Tools\epoch_validation\board_dumps\run_all\epoch000_Input_2_out_0.bin`
- 参考模型：`C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx`
- 板端 dump：`D:\STM32\STM32CubeIDE\Apollo_2\Tools\epoch_validation\board_dumps\run_all`
- 缓存目录：`D:\STM32\STM32CubeIDE\Apollo_2\Tools\block_verify\pc_ref_cache`（43 个 .bin）
- 布局模式：`match-board（可直接 fc 比字节）`

**字节数一致 37 层 / 不一致 0 层**（其余为 NO_REF / SKIP / 无板端 dump）

> 结构没变时字节数应全部一致；若某层 SIZE_DIFF，说明两端对该层的 shape/dtype 认知不同。
> 字节数一致但内容 DIFF，则指向权重内容错位（与权重寻址越界的判断吻合）。

| epoch | 张量 | 类型 | 板端字节 | PC字节 | 大小 | 布局 |
|---:|---|---|---:|---:|---|---|
| 0 | Input_2_out_0 | uint8 | 196608 | 196608 | OK | asis[CHW] |
| 1 | Identity_1_out_0 | float32 | 109120 | - | SKIP | - |
| 2 | Quantize_7_out_0 | int8 | 196608 | 196608 | OK | NHWC |
| 11 | Add_45_out_0 | int8 | 98304 | 98304 | OK | asis[HWC] |
| 17 | Add_72_out_0 | int8 | 32768 | 32768 | OK | asis[C16HW16] |
| 20 | Add_87_out_0 | int8 | 32768 | 32768 | OK | asis[C16HW16] |
| 27 | Add_117_out_0 | int8 | 16384 | 16384 | OK | NHWC |
| 30 | Add_132_out_0 | int8 | 16384 | 16384 | OK | asis[C16HW16] |
| 33 | Add_147_out_0 | int8 | 16384 | 16384 | OK | NHWC |
| 39 | Add_174_out_0 | int8 | 24576 | 24576 | OK | NHWC |
| 42 | Add_189_out_0 | int8 | 24576 | 24576 | OK | NHWC |
| 50 | Add_219_out_0 | int8 | 10240 | 10240 | OK | NHWC |
| 53 | Add_234_out_0 | int8 | 10240 | 10240 | OK | NHWC |
| 59 | Resize_428_out_0 | int8 | 32768 | 32768 | OK | asis[HWC] |
| 60 | Add_429_out_0 | int8 | 32768 | 32768 | OK | NHWC |
| 66 | Conv2D_312_out_0 | fxp16 | 512 | - | SKIP | - |
| 68 | Resize_492_out_0 | int8 | 131072 | 131072 | OK | NHWC |
| 69 | Add_493_out_0 | int8 | 131072 | 131072 | OK | asis[HWC] |
| 74 | Transpose_305_out_0 | int8 | 1280 | 1280 | OK | asis[CHW] |
| 75 | Transpose_295_out_0 | int8 | 25920 | 25920 | OK | NHWC |
| 75 | Transpose_307_out_0 | int8 | - | 1280 | NO_BOARD_DUMP | asis |
| 76 | Conv2D_497_out_0 | fxp16 | 262144 | - | SKIP | - |
| 76 | Transpose_297_out_0 | int8 | - | 25920 | NO_BOARD_DUMP | asis |
| 77 | Conv2D_317_out_0 | fxp16 | 4096 | - | SKIP | - |
| 82 | Conv2D_320_out_0 | fxp16 | 512 | - | SKIP | - |
| 84 | Conv2D_505_out_0 | fxp16 | 262144 | - | SKIP | - |
| 85 | Conv2D_483_out_0 | fxp16 | 65536 | - | SKIP | - |
| 86 | Transpose_479_out_0 | int8 | 103680 | 103680 | OK | NHWC |
| 87 | Transpose_481_out_0 | int8 | 103680 | 103680 | OK | HWC |
| 88 | Transpose_489_out_0 | int8 | 5120 | 5120 | OK | asis[CHW] |
| 88 | Conv2D_369_out_0 | fxp16 | - | - | SKIP | - |
| 89 | Transpose_491_out_0 | int8 | 5120 | 5120 | OK | asis[CHW] |
| 91 | Conv2D_328_out_0 | fxp16 | 512 | - | SKIP | - |
| 95 | Conv2D_333_out_0 | fxp16 | 4096 | - | SKIP | - |
| 95 | Conv2D_372_out_0 | fxp16 | - | - | SKIP | - |
| 98 | Transpose_558_out_0 | int8 | 20480 | 20480 | OK | asis[CHW] |
| 99 | Transpose_560_out_0 | int8 | 20480 | 20480 | OK | asis[CHW] |
| 100 | Conv2D_336_out_0 | fxp16 | 512 | - | SKIP | - |
| 101 | Transpose_543_out_0 | int8 | 414720 | 414720 | OK | NHWC |
| 102 | Transpose_545_out_0 | int8 | 414720 | 414720 | OK | HWC |
| 105 | Conv2D_344_out_0 | fxp16 | 512 | - | SKIP | - |
| 106 | Conv2D_380_out_0 | fxp16 | 128 | - | SKIP | - |
| 109 | Transpose_355_out_0 | int8 | 6480 | 6480 | OK | NHWC |
| 109 | Conv2D_362_out_0 | fxp16 | - | - | SKIP | - |
| 109 | Conv2D_352_out_0 | fxp16 | - | - | SKIP | - |
| 109 | Transpose_365_out_0 | int8 | - | 320 | NO_BOARD_DUMP | asis |
| 110 | Transpose_357_out_0 | int8 | 6480 | 6480 | OK | HWC |
| 110 | Conv2D_385_out_0 | fxp16 | - | - | SKIP | - |
| 110 | Transpose_367_out_0 | int8 | - | 320 | NO_BOARD_DUMP | asis |
| 113 | Conv2D_388_out_0 | fxp16 | 128 | - | SKIP | - |
| 118 | Conv2D_396_out_0 | fxp16 | 128 | - | SKIP | - |
| 122 | Conv2D_404_out_0 | fxp16 | 128 | - | SKIP | - |
| 126 | Conv2D_422_out_0 | fxp16 | 160 | - | SKIP | - |
| 126 | Transpose_425_out_0 | int8 | - | 80 | NO_BOARD_DUMP | asis |
| 127 | Transpose_415_out_0 | int8 | 1620 | 1620 | OK | asis[CHW] |
| 127 | Conv2D_412_out_0 | fxp16 | - | - | SKIP | - |
| 127 | Transpose_427_out_0 | int8 | - | 80 | NO_BOARD_DUMP | asis |
| 128 | Concat_561_out_0 | int8 | 27280 | 27280 | OK | HWC |
| 129 | Dequantize_563_out_0 | float32 | 109120 | 109120 | OK | HWC |
| 130 | Transpose_417_out_0 | int8 | 1620 | 1620 | OK | asis[CHW] |
| 131 | Concat_546_out_0 | int8 | 552420 | 552420 | OK | asis[CHW] |
| 132 | Softmax_547_out_0 | int8 | 552420 | 552420 | OK | HWC |
| 133 | Dequantize_549_out_0 | float32 | 2209680 | 2209680 | OK | HWC |
| 134 | Transpose_564_out_0 | float32 | 109120 | 109120 | OK | asis[CHW] |
| 135 | Transpose_550_out_0 | float32 | 2209680 | 2209680 | OK | asis[CHW] |