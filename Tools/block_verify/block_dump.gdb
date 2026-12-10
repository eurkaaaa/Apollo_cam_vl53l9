# ==============================================================================
# block_dump.gdb — Apollo_2 逐 block(epoch) 输出抓取脚本（自动生成，勿手改）
# 生成时间 : 2026-12-09T17:14:40
# 生成工具 : gen_block_gdb.py
# ELF      : D:\STM32\STM32CubeIDE\Apollo_2\STM32CubeIDE\Appli\Debug\Apollo_2_Appli.elf
# 断点来源 : ELF Apollo_2_Appli.elf: 135 个 End 回调、128 个 Start 回调
# 规模     : 58 个 block / 72 个张量 / 12.06 MB
#
# 用法（二选一）：
#   A. 交互：arm-none-eabi-gdb -q <elf> -x block_dump.gdb
#              然后 (gdb) continue        # 开始跑，每个断点自动 dump 并继续
#   B. 批处理：arm-none-eabi-gdb -batch -q <elf> -x block_dump.gdb -ex continue
#
# 断点位置说明：常规 epoch 在 End_EpochBlock_N 入口 dump（输出已写入且尚未被复用）。
# 例外：SW 算子（Resize/Softmax/DequantizeLinear）的计算写在 End_EpochBlock_N
# 函数体内部，入口处还是旧 buffer；这类 block 的 dump 已自动延后到下一 epoch 的
# Start 回调（见 manifest 的 dump_deferred / dump_reason）。
# 必须在上板调试会话中一次推理内完成全部抓取。
# ==============================================================================

set pagination off
set confirm off
set height 0
set width 0
set print elements 0
set breakpoint pending on
set logging file D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/bv_session.log
set logging overwrite on
set logging enabled on
printf "BV|init|logging=D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/bv_session.log\n"
delete breakpoints
printf "BV|init|old breakpoints cleared\n"
set $bv_blocks = 0
set $bv_dumps = 0

define bv_clear
  delete breakpoints
  printf "BV|cleared\n"
end

document bv_clear
  删除本脚本安装的全部断点
end

define bv_status
  printf "BV|status|blocks=%d|dumps=%d\n", $bv_blocks, $bv_dumps
  info breakpoints
end

document bv_status
  显示已安装断点数与已 dump 次数
end

define bv_disable
  disable breakpoints
  printf "BV|disabled\n"
end

document bv_disable
  临时禁用全部断点（clear 是删除，disable 可再 enable）
end


# ---- epoch 000  (1 个输出) ----
#      Input_2_out_0 (+1 别名)  uint8 [1, 256, 256, 3] @0x342E0000 196608B

# ---- epoch 001  (1 个输出) ----
#      Identity_1_out_0  float32 [1, 6820, 4] @0x34200000 109120B  [写操作被优化省略]

# ---- epoch 002  (1 个输出) ----
#      Quantize_7_out_0  int8 [1, 3, 256, 256] @0x34310000 196608B

# ---- epoch 004  (0 个输出) ----

# ---- epoch 005  (0 个输出) ----

# ---- epoch 006  (0 个输出) ----

# ---- epoch 007  (0 个输出) ----

# ---- epoch 008  (0 个输出) ----

# ---- epoch 011  (1 个输出) ----
#      Add_45_out_0  int8 [1, 24, 64, 64] @0x342E0000 98304B

# ---- epoch 017  (1 个输出) ----
#      Add_72_out_0  int8 [1, 32, 32, 32] @0x34270000 32768B

# ---- epoch 020  (1 个输出) ----
#      Add_87_out_0  int8 [1, 32, 32, 32] @0x34340000 32768B

# ---- epoch 027  (1 个输出) ----
#      Add_117_out_0  int8 [1, 64, 16, 16] @0x34314000 16384B

# ---- epoch 030  (1 个输出) ----
#      Add_132_out_0  int8 [1, 64, 16, 16] @0x34310000 16384B

# ---- epoch 033  (1 个输出) ----
#      Add_147_out_0  int8 [1, 64, 16, 16] @0x34314000 16384B

# ---- epoch 039  (1 个输出) ----
#      Add_174_out_0  int8 [1, 96, 16, 16] @0x3432E000 24576B

# ---- epoch 042  (1 个输出) ----
#      Add_189_out_0  int8 [1, 96, 16, 16] @0x34298000 24576B

# ---- epoch 050  (1 个输出) ----
#      Add_219_out_0  int8 [1, 160, 8, 8] @0x34300800 10240B

# ---- epoch 053  (1 个输出) ----
#      Add_234_out_0  int8 [1, 160, 8, 8] @0x342FE000 10240B

# ---- epoch 059  (1 个输出) ----
#      Resize_428_out_0  int8 [1, 128, 16, 16] @0x342E0000 32768B
# [deferred] SW 算子在 End_EpochBlock_59 函数体内执行，输出 dump 延后到 Start_EpochBlock_60

# ---- epoch 060  (1 个输出) ----
#      Add_429_out_0  int8 [1, 128, 16, 16] @0x342E8000 32768B

# ---- epoch 066  (1 个输出) ----
#      Conv2D_312_out_0  fxp16 [1, 128, 4, 4] @0x3434F540 512B

# ---- epoch 068  (1 个输出) ----
#      Resize_492_out_0  int8 [1, 128, 32, 32] @0x342E0000 131072B
# [deferred] SW 算子在 End_EpochBlock_68 函数体内执行，输出 dump 延后到 Start_EpochBlock_69

# ---- epoch 069  (1 个输出) ----
#      Add_493_out_0  int8 [1, 128, 32, 32] @0x34300000 131072B

# ---- epoch 074  (1 个输出) ----
#      Transpose_305_out_0  int8 [1, 8, 8, 20] @0x3434F540 1280B

# ---- epoch 075  (2 个输出) ----
#      Transpose_295_out_0  int8 [1, 8, 8, 405] @0x34348000 25920B
#      Transpose_307_out_0  int8 [1, 4, 1, 320] @0x342DB940 1280B

# ---- epoch 076  (2 个输出) ----
#      Conv2D_497_out_0  fxp16 [1, 128, 32, 32] @0x342E0000 262144B
#      Transpose_297_out_0  int8 [1, 81, 1, 320] @0x342D5400 25920B

# ---- epoch 077  (1 个输出) ----
#      Conv2D_317_out_0  fxp16 [1, 128, 4, 4] @0x3434A000 4096B

# ---- epoch 082  (1 个输出) ----
#      Conv2D_320_out_0  fxp16 [1, 128, 4, 4] @0x3434B800 512B

# ---- epoch 084  (1 个输出) ----
#      Conv2D_505_out_0  fxp16 [1, 128, 32, 32] @0x342E0000 262144B

# ---- epoch 085  (1 个输出) ----
#      Conv2D_483_out_0  fxp16 [1, 128, 16, 16] @0x34320000 65536B

# ---- epoch 086  (1 个输出) ----
#      Transpose_479_out_0  int8 [1, 16, 16, 405] @0x342E0000 103680B

# ---- epoch 087  (1 个输出) ----
#      Transpose_481_out_0  int8 [1, 81, 1, 1280] @0x3421AA40 103680B

# ---- epoch 088  (2 个输出) ----
#      Transpose_489_out_0  int8 [1, 16, 16, 20] @0x34345000 5120B
#      Conv2D_369_out_0  fxp16 [1, 128, 2, 2] @0x3434E800 1024B

# ---- epoch 089  (1 个输出) ----
#      Transpose_491_out_0  int8 [1, 4, 1, 1280] @0x3434CC00 5120B

# ---- epoch 091  (1 个输出) ----
#      Conv2D_328_out_0  fxp16 [1, 128, 4, 4] @0x3434E800 512B

# ---- epoch 095  (2 个输出) ----
#      Conv2D_333_out_0  fxp16 [1, 128, 4, 4] @0x34348000 4096B
#      Conv2D_372_out_0  fxp16 [1, 128, 2, 2] @0x3434F000 1024B

# ---- epoch 098  (1 个输出) ----
#      Transpose_558_out_0  int8 [1, 32, 32, 20] @0x3430A000 20480B

# ---- epoch 099  (1 个输出) ----
#      Transpose_560_out_0  int8 [1, 4, 1, 5120] @0x34233F40 20480B

# ---- epoch 100  (1 个输出) ----
#      Conv2D_336_out_0  fxp16 [1, 128, 4, 4] @0x3434F200 512B

# ---- epoch 101  (1 个输出) ----
#      Transpose_543_out_0  int8 [1, 32, 32, 405] @0x342E0000 414720B

# ---- epoch 102  (1 个输出) ----
#      Transpose_545_out_0  int8 [1, 81, 1, 5120] @0x34270000 414720B

# ---- epoch 105  (1 个输出) ----
#      Conv2D_344_out_0  fxp16 [1, 128, 4, 4] @0x342E0800 512B

# ---- epoch 106  (1 个输出) ----
#      Conv2D_380_out_0  fxp16 [1, 128, 2, 2] @0x3434FC00 128B

# ---- epoch 109  (4 个输出) ----
#      Transpose_355_out_0  int8 [1, 4, 4, 405] @0x342E0000 6480B
#      Conv2D_362_out_0  fxp16 [1, 20, 4, 4] @0x3434F800 640B
#      Conv2D_352_out_0  fxp16 [1, 405, 4, 4] @0x3434E800 480B
#      Transpose_365_out_0  int8 [1, 4, 4, 20] @0x3434E9E0 320B

# ---- epoch 110  (3 个输出) ----
#      Transpose_357_out_0  int8 [1, 81, 1, 80] @0x343014D0 6480B
#      Conv2D_385_out_0  fxp16 [1, 128, 2, 2] @0x3434E000 1024B
#      Transpose_367_out_0  int8 [1, 4, 1, 80] @0x3434EB20 320B

# ---- epoch 113  (1 个输出) ----
#      Conv2D_388_out_0  fxp16 [1, 128, 2, 2] @0x3434E800 128B

# ---- epoch 118  (1 个输出) ----
#      Conv2D_396_out_0  fxp16 [1, 128, 2, 2] @0x3434E400 128B

# ---- epoch 122  (1 个输出) ----
#      Conv2D_404_out_0  fxp16 [1, 128, 2, 2] @0x3434E800 128B

# ---- epoch 126  (2 个输出) ----
#      Conv2D_422_out_0  fxp16 [1, 20, 2, 2] @0x3434EA00 160B
#      Transpose_425_out_0  int8 [1, 2, 2, 20] @0x3434EC60 80B

# ---- epoch 127  (3 个输出) ----
#      Transpose_415_out_0  int8 [1, 2, 2, 405] @0x3434E000 1620B
#      Conv2D_412_out_0  fxp16 [1, 405, 2, 2] @0x3434EAA0 120B
#      Transpose_427_out_0  int8 [1, 4, 1, 20] @0x3434E660 80B

# ---- epoch 128  (1 个输出) ----
#      Concat_561_out_0  int8 [1, 4, 6820] @0x342FAA40 27280B

# ---- epoch 129  (1 个输出) ----
#      Dequantize_563_out_0  float32 [1, 4, 6820] @0x342E0000 109120B
# [deferred] SW 算子在 End_EpochBlock_129 函数体内执行，输出 dump 延后到 Start_EpochBlock_130

# ---- epoch 130  (1 个输出) ----
#      Transpose_417_out_0  int8 [1, 81, 1, 20] @0x3434E660 1620B

# ---- epoch 131  (1 个输出) ----
#      Concat_546_out_0  int8 [1, 81, 6820] @0x34100000 552420B

# ---- epoch 132  (1 个输出) ----
#      Softmax_547_out_0  int8 [1, 81, 6820] @0x3421AA40 552420B
# [deferred] SW 算子在 End_EpochBlock_132 函数体内执行，Start_EpochBlock_133 不存在，退到 End_EpochBlock_133 入口

# ---- epoch 133  (1 个输出) ----
#      Dequantize_549_out_0  float32 [1, 81, 6820] @0x90000000 2209680B
# [deferred] SW 算子在 End_EpochBlock_133 函数体内执行，输出 dump 延后到 Start_EpochBlock_134

# ---- epoch 134  (1 个输出) ----
#      Transpose_564_out_0  float32 [1, 6820, 4] @0x342FAA40 109120B

# ---- epoch 135  (1 个输出) ----
#      Transpose_550_out_0  float32 [1, 6820, 81] @0x9021B790 2209680B

# ---- breakpoint LL_ATON_End_EpochBlock_1 ----
break LL_ATON_End_EpochBlock_1
commands
  silent
  printf "BV|start|1\n"
  printf "BV|dump|1|Identity_1_out_0|0x34200000|109120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch001_Identity_1_out_0.bin 0x34200000 0x3421AA40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_100 ----
break LL_ATON_End_EpochBlock_100
commands
  silent
  printf "BV|start|100\n"
  printf "BV|dump|100|Conv2D_336_out_0|0x3434F200|512\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch100_Conv2D_336_out_0.bin 0x3434F200 0x3434F400
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_101 ----
break LL_ATON_End_EpochBlock_101
commands
  silent
  printf "BV|start|101\n"
  printf "BV|dump|101|Transpose_543_out_0|0x342E0000|414720\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch101_Transpose_543_out_0.bin 0x342E0000 0x34345400
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_102 ----
break LL_ATON_End_EpochBlock_102
commands
  silent
  printf "BV|start|102\n"
  printf "BV|dump|102|Transpose_545_out_0|0x34270000|414720\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch102_Transpose_545_out_0.bin 0x34270000 0x342D5400
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_105 ----
break LL_ATON_End_EpochBlock_105
commands
  silent
  printf "BV|start|105\n"
  printf "BV|dump|105|Conv2D_344_out_0|0x342E0800|512\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch105_Conv2D_344_out_0.bin 0x342E0800 0x342E0A00
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_106 ----
break LL_ATON_End_EpochBlock_106
commands
  silent
  printf "BV|start|106\n"
  printf "BV|dump|106|Conv2D_380_out_0|0x3434FC00|128\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch106_Conv2D_380_out_0.bin 0x3434FC00 0x3434FC80
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_109 ----
break LL_ATON_End_EpochBlock_109
commands
  silent
  printf "BV|start|109\n"
  printf "BV|dump|109|Transpose_355_out_0|0x342E0000|6480\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch109_Transpose_355_out_0.bin 0x342E0000 0x342E1950
  printf "BV|dump|109|Conv2D_362_out_0|0x3434F800|640\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch109_Conv2D_362_out_0.bin 0x3434F800 0x3434FA80
  printf "BV|dump|109|Conv2D_352_out_0|0x3434E800|480\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch109_Conv2D_352_out_0.bin 0x3434E800 0x3434E9E0
  printf "BV|dump|109|Transpose_365_out_0|0x3434E9E0|320\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch109_Transpose_365_out_0.bin 0x3434E9E0 0x3434EB20
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_11 ----
break LL_ATON_End_EpochBlock_11
commands
  silent
  printf "BV|start|11\n"
  printf "BV|dump|11|Add_45_out_0|0x342E0000|98304\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch011_Add_45_out_0.bin 0x342E0000 0x342F8000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_110 ----
break LL_ATON_End_EpochBlock_110
commands
  silent
  printf "BV|start|110\n"
  printf "BV|dump|110|Transpose_357_out_0|0x343014D0|6480\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch110_Transpose_357_out_0.bin 0x343014D0 0x34302E20
  printf "BV|dump|110|Conv2D_385_out_0|0x3434E000|1024\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch110_Conv2D_385_out_0.bin 0x3434E000 0x3434E400
  printf "BV|dump|110|Transpose_367_out_0|0x3434EB20|320\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch110_Transpose_367_out_0.bin 0x3434EB20 0x3434EC60
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_113 ----
break LL_ATON_End_EpochBlock_113
commands
  silent
  printf "BV|start|113\n"
  printf "BV|dump|113|Conv2D_388_out_0|0x3434E800|128\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch113_Conv2D_388_out_0.bin 0x3434E800 0x3434E880
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_118 ----
break LL_ATON_End_EpochBlock_118
commands
  silent
  printf "BV|start|118\n"
  printf "BV|dump|118|Conv2D_396_out_0|0x3434E400|128\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch118_Conv2D_396_out_0.bin 0x3434E400 0x3434E480
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_122 ----
break LL_ATON_End_EpochBlock_122
commands
  silent
  printf "BV|start|122\n"
  printf "BV|dump|122|Conv2D_404_out_0|0x3434E800|128\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch122_Conv2D_404_out_0.bin 0x3434E800 0x3434E880
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_126 ----
break LL_ATON_End_EpochBlock_126
commands
  silent
  printf "BV|start|126\n"
  printf "BV|dump|126|Conv2D_422_out_0|0x3434EA00|160\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch126_Conv2D_422_out_0.bin 0x3434EA00 0x3434EAA0
  printf "BV|dump|126|Transpose_425_out_0|0x3434EC60|80\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch126_Transpose_425_out_0.bin 0x3434EC60 0x3434ECB0
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_127 ----
break LL_ATON_End_EpochBlock_127
commands
  silent
  printf "BV|start|127\n"
  printf "BV|dump|127|Transpose_415_out_0|0x3434E000|1620\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch127_Transpose_415_out_0.bin 0x3434E000 0x3434E654
  printf "BV|dump|127|Conv2D_412_out_0|0x3434EAA0|120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch127_Conv2D_412_out_0.bin 0x3434EAA0 0x3434EB18
  printf "BV|dump|127|Transpose_427_out_0|0x3434E660|80\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch127_Transpose_427_out_0.bin 0x3434E660 0x3434E6B0
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_128 ----
break LL_ATON_End_EpochBlock_128
commands
  silent
  printf "BV|start|128\n"
  printf "BV|dump|128|Concat_561_out_0|0x342FAA40|27280\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch128_Concat_561_out_0.bin 0x342FAA40 0x343014D0
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_130 ----
break LL_ATON_End_EpochBlock_130
commands
  silent
  printf "BV|start|130\n"
  printf "BV|dump|130|Transpose_417_out_0|0x3434E660|1620\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch130_Transpose_417_out_0.bin 0x3434E660 0x3434ECB4
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_131 ----
break LL_ATON_End_EpochBlock_131
commands
  silent
  printf "BV|start|131\n"
  printf "BV|dump|131|Concat_546_out_0|0x34100000|552420\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch131_Concat_546_out_0.bin 0x34100000 0x34186DE4
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_133 ----
break LL_ATON_End_EpochBlock_133
commands
  silent
  printf "BV|start|132|deferred@LL_ATON_End_EpochBlock_133\n"
  printf "BV|dump|132|Softmax_547_out_0|0x3421AA40|552420\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch132_Softmax_547_out_0.bin 0x3421AA40 0x342A1824
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_134 ----
break LL_ATON_End_EpochBlock_134
commands
  silent
  printf "BV|start|134\n"
  printf "BV|dump|134|Transpose_564_out_0|0x342FAA40|109120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch134_Transpose_564_out_0.bin 0x342FAA40 0x34315480
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_135 ----
break LL_ATON_End_EpochBlock_135
commands
  silent
  printf "BV|start|135\n"
  printf "BV|dump|135|Transpose_550_out_0|0x9021B790|2209680\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch135_Transpose_550_out_0.bin 0x9021B790 0x90436F20
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/core_epoch135_sram.bin 0x34100000 0x34350000
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/core_epoch135_hyperram.bin 0x90000000 0x90437000
  printf "BV|core|135\n"
  delete breakpoints
  printf "BV|finished|135|dumps=%d|breakpoints cleared, CPU left halted at this breakpoint\n", $bv_dumps
end

# ---- breakpoint LL_ATON_End_EpochBlock_17 ----
break LL_ATON_End_EpochBlock_17
commands
  silent
  printf "BV|start|17\n"
  printf "BV|dump|17|Add_72_out_0|0x34270000|32768\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch017_Add_72_out_0.bin 0x34270000 0x34278000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_2 ----
break LL_ATON_End_EpochBlock_2
commands
  silent
  printf "BV|start|2\n"
  printf "BV|dump|2|Quantize_7_out_0|0x34310000|196608\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch002_Quantize_7_out_0.bin 0x34310000 0x34340000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_20 ----
break LL_ATON_End_EpochBlock_20
commands
  silent
  printf "BV|start|20\n"
  printf "BV|dump|20|Add_87_out_0|0x34340000|32768\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch020_Add_87_out_0.bin 0x34340000 0x34348000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_27 ----
break LL_ATON_End_EpochBlock_27
commands
  silent
  printf "BV|start|27\n"
  printf "BV|dump|27|Add_117_out_0|0x34314000|16384\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch027_Add_117_out_0.bin 0x34314000 0x34318000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_30 ----
break LL_ATON_End_EpochBlock_30
commands
  silent
  printf "BV|start|30\n"
  printf "BV|dump|30|Add_132_out_0|0x34310000|16384\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch030_Add_132_out_0.bin 0x34310000 0x34314000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_33 ----
break LL_ATON_End_EpochBlock_33
commands
  silent
  printf "BV|start|33\n"
  printf "BV|dump|33|Add_147_out_0|0x34314000|16384\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch033_Add_147_out_0.bin 0x34314000 0x34318000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_39 ----
break LL_ATON_End_EpochBlock_39
commands
  silent
  printf "BV|start|39\n"
  printf "BV|dump|39|Add_174_out_0|0x3432E000|24576\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch039_Add_174_out_0.bin 0x3432E000 0x34334000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_4 ----
break LL_ATON_End_EpochBlock_4
commands
  silent
  printf "BV|start|4\n"
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_42 ----
break LL_ATON_End_EpochBlock_42
commands
  silent
  printf "BV|start|42\n"
  printf "BV|dump|42|Add_189_out_0|0x34298000|24576\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch042_Add_189_out_0.bin 0x34298000 0x3429E000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_5 ----
break LL_ATON_End_EpochBlock_5
commands
  silent
  printf "BV|start|5\n"
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_50 ----
break LL_ATON_End_EpochBlock_50
commands
  silent
  printf "BV|start|50\n"
  printf "BV|dump|50|Add_219_out_0|0x34300800|10240\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch050_Add_219_out_0.bin 0x34300800 0x34303000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_53 ----
break LL_ATON_End_EpochBlock_53
commands
  silent
  printf "BV|start|53\n"
  printf "BV|dump|53|Add_234_out_0|0x342FE000|10240\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch053_Add_234_out_0.bin 0x342FE000 0x34300800
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_6 ----
break LL_ATON_End_EpochBlock_6
commands
  silent
  printf "BV|start|6\n"
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_60 ----
break LL_ATON_End_EpochBlock_60
commands
  silent
  printf "BV|start|60\n"
  printf "BV|dump|60|Add_429_out_0|0x342E8000|32768\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch060_Add_429_out_0.bin 0x342E8000 0x342F0000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_66 ----
break LL_ATON_End_EpochBlock_66
commands
  silent
  printf "BV|start|66\n"
  printf "BV|dump|66|Conv2D_312_out_0|0x3434F540|512\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch066_Conv2D_312_out_0.bin 0x3434F540 0x3434F740
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_69 ----
break LL_ATON_End_EpochBlock_69
commands
  silent
  printf "BV|start|69\n"
  printf "BV|dump|69|Add_493_out_0|0x34300000|131072\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch069_Add_493_out_0.bin 0x34300000 0x34320000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_7 ----
break LL_ATON_End_EpochBlock_7
commands
  silent
  printf "BV|start|7\n"
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_74 ----
break LL_ATON_End_EpochBlock_74
commands
  silent
  printf "BV|start|74\n"
  printf "BV|dump|74|Transpose_305_out_0|0x3434F540|1280\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch074_Transpose_305_out_0.bin 0x3434F540 0x3434FA40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_75 ----
break LL_ATON_End_EpochBlock_75
commands
  silent
  printf "BV|start|75\n"
  printf "BV|dump|75|Transpose_295_out_0|0x34348000|25920\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch075_Transpose_295_out_0.bin 0x34348000 0x3434E540
  printf "BV|dump|75|Transpose_307_out_0|0x342DB940|1280\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch075_Transpose_307_out_0.bin 0x342DB940 0x342DBE40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_76 ----
break LL_ATON_End_EpochBlock_76
commands
  silent
  printf "BV|start|76\n"
  printf "BV|dump|76|Conv2D_497_out_0|0x342E0000|262144\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch076_Conv2D_497_out_0.bin 0x342E0000 0x34320000
  printf "BV|dump|76|Transpose_297_out_0|0x342D5400|25920\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch076_Transpose_297_out_0.bin 0x342D5400 0x342DB940
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_77 ----
break LL_ATON_End_EpochBlock_77
commands
  silent
  printf "BV|start|77\n"
  printf "BV|dump|77|Conv2D_317_out_0|0x3434A000|4096\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch077_Conv2D_317_out_0.bin 0x3434A000 0x3434B000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_8 ----
break LL_ATON_End_EpochBlock_8
commands
  silent
  printf "BV|start|8\n"
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_82 ----
break LL_ATON_End_EpochBlock_82
commands
  silent
  printf "BV|start|82\n"
  printf "BV|dump|82|Conv2D_320_out_0|0x3434B800|512\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch082_Conv2D_320_out_0.bin 0x3434B800 0x3434BA00
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_84 ----
break LL_ATON_End_EpochBlock_84
commands
  silent
  printf "BV|start|84\n"
  printf "BV|dump|84|Conv2D_505_out_0|0x342E0000|262144\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch084_Conv2D_505_out_0.bin 0x342E0000 0x34320000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_85 ----
break LL_ATON_End_EpochBlock_85
commands
  silent
  printf "BV|start|85\n"
  printf "BV|dump|85|Conv2D_483_out_0|0x34320000|65536\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch085_Conv2D_483_out_0.bin 0x34320000 0x34330000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_86 ----
break LL_ATON_End_EpochBlock_86
commands
  silent
  printf "BV|start|86\n"
  printf "BV|dump|86|Transpose_479_out_0|0x342E0000|103680\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch086_Transpose_479_out_0.bin 0x342E0000 0x342F9500
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_87 ----
break LL_ATON_End_EpochBlock_87
commands
  silent
  printf "BV|start|87\n"
  printf "BV|dump|87|Transpose_481_out_0|0x3421AA40|103680\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch087_Transpose_481_out_0.bin 0x3421AA40 0x34233F40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_88 ----
break LL_ATON_End_EpochBlock_88
commands
  silent
  printf "BV|start|88\n"
  printf "BV|dump|88|Transpose_489_out_0|0x34345000|5120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch088_Transpose_489_out_0.bin 0x34345000 0x34346400
  printf "BV|dump|88|Conv2D_369_out_0|0x3434E800|1024\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch088_Conv2D_369_out_0.bin 0x3434E800 0x3434EC00
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_89 ----
break LL_ATON_End_EpochBlock_89
commands
  silent
  printf "BV|start|89\n"
  printf "BV|dump|89|Transpose_491_out_0|0x3434CC00|5120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch089_Transpose_491_out_0.bin 0x3434CC00 0x3434E000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_91 ----
break LL_ATON_End_EpochBlock_91
commands
  silent
  printf "BV|start|91\n"
  printf "BV|dump|91|Conv2D_328_out_0|0x3434E800|512\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch091_Conv2D_328_out_0.bin 0x3434E800 0x3434EA00
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_95 ----
break LL_ATON_End_EpochBlock_95
commands
  silent
  printf "BV|start|95\n"
  printf "BV|dump|95|Conv2D_333_out_0|0x34348000|4096\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch095_Conv2D_333_out_0.bin 0x34348000 0x34349000
  printf "BV|dump|95|Conv2D_372_out_0|0x3434F000|1024\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch095_Conv2D_372_out_0.bin 0x3434F000 0x3434F400
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_98 ----
break LL_ATON_End_EpochBlock_98
commands
  silent
  printf "BV|start|98\n"
  printf "BV|dump|98|Transpose_558_out_0|0x3430A000|20480\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch098_Transpose_558_out_0.bin 0x3430A000 0x3430F000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_End_EpochBlock_99 ----
break LL_ATON_End_EpochBlock_99
commands
  silent
  printf "BV|start|99\n"
  printf "BV|dump|99|Transpose_560_out_0|0x34233F40|20480\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch099_Transpose_560_out_0.bin 0x34233F40 0x34238F40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_1 ----
break LL_ATON_Start_EpochBlock_1
commands
  silent
  printf "BV|start|0\n"
  printf "BV|dump|0|Input_2_out_0|0x342E0000|196608\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch000_Input_2_out_0.bin 0x342E0000 0x34310000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_11 ----
break LL_ATON_Start_EpochBlock_11
commands
  silent
  printf "BV|probe_start|11|Add_45_out_0|0x342E0000|98304\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/probe_e011_Add_45_out_0_start.bin 0x342E0000 0x342F8000
  printf "BV|input|11|Conv2D_30_off_bias_out_52|0x34270000|98304\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch011_in_Conv2D_30_off_bias_out_52.bin 0x34270000 0x34288000
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_130 ----
break LL_ATON_Start_EpochBlock_130
commands
  silent
  printf "BV|start|129|deferred@LL_ATON_Start_EpochBlock_130\n"
  printf "BV|dump|129|Dequantize_563_out_0|0x342E0000|109120\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch129_Dequantize_563_out_0.bin 0x342E0000 0x342FAA40
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_134 ----
break LL_ATON_Start_EpochBlock_134
commands
  silent
  printf "BV|start|133|deferred@LL_ATON_Start_EpochBlock_134\n"
  printf "BV|dump|133|Dequantize_549_out_0|0x90000000|2209680\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch133_Dequantize_549_out_0.bin 0x90000000 0x9021B790
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_17 ----
break LL_ATON_Start_EpochBlock_17
commands
  silent
  printf "BV|input|17|Conv2D_57_off_bias_out_106|0x34340000|32768\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch017_in_Conv2D_57_off_bias_out_106.bin 0x34340000 0x34348000
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_4 ----
break LL_ATON_Start_EpochBlock_4
commands
  silent
  printf "BV|input|4|Conv2D_14_zero_off_out_10|0x3421AA40|524288\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch004_in_Conv2D_14_zero_off_out_10.bin 0x3421AA40 0x3429AA40
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_5 ----
break LL_ATON_Start_EpochBlock_5
commands
  silent
  printf "BV|input|5|Conv2D_18_zero_off_out_19|0x34100000|524288\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch005_in_Conv2D_18_zero_off_out_19.bin 0x34100000 0x34180000
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_6 ----
break LL_ATON_Start_EpochBlock_6
commands
  silent
  printf "BV|input|6|Conv2D_18_off_bias_out_25|0x342E0000|262144\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch006_in_Conv2D_18_off_bias_out_25.bin 0x342E0000 0x34320000
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_60 ----
break LL_ATON_Start_EpochBlock_60
commands
  silent
  printf "BV|start|59|deferred@LL_ATON_Start_EpochBlock_60\n"
  printf "BV|dump|59|Resize_428_out_0|0x342E0000|32768\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch059_Resize_428_out_0.bin 0x342E0000 0x342E8000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_69 ----
break LL_ATON_Start_EpochBlock_69
commands
  silent
  printf "BV|start|68|deferred@LL_ATON_Start_EpochBlock_69\n"
  printf "BV|dump|68|Resize_492_out_0|0x342E0000|131072\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch068_Resize_492_out_0.bin 0x342E0000 0x34300000
  set $bv_dumps = $bv_dumps + 1
  printf "BV|done|%d\n", $bv_dumps
  set $bv_blocks = $bv_blocks + 1
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_7 ----
break LL_ATON_Start_EpochBlock_7
commands
  silent
  printf "BV|input|7|Conv2D_26_zero_off_out_37|0x90000000|1572864\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch007_in_Conv2D_26_zero_off_out_37.bin 0x90000000 0x90180000
  continue
end

# ---- breakpoint LL_ATON_Start_EpochBlock_8 ----
break LL_ATON_Start_EpochBlock_8
commands
  silent
  printf "BV|input|8|Conv2D_30_zero_off_out_46|0x342E0000|393216\n"
  dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/epoch008_in_Conv2D_30_zero_off_out_46.bin 0x342E0000 0x34340000
  continue
end

printf "BV|ready|blocks=%d|meta=D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/blocks_manifest.json\n", $bv_blocks

# 提示：脚本只装断点，不自动运行；请手动 continue，或使用 -ex continue 批处理。
