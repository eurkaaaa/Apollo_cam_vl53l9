/**
  ******************************************************************************
  * @file    network.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2026-12-08T18:32:20+0800
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */


#include "network.h"
#include "network_data.h"

#include "ai_platform.h"
#include "ai_platform_interface.h"
#include "ai_math_helpers.h"

#include "core_common.h"
#include "core_convert.h"

#include "layers.h"



#undef AI_NET_OBJ_INSTANCE
#define AI_NET_OBJ_INSTANCE g_network
 
#undef AI_NETWORK_MODEL_SIGNATURE
#define AI_NETWORK_MODEL_SIGNATURE     "0x3acf5a6926b9e4b5c842441d8ec9abc1"

#ifndef AI_TOOLS_REVISION_ID
#define AI_TOOLS_REVISION_ID     ""
#endif

#undef AI_TOOLS_DATE_TIME
#define AI_TOOLS_DATE_TIME   "2026-12-08T18:32:20+0800"

#undef AI_TOOLS_COMPILE_TIME
#define AI_TOOLS_COMPILE_TIME    __DATE__ " " __TIME__

#undef AI_NETWORK_N_BATCHES
#define AI_NETWORK_N_BATCHES         (1)

static ai_ptr g_network_activations_map[1] = AI_C_ARRAY_INIT;
static ai_ptr g_network_weights_map[1] = AI_C_ARRAY_INIT;



/**  Array declarations section  **********************************************/
/* Array#0 */
AI_ARRAY_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1, AI_STATIC)

/* Array#1 */
AI_ARRAY_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1, AI_STATIC)

/* Array#2 */
AI_ARRAY_OBJ_DECLARE(
  Identity_1_out_0_const_to_output_copy_output_array, AI_ARRAY_FORMAT_FLOAT|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 27280, AI_STATIC)

/* Array#3 */
AI_ARRAY_OBJ_DECLARE(
  Input_2_out_0_output_array, AI_ARRAY_FORMAT_S16|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 196608, AI_STATIC)

/* Array#4 */
AI_ARRAY_OBJ_DECLARE(
  Input_2_out_0_Transpose_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 196608, AI_STATIC)

/* Array#5 */
AI_ARRAY_OBJ_DECLARE(
  Input_2_out_0_Transpose_0_0_input_mul_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#6 */
AI_ARRAY_OBJ_DECLARE(
  input_mul_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#7 */
AI_ARRAY_OBJ_DECLARE(
  input_sub_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#8 */
AI_ARRAY_OBJ_DECLARE(
  input_sub_0_0_Transpose_3_out_0_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 196608, AI_STATIC)

/* Array#9 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_3_out_0_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 196608, AI_STATIC)

/* Array#10 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#11 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_9_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 524288, AI_STATIC)

/* Array#12 */
AI_ARRAY_OBJ_DECLARE(
  Clip_12_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 524288, AI_STATIC)

/* Array#13 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_14_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 524288, AI_STATIC)

/* Array#14 */
AI_ARRAY_OBJ_DECLARE(
  Clip_17_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 524288, AI_STATIC)

/* Array#15 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_18_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 262144, AI_STATIC)

/* Array#16 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_21_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1572864, AI_STATIC)

/* Array#17 */
AI_ARRAY_OBJ_DECLARE(
  Clip_24_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1572864, AI_STATIC)

/* Array#18 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_26_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 393216, AI_STATIC)

/* Array#19 */
AI_ARRAY_OBJ_DECLARE(
  Clip_29_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 393216, AI_STATIC)

/* Array#20 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_30_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#21 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_33_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#22 */
AI_ARRAY_OBJ_DECLARE(
  Clip_36_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#23 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_38_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#24 */
AI_ARRAY_OBJ_DECLARE(
  Clip_41_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#25 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_42_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#26 */
AI_ARRAY_OBJ_DECLARE(
  Add_45_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#27 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_48_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#28 */
AI_ARRAY_OBJ_DECLARE(
  Clip_51_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 589824, AI_STATIC)

/* Array#29 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_53_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#30 */
AI_ARRAY_OBJ_DECLARE(
  Clip_56_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#31 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_57_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#32 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_60_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#33 */
AI_ARRAY_OBJ_DECLARE(
  Clip_63_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#34 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_65_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#35 */
AI_ARRAY_OBJ_DECLARE(
  Clip_68_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#36 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_69_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#37 */
AI_ARRAY_OBJ_DECLARE(
  Add_72_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#38 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_75_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#39 */
AI_ARRAY_OBJ_DECLARE(
  Clip_78_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#40 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_80_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#41 */
AI_ARRAY_OBJ_DECLARE(
  Clip_83_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#42 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_84_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#43 */
AI_ARRAY_OBJ_DECLARE(
  Add_87_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#44 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_90_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#45 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_93_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#46 */
AI_ARRAY_OBJ_DECLARE(
  Clip_96_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 196608, AI_STATIC)

/* Array#47 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_98_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 49152, AI_STATIC)

/* Array#48 */
AI_ARRAY_OBJ_DECLARE(
  Clip_101_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 49152, AI_STATIC)

/* Array#49 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_102_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#50 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_105_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#51 */
AI_ARRAY_OBJ_DECLARE(
  Clip_108_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#52 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_110_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#53 */
AI_ARRAY_OBJ_DECLARE(
  Clip_113_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#54 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_114_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#55 */
AI_ARRAY_OBJ_DECLARE(
  Add_117_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#56 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_120_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#57 */
AI_ARRAY_OBJ_DECLARE(
  Clip_123_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#58 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_125_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#59 */
AI_ARRAY_OBJ_DECLARE(
  Clip_128_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#60 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_129_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#61 */
AI_ARRAY_OBJ_DECLARE(
  Add_132_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#62 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_135_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#63 */
AI_ARRAY_OBJ_DECLARE(
  Clip_138_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#64 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_140_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#65 */
AI_ARRAY_OBJ_DECLARE(
  Clip_143_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#66 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_144_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#67 */
AI_ARRAY_OBJ_DECLARE(
  Add_147_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#68 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_150_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#69 */
AI_ARRAY_OBJ_DECLARE(
  Clip_153_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#70 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_155_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#71 */
AI_ARRAY_OBJ_DECLARE(
  Clip_158_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 98304, AI_STATIC)

/* Array#72 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_159_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#73 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_162_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#74 */
AI_ARRAY_OBJ_DECLARE(
  Clip_165_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#75 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_167_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#76 */
AI_ARRAY_OBJ_DECLARE(
  Clip_170_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#77 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_171_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#78 */
AI_ARRAY_OBJ_DECLARE(
  Add_174_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#79 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_177_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#80 */
AI_ARRAY_OBJ_DECLARE(
  Clip_180_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#81 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_182_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#82 */
AI_ARRAY_OBJ_DECLARE(
  Clip_185_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#83 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_186_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#84 */
AI_ARRAY_OBJ_DECLARE(
  Add_189_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#85 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_192_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#86 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_195_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#87 */
AI_ARRAY_OBJ_DECLARE(
  Clip_198_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 147456, AI_STATIC)

/* Array#88 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_200_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 36864, AI_STATIC)

/* Array#89 */
AI_ARRAY_OBJ_DECLARE(
  Clip_203_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 36864, AI_STATIC)

/* Array#90 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_204_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10240, AI_STATIC)

/* Array#91 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_207_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#92 */
AI_ARRAY_OBJ_DECLARE(
  Clip_210_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#93 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_212_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#94 */
AI_ARRAY_OBJ_DECLARE(
  Clip_215_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#95 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_216_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10240, AI_STATIC)

/* Array#96 */
AI_ARRAY_OBJ_DECLARE(
  Add_219_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10240, AI_STATIC)

/* Array#97 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_222_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#98 */
AI_ARRAY_OBJ_DECLARE(
  Clip_225_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#99 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_227_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#100 */
AI_ARRAY_OBJ_DECLARE(
  Clip_230_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#101 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_231_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10240, AI_STATIC)

/* Array#102 */
AI_ARRAY_OBJ_DECLARE(
  Add_234_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10240, AI_STATIC)

/* Array#103 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_237_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#104 */
AI_ARRAY_OBJ_DECLARE(
  Clip_240_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#105 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_242_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#106 */
AI_ARRAY_OBJ_DECLARE(
  Clip_245_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 61440, AI_STATIC)

/* Array#107 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_246_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20480, AI_STATIC)

/* Array#108 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_249_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 81920, AI_STATIC)

/* Array#109 */
AI_ARRAY_OBJ_DECLARE(
  Clip_252_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 81920, AI_STATIC)

/* Array#110 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_253_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#111 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 8192, AI_STATIC)

/* Array#112 */
AI_ARRAY_OBJ_DECLARE(
  Resize_428_out_0_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 32768, AI_STATIC)

/* Array#113 */
AI_ARRAY_OBJ_DECLARE(
  Resize_428_out_0_0_1_Add_429_out_0_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#114 */
AI_ARRAY_OBJ_DECLARE(
  Add_429_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#115 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_433_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#116 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_436_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#117 */
AI_ARRAY_OBJ_DECLARE(
  Clip_439_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#118 */
AI_ARRAY_OBJ_DECLARE(
  Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 32768, AI_STATIC)

/* Array#119 */
AI_ARRAY_OBJ_DECLARE(
  Resize_492_out_0_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 131072, AI_STATIC)

/* Array#120 */
AI_ARRAY_OBJ_DECLARE(
  Resize_492_out_0_0_1_Add_493_out_0_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#121 */
AI_ARRAY_OBJ_DECLARE(
  Add_493_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#122 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_497_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#123 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_500_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#124 */
AI_ARRAY_OBJ_DECLARE(
  Clip_503_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#125 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_505_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#126 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_508_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#127 */
AI_ARRAY_OBJ_DECLARE(
  Clip_511_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#128 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_513_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#129 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_516_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#130 */
AI_ARRAY_OBJ_DECLARE(
  Clip_519_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#131 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_521_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#132 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_524_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#133 */
AI_ARRAY_OBJ_DECLARE(
  Clip_527_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#134 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_529_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#135 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_532_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#136 */
AI_ARRAY_OBJ_DECLARE(
  Clip_535_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#137 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_537_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#138 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_540_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 414720, AI_STATIC)

/* Array#139 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 414720, AI_STATIC)

/* Array#140 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_544_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 414720, AI_STATIC)

/* Array#141 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_552_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 131072, AI_STATIC)

/* Array#142 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_555_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20480, AI_STATIC)

/* Array#143 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 20480, AI_STATIC)

/* Array#144 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_559_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 20480, AI_STATIC)

/* Array#145 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_441_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#146 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_444_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#147 */
AI_ARRAY_OBJ_DECLARE(
  Clip_447_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#148 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_449_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#149 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_452_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#150 */
AI_ARRAY_OBJ_DECLARE(
  Clip_455_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#151 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_457_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#152 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_460_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#153 */
AI_ARRAY_OBJ_DECLARE(
  Clip_463_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#154 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_465_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#155 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_468_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#156 */
AI_ARRAY_OBJ_DECLARE(
  Clip_471_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#157 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_473_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#158 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_476_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 103680, AI_STATIC)

/* Array#159 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 103680, AI_STATIC)

/* Array#160 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_480_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 103680, AI_STATIC)

/* Array#161 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_483_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32768, AI_STATIC)

/* Array#162 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_486_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 5120, AI_STATIC)

/* Array#163 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 5120, AI_STATIC)

/* Array#164 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_490_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 5120, AI_STATIC)

/* Array#165 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_257_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#166 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_260_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#167 */
AI_ARRAY_OBJ_DECLARE(
  Clip_263_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#168 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_265_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#169 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_268_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#170 */
AI_ARRAY_OBJ_DECLARE(
  Clip_271_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#171 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_273_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#172 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_276_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#173 */
AI_ARRAY_OBJ_DECLARE(
  Clip_279_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#174 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_281_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#175 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_284_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#176 */
AI_ARRAY_OBJ_DECLARE(
  Clip_287_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#177 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_289_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#178 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_292_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 25920, AI_STATIC)

/* Array#179 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 25920, AI_STATIC)

/* Array#180 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_296_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 25920, AI_STATIC)

/* Array#181 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_299_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8192, AI_STATIC)

/* Array#182 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_302_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1280, AI_STATIC)

/* Array#183 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 1280, AI_STATIC)

/* Array#184 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_306_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 1280, AI_STATIC)

/* Array#185 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_309_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#186 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_312_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#187 */
AI_ARRAY_OBJ_DECLARE(
  Clip_315_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#188 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_317_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#189 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_320_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#190 */
AI_ARRAY_OBJ_DECLARE(
  Clip_323_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#191 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_325_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#192 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_328_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#193 */
AI_ARRAY_OBJ_DECLARE(
  Clip_331_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#194 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_333_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#195 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_336_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#196 */
AI_ARRAY_OBJ_DECLARE(
  Clip_339_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#197 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_341_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#198 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_344_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#199 */
AI_ARRAY_OBJ_DECLARE(
  Clip_347_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#200 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_349_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#201 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_352_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6480, AI_STATIC)

/* Array#202 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 6480, AI_STATIC)

/* Array#203 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_356_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 6480, AI_STATIC)

/* Array#204 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_359_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2048, AI_STATIC)

/* Array#205 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_362_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 320, AI_STATIC)

/* Array#206 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 320, AI_STATIC)

/* Array#207 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_366_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 320, AI_STATIC)

/* Array#208 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_369_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#209 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_372_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#210 */
AI_ARRAY_OBJ_DECLARE(
  Clip_375_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#211 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_377_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#212 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_380_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#213 */
AI_ARRAY_OBJ_DECLARE(
  Clip_383_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#214 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_385_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#215 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_388_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#216 */
AI_ARRAY_OBJ_DECLARE(
  Clip_391_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#217 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_393_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#218 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_396_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#219 */
AI_ARRAY_OBJ_DECLARE(
  Clip_399_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#220 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_401_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#221 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_404_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#222 */
AI_ARRAY_OBJ_DECLARE(
  Clip_407_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#223 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_409_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#224 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_412_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1620, AI_STATIC)

/* Array#225 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 1620, AI_STATIC)

/* Array#226 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_416_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 1620, AI_STATIC)

/* Array#227 */
AI_ARRAY_OBJ_DECLARE(
  Concat_546_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 552420, AI_STATIC)

/* Array#228 */
AI_ARRAY_OBJ_DECLARE(
  Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 552420, AI_STATIC)

/* Array#229 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 552420, AI_STATIC)

/* Array#230 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 552420, AI_STATIC)

/* Array#231 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array, AI_ARRAY_FORMAT_S16|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 552420, AI_STATIC)

/* Array#232 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_419_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#233 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_422_out_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 80, AI_STATIC)

/* Array#234 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 80, AI_STATIC)

/* Array#235 */
AI_ARRAY_OBJ_DECLARE(
  Reshape_426_out_0_to_chfirst_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 80, AI_STATIC)

/* Array#236 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_output_array, AI_ARRAY_FORMAT_S16,
  NULL, NULL, 27280, AI_STATIC)

/* Array#237 */
AI_ARRAY_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array, AI_ARRAY_FORMAT_S16|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 27280, AI_STATIC)

/* Array#238 */
AI_ARRAY_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D_array, AI_ARRAY_FORMAT_S8,
  NULL, NULL, 1, AI_STATIC)

/* Array#239 */
AI_ARRAY_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D_array, AI_ARRAY_FORMAT_S8,
  NULL, NULL, 1, AI_STATIC)

/* Array#240 */
AI_ARRAY_OBJ_DECLARE(
  Identity_1_out_0_const_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 27280, AI_STATIC)

/* Array#241 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_9_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 864, AI_STATIC)

/* Array#242 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_9_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#243 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_14_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 288, AI_STATIC)

/* Array#244 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_14_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#245 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_18_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#246 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_18_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#247 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_21_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1536, AI_STATIC)

/* Array#248 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_21_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#249 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_26_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 864, AI_STATIC)

/* Array#250 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_26_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#251 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_30_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2304, AI_STATIC)

/* Array#252 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_30_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#253 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_33_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#254 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_33_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#255 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_38_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1296, AI_STATIC)

/* Array#256 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_38_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#257 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_42_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#258 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_42_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#259 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_48_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#260 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_48_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#261 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_53_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1296, AI_STATIC)

/* Array#262 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_53_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#263 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_57_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4608, AI_STATIC)

/* Array#264 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_57_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#265 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_60_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6144, AI_STATIC)

/* Array#266 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_60_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#267 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_65_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1728, AI_STATIC)

/* Array#268 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_65_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#269 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_69_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6144, AI_STATIC)

/* Array#270 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_69_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#271 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_75_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6144, AI_STATIC)

/* Array#272 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_75_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#273 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_80_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1728, AI_STATIC)

/* Array#274 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_80_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#275 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_84_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6144, AI_STATIC)

/* Array#276 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_84_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#277 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_90_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4096, AI_STATIC)

/* Array#278 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_90_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#279 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_93_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6144, AI_STATIC)

/* Array#280 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_93_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#281 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_98_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1728, AI_STATIC)

/* Array#282 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_98_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#283 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_102_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12288, AI_STATIC)

/* Array#284 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_102_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#285 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_105_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#286 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_105_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#287 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_110_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#288 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_110_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#289 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_114_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#290 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_114_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#291 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_120_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#292 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_120_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#293 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_125_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#294 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_125_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#295 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_129_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#296 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_129_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#297 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_135_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#298 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_135_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#299 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_140_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#300 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_140_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#301 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_144_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#302 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_144_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#303 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_150_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24576, AI_STATIC)

/* Array#304 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_150_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#305 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_155_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3456, AI_STATIC)

/* Array#306 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_155_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#307 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_159_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 36864, AI_STATIC)

/* Array#308 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_159_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#309 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_162_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 55296, AI_STATIC)

/* Array#310 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_162_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#311 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_167_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 5184, AI_STATIC)

/* Array#312 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_167_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#313 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_171_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 55296, AI_STATIC)

/* Array#314 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_171_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#315 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_177_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 55296, AI_STATIC)

/* Array#316 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_177_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#317 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_182_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 5184, AI_STATIC)

/* Array#318 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_182_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#319 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_186_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 55296, AI_STATIC)

/* Array#320 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_186_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#321 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_192_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12288, AI_STATIC)

/* Array#322 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_192_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#323 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_195_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 55296, AI_STATIC)

/* Array#324 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_195_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#325 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_200_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 5184, AI_STATIC)

/* Array#326 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_200_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#327 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_204_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 92160, AI_STATIC)

/* Array#328 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_204_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#329 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_207_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 153600, AI_STATIC)

/* Array#330 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_207_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#331 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_212_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8640, AI_STATIC)

/* Array#332 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_212_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#333 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_216_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 153600, AI_STATIC)

/* Array#334 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_216_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#335 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_222_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 153600, AI_STATIC)

/* Array#336 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_222_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#337 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_227_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8640, AI_STATIC)

/* Array#338 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_227_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#339 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_231_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 153600, AI_STATIC)

/* Array#340 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_231_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#341 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_237_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 153600, AI_STATIC)

/* Array#342 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_237_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#343 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_242_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8640, AI_STATIC)

/* Array#344 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_242_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#345 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_246_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 307200, AI_STATIC)

/* Array#346 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_246_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 320, AI_STATIC)

/* Array#347 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_249_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 409600, AI_STATIC)

/* Array#348 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_249_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1280, AI_STATIC)

/* Array#349 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_253_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 163840, AI_STATIC)

/* Array#350 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_253_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#351 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_433_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#352 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_433_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#353 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_436_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#354 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_436_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#355 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_497_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#356 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_497_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#357 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_500_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#358 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_500_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#359 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_505_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#360 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_505_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#361 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_508_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#362 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_508_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#363 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_513_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#364 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_513_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#365 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_516_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#366 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_516_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#367 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_521_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#368 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_521_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#369 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_524_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#370 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_524_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#371 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_529_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#372 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_529_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#373 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_532_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#374 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_532_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#375 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_537_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#376 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_537_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#377 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_540_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 51840, AI_STATIC)

/* Array#378 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_540_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 405, AI_STATIC)

/* Array#379 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_552_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#380 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_552_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#381 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_555_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2560, AI_STATIC)

/* Array#382 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_555_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20, AI_STATIC)

/* Array#383 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_441_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#384 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_441_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#385 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_444_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#386 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_444_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#387 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_449_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#388 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_449_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#389 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_452_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#390 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_452_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#391 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_457_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#392 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_457_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#393 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_460_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#394 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_460_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#395 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_465_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#396 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_465_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#397 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_468_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#398 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_468_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#399 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_473_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#400 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_473_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#401 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_476_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 51840, AI_STATIC)

/* Array#402 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_476_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 405, AI_STATIC)

/* Array#403 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_483_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#404 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_483_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#405 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_486_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2560, AI_STATIC)

/* Array#406 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_486_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20, AI_STATIC)

/* Array#407 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_257_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#408 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_257_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#409 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_260_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#410 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_260_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#411 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_265_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#412 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_265_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#413 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_268_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#414 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_268_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#415 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_273_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#416 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_273_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#417 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_276_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#418 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_276_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#419 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_281_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#420 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_281_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#421 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_284_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#422 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_284_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#423 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_289_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#424 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_289_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#425 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_292_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 51840, AI_STATIC)

/* Array#426 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_292_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 405, AI_STATIC)

/* Array#427 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_299_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#428 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_299_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#429 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_302_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2560, AI_STATIC)

/* Array#430 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_302_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20, AI_STATIC)

/* Array#431 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_309_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#432 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_309_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#433 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_312_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#434 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_312_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#435 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_317_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#436 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_317_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#437 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_320_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#438 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_320_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#439 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_325_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#440 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_325_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#441 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_328_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#442 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_328_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#443 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_333_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#444 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_333_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#445 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_336_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#446 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_336_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#447 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_341_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#448 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_341_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#449 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_344_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#450 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_344_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#451 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_349_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#452 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_349_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#453 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_352_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 51840, AI_STATIC)

/* Array#454 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_352_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 405, AI_STATIC)

/* Array#455 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_359_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#456 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_359_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#457 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_362_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2560, AI_STATIC)

/* Array#458 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_362_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20, AI_STATIC)

/* Array#459 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_369_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#460 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_369_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#461 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_372_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#462 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_372_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#463 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_377_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#464 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_377_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#465 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_380_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#466 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_380_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#467 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_385_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#468 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_385_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#469 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_388_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#470 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_388_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#471 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_393_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#472 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_393_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#473 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_396_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#474 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_396_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#475 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_401_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#476 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_401_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#477 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_404_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16384, AI_STATIC)

/* Array#478 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_404_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#479 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_409_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#480 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_409_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#481 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_412_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 51840, AI_STATIC)

/* Array#482 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_412_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 405, AI_STATIC)

/* Array#483 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_419_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1152, AI_STATIC)

/* Array#484 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_419_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#485 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_422_out_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2560, AI_STATIC)

/* Array#486 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_422_out_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 20, AI_STATIC)

/* Array#487 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_9_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 27, AI_STATIC)

/* Array#488 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_18_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#489 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_21_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#490 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_30_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#491 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_33_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#492 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_42_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#493 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_48_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#494 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_57_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#495 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_60_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#496 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_69_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#497 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_75_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#498 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_84_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#499 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_90_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#500 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_93_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#501 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_102_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#502 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_105_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#503 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_114_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#504 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_120_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#505 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_129_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#506 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_135_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#507 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_144_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#508 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_150_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#509 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_159_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 384, AI_STATIC)

/* Array#510 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_162_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#511 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_171_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#512 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_177_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#513 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_186_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#514 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_192_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#515 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_195_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 96, AI_STATIC)

/* Array#516 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_204_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#517 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_207_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#518 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_216_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#519 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_222_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#520 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_231_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#521 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_237_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 160, AI_STATIC)

/* Array#522 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_246_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 960, AI_STATIC)

/* Array#523 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_249_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 320, AI_STATIC)

/* Array#524 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_253_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1280, AI_STATIC)

/* Array#525 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_436_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#526 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_500_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#527 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_508_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#528 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_516_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#529 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_524_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#530 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_532_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#531 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_540_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#532 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_555_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#533 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_444_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#534 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_452_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#535 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_460_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#536 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_468_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#537 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_476_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#538 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_486_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#539 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_260_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#540 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_268_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#541 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_276_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#542 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_284_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#543 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_292_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#544 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_302_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#545 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_312_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#546 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_320_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#547 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_328_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#548 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_336_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#549 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_344_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#550 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_352_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#551 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_362_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#552 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_372_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#553 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_380_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#554 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_388_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#555 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_396_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#556 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_404_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#557 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_412_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#558 */
AI_ARRAY_OBJ_DECLARE(
  Conv2D_422_out_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/**  Array metadata declarations section  *************************************/
/* Int quant #0 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.000244140625f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #1 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Concat_546_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #2 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #3 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #4 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #5 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #6 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #7 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #8 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #9 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #10 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #11 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #12 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #13 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Input_2_out_0_Transpose_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.0078125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #14 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Input_2_out_0_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.0078125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #15 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_296_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #16 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_306_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #17 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_356_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #18 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_366_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #19 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_416_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #20 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_426_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #21 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_480_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #22 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_490_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #23 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_544_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #24 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Reshape_559_out_0_to_chfirst_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #25 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Resize_428_out_0_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.00048828125f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #26 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Resize_492_out_0_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.000244140625f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #27 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Transpose_3_out_0_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #28 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #29 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #30 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(Transpose_564_out_0_QuantizeLinear_Input_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #31 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(input_sub_0_0_Transpose_3_out_0_conversion_output_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S16, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(3.0517578125e-05f),
    AI_PACK_INTQ_ZP16(0)))

/* Int quant #32 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(norm_scale_DequantizeLinear_Output_const_4D_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S8, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.0001220703125f),
    AI_PACK_INTQ_ZP(0)))

/* Int quant #33 */
AI_INTQ_INFO_LIST_OBJ_DECLARE(norm_shift_DequantizeLinear_Output_const_4D_array_intq, AI_STATIC_CONST,
  AI_BUFFER_META_FLAG_SCALE_FLOAT|AI_BUFFER_META_FLAG_ZEROPOINT_S8, 1,
  AI_PACK_INTQ_INFO(
    AI_PACK_INTQ_SCALE(0.015625f),
    AI_PACK_INTQ_ZP(0)))

/**  Tensor declarations section  *********************************************/
/* Tensor #0 */
AI_TENSOR_OBJ_DECLARE(
  Add_117_out_0_output, AI_STATIC,
  0, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Add_117_out_0_output_array, NULL)

/* Tensor #1 */
AI_TENSOR_OBJ_DECLARE(
  Add_132_out_0_output, AI_STATIC,
  1, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Add_132_out_0_output_array, NULL)

/* Tensor #2 */
AI_TENSOR_OBJ_DECLARE(
  Add_147_out_0_output, AI_STATIC,
  2, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Add_147_out_0_output_array, NULL)

/* Tensor #3 */
AI_TENSOR_OBJ_DECLARE(
  Add_174_out_0_output, AI_STATIC,
  3, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 16, 16), AI_STRIDE_INIT(4, 4, 4, 384, 6144),
  1, &Add_174_out_0_output_array, NULL)

/* Tensor #4 */
AI_TENSOR_OBJ_DECLARE(
  Add_189_out_0_output, AI_STATIC,
  4, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 16, 16), AI_STRIDE_INIT(4, 4, 4, 384, 6144),
  1, &Add_189_out_0_output_array, NULL)

/* Tensor #5 */
AI_TENSOR_OBJ_DECLARE(
  Add_219_out_0_output, AI_STATIC,
  5, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 8, 8), AI_STRIDE_INIT(4, 4, 4, 640, 5120),
  1, &Add_219_out_0_output_array, NULL)

/* Tensor #6 */
AI_TENSOR_OBJ_DECLARE(
  Add_234_out_0_output, AI_STATIC,
  6, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 8, 8), AI_STRIDE_INIT(4, 4, 4, 640, 5120),
  1, &Add_234_out_0_output_array, NULL)

/* Tensor #7 */
AI_TENSOR_OBJ_DECLARE(
  Add_429_out_0_output, AI_STATIC,
  7, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Add_429_out_0_output_array, NULL)

/* Tensor #8 */
AI_TENSOR_OBJ_DECLARE(
  Add_45_out_0_output, AI_STATIC,
  8, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 64, 64), AI_STRIDE_INIT(4, 4, 4, 96, 6144),
  1, &Add_45_out_0_output_array, NULL)

/* Tensor #9 */
AI_TENSOR_OBJ_DECLARE(
  Add_493_out_0_output, AI_STATIC,
  9, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Add_493_out_0_output_array, NULL)

/* Tensor #10 */
AI_TENSOR_OBJ_DECLARE(
  Add_72_out_0_output, AI_STATIC,
  10, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 32, 32), AI_STRIDE_INIT(4, 4, 4, 128, 4096),
  1, &Add_72_out_0_output_array, NULL)

/* Tensor #11 */
AI_TENSOR_OBJ_DECLARE(
  Add_87_out_0_output, AI_STATIC,
  11, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 32, 32), AI_STRIDE_INIT(4, 4, 4, 128, 4096),
  1, &Add_87_out_0_output_array, NULL)

/* Tensor #12 */
AI_TENSOR_OBJ_DECLARE(
  Clip_101_out_0_output, AI_STATIC,
  12, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 16, 16), AI_STRIDE_INIT(4, 4, 4, 768, 12288),
  1, &Clip_101_out_0_output_array, NULL)

/* Tensor #13 */
AI_TENSOR_OBJ_DECLARE(
  Clip_108_out_0_output, AI_STATIC,
  13, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_108_out_0_output_array, NULL)

/* Tensor #14 */
AI_TENSOR_OBJ_DECLARE(
  Clip_113_out_0_output, AI_STATIC,
  14, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_113_out_0_output_array, NULL)

/* Tensor #15 */
AI_TENSOR_OBJ_DECLARE(
  Clip_123_out_0_output, AI_STATIC,
  15, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_123_out_0_output_array, NULL)

/* Tensor #16 */
AI_TENSOR_OBJ_DECLARE(
  Clip_128_out_0_output, AI_STATIC,
  16, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_128_out_0_output_array, NULL)

/* Tensor #17 */
AI_TENSOR_OBJ_DECLARE(
  Clip_12_out_0_output, AI_STATIC,
  17, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 128, 128), AI_STRIDE_INIT(4, 4, 4, 128, 16384),
  1, &Clip_12_out_0_output_array, NULL)

/* Tensor #18 */
AI_TENSOR_OBJ_DECLARE(
  Clip_138_out_0_output, AI_STATIC,
  18, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_138_out_0_output_array, NULL)

/* Tensor #19 */
AI_TENSOR_OBJ_DECLARE(
  Clip_143_out_0_output, AI_STATIC,
  19, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_143_out_0_output_array, NULL)

/* Tensor #20 */
AI_TENSOR_OBJ_DECLARE(
  Clip_153_out_0_output, AI_STATIC,
  20, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_153_out_0_output_array, NULL)

/* Tensor #21 */
AI_TENSOR_OBJ_DECLARE(
  Clip_158_out_0_output, AI_STATIC,
  21, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Clip_158_out_0_output_array, NULL)

/* Tensor #22 */
AI_TENSOR_OBJ_DECLARE(
  Clip_165_out_0_output, AI_STATIC,
  22, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Clip_165_out_0_output_array, NULL)

/* Tensor #23 */
AI_TENSOR_OBJ_DECLARE(
  Clip_170_out_0_output, AI_STATIC,
  23, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Clip_170_out_0_output_array, NULL)

/* Tensor #24 */
AI_TENSOR_OBJ_DECLARE(
  Clip_17_out_0_output, AI_STATIC,
  24, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 128, 128), AI_STRIDE_INIT(4, 4, 4, 128, 16384),
  1, &Clip_17_out_0_output_array, NULL)

/* Tensor #25 */
AI_TENSOR_OBJ_DECLARE(
  Clip_180_out_0_output, AI_STATIC,
  25, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Clip_180_out_0_output_array, NULL)

/* Tensor #26 */
AI_TENSOR_OBJ_DECLARE(
  Clip_185_out_0_output, AI_STATIC,
  26, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Clip_185_out_0_output_array, NULL)

/* Tensor #27 */
AI_TENSOR_OBJ_DECLARE(
  Clip_198_out_0_output, AI_STATIC,
  27, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Clip_198_out_0_output_array, NULL)

/* Tensor #28 */
AI_TENSOR_OBJ_DECLARE(
  Clip_203_out_0_output, AI_STATIC,
  28, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 8, 8), AI_STRIDE_INIT(4, 4, 4, 2304, 18432),
  1, &Clip_203_out_0_output_array, NULL)

/* Tensor #29 */
AI_TENSOR_OBJ_DECLARE(
  Clip_210_out_0_output, AI_STATIC,
  29, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_210_out_0_output_array, NULL)

/* Tensor #30 */
AI_TENSOR_OBJ_DECLARE(
  Clip_215_out_0_output, AI_STATIC,
  30, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_215_out_0_output_array, NULL)

/* Tensor #31 */
AI_TENSOR_OBJ_DECLARE(
  Clip_225_out_0_output, AI_STATIC,
  31, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_225_out_0_output_array, NULL)

/* Tensor #32 */
AI_TENSOR_OBJ_DECLARE(
  Clip_230_out_0_output, AI_STATIC,
  32, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_230_out_0_output_array, NULL)

/* Tensor #33 */
AI_TENSOR_OBJ_DECLARE(
  Clip_240_out_0_output, AI_STATIC,
  33, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_240_out_0_output_array, NULL)

/* Tensor #34 */
AI_TENSOR_OBJ_DECLARE(
  Clip_245_out_0_output, AI_STATIC,
  34, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Clip_245_out_0_output_array, NULL)

/* Tensor #35 */
AI_TENSOR_OBJ_DECLARE(
  Clip_24_out_0_output, AI_STATIC,
  35, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 128, 128), AI_STRIDE_INIT(4, 4, 4, 384, 49152),
  1, &Clip_24_out_0_output_array, NULL)

/* Tensor #36 */
AI_TENSOR_OBJ_DECLARE(
  Clip_252_out_0_output, AI_STATIC,
  36, 0x0,
  AI_SHAPE_INIT(4, 1, 1280, 8, 8), AI_STRIDE_INIT(4, 4, 4, 5120, 40960),
  1, &Clip_252_out_0_output_array, NULL)

/* Tensor #37 */
AI_TENSOR_OBJ_DECLARE(
  Clip_263_out_0_output, AI_STATIC,
  37, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Clip_263_out_0_output_array, NULL)

/* Tensor #38 */
AI_TENSOR_OBJ_DECLARE(
  Clip_271_out_0_output, AI_STATIC,
  38, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Clip_271_out_0_output_array, NULL)

/* Tensor #39 */
AI_TENSOR_OBJ_DECLARE(
  Clip_279_out_0_output, AI_STATIC,
  39, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Clip_279_out_0_output_array, NULL)

/* Tensor #40 */
AI_TENSOR_OBJ_DECLARE(
  Clip_287_out_0_output, AI_STATIC,
  40, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Clip_287_out_0_output_array, NULL)

/* Tensor #41 */
AI_TENSOR_OBJ_DECLARE(
  Clip_29_out_0_output, AI_STATIC,
  41, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 64, 64), AI_STRIDE_INIT(4, 4, 4, 384, 24576),
  1, &Clip_29_out_0_output_array, NULL)

/* Tensor #42 */
AI_TENSOR_OBJ_DECLARE(
  Clip_315_out_0_output, AI_STATIC,
  42, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Clip_315_out_0_output_array, NULL)

/* Tensor #43 */
AI_TENSOR_OBJ_DECLARE(
  Clip_323_out_0_output, AI_STATIC,
  43, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Clip_323_out_0_output_array, NULL)

/* Tensor #44 */
AI_TENSOR_OBJ_DECLARE(
  Clip_331_out_0_output, AI_STATIC,
  44, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Clip_331_out_0_output_array, NULL)

/* Tensor #45 */
AI_TENSOR_OBJ_DECLARE(
  Clip_339_out_0_output, AI_STATIC,
  45, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Clip_339_out_0_output_array, NULL)

/* Tensor #46 */
AI_TENSOR_OBJ_DECLARE(
  Clip_347_out_0_output, AI_STATIC,
  46, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Clip_347_out_0_output_array, NULL)

/* Tensor #47 */
AI_TENSOR_OBJ_DECLARE(
  Clip_36_out_0_output, AI_STATIC,
  47, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Clip_36_out_0_output_array, NULL)

/* Tensor #48 */
AI_TENSOR_OBJ_DECLARE(
  Clip_375_out_0_output, AI_STATIC,
  48, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Clip_375_out_0_output_array, NULL)

/* Tensor #49 */
AI_TENSOR_OBJ_DECLARE(
  Clip_383_out_0_output, AI_STATIC,
  49, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Clip_383_out_0_output_array, NULL)

/* Tensor #50 */
AI_TENSOR_OBJ_DECLARE(
  Clip_391_out_0_output, AI_STATIC,
  50, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Clip_391_out_0_output_array, NULL)

/* Tensor #51 */
AI_TENSOR_OBJ_DECLARE(
  Clip_399_out_0_output, AI_STATIC,
  51, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Clip_399_out_0_output_array, NULL)

/* Tensor #52 */
AI_TENSOR_OBJ_DECLARE(
  Clip_407_out_0_output, AI_STATIC,
  52, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Clip_407_out_0_output_array, NULL)

/* Tensor #53 */
AI_TENSOR_OBJ_DECLARE(
  Clip_41_out_0_output, AI_STATIC,
  53, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Clip_41_out_0_output_array, NULL)

/* Tensor #54 */
AI_TENSOR_OBJ_DECLARE(
  Clip_439_out_0_0_0_Resize_492_out_0_conversion_output, AI_STATIC,
  54, 0x1,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 2, 2, 256, 4096),
  1, &Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array, &Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array_intq)

/* Tensor #55 */
AI_TENSOR_OBJ_DECLARE(
  Clip_439_out_0_output, AI_STATIC,
  55, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Clip_439_out_0_output_array, NULL)

/* Tensor #56 */
AI_TENSOR_OBJ_DECLARE(
  Clip_447_out_0_output, AI_STATIC,
  56, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Clip_447_out_0_output_array, NULL)

/* Tensor #57 */
AI_TENSOR_OBJ_DECLARE(
  Clip_455_out_0_output, AI_STATIC,
  57, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Clip_455_out_0_output_array, NULL)

/* Tensor #58 */
AI_TENSOR_OBJ_DECLARE(
  Clip_463_out_0_output, AI_STATIC,
  58, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Clip_463_out_0_output_array, NULL)

/* Tensor #59 */
AI_TENSOR_OBJ_DECLARE(
  Clip_471_out_0_output, AI_STATIC,
  59, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Clip_471_out_0_output_array, NULL)

/* Tensor #60 */
AI_TENSOR_OBJ_DECLARE(
  Clip_503_out_0_output, AI_STATIC,
  60, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Clip_503_out_0_output_array, NULL)

/* Tensor #61 */
AI_TENSOR_OBJ_DECLARE(
  Clip_511_out_0_output, AI_STATIC,
  61, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Clip_511_out_0_output_array, NULL)

/* Tensor #62 */
AI_TENSOR_OBJ_DECLARE(
  Clip_519_out_0_output, AI_STATIC,
  62, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Clip_519_out_0_output_array, NULL)

/* Tensor #63 */
AI_TENSOR_OBJ_DECLARE(
  Clip_51_out_0_output, AI_STATIC,
  63, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Clip_51_out_0_output_array, NULL)

/* Tensor #64 */
AI_TENSOR_OBJ_DECLARE(
  Clip_527_out_0_output, AI_STATIC,
  64, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Clip_527_out_0_output_array, NULL)

/* Tensor #65 */
AI_TENSOR_OBJ_DECLARE(
  Clip_535_out_0_output, AI_STATIC,
  65, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Clip_535_out_0_output_array, NULL)

/* Tensor #66 */
AI_TENSOR_OBJ_DECLARE(
  Clip_56_out_0_output, AI_STATIC,
  66, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 32, 32), AI_STRIDE_INIT(4, 4, 4, 576, 18432),
  1, &Clip_56_out_0_output_array, NULL)

/* Tensor #67 */
AI_TENSOR_OBJ_DECLARE(
  Clip_63_out_0_output, AI_STATIC,
  67, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Clip_63_out_0_output_array, NULL)

/* Tensor #68 */
AI_TENSOR_OBJ_DECLARE(
  Clip_68_out_0_output, AI_STATIC,
  68, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Clip_68_out_0_output_array, NULL)

/* Tensor #69 */
AI_TENSOR_OBJ_DECLARE(
  Clip_78_out_0_output, AI_STATIC,
  69, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Clip_78_out_0_output_array, NULL)

/* Tensor #70 */
AI_TENSOR_OBJ_DECLARE(
  Clip_83_out_0_output, AI_STATIC,
  70, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Clip_83_out_0_output_array, NULL)

/* Tensor #71 */
AI_TENSOR_OBJ_DECLARE(
  Clip_96_out_0_output, AI_STATIC,
  71, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Clip_96_out_0_output_array, NULL)

/* Tensor #72 */
AI_TENSOR_OBJ_DECLARE(
  Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output, AI_STATIC,
  72, 0x0,
  AI_SHAPE_INIT(4, 1, 6820, 1, 81), AI_STRIDE_INIT(4, 4, 4, 27280, 27280),
  1, &Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output_array, NULL)

/* Tensor #73 */
AI_TENSOR_OBJ_DECLARE(
  Concat_546_output, AI_STATIC,
  73, 0x1,
  AI_SHAPE_INIT(4, 1, 6820, 1, 81), AI_STRIDE_INIT(4, 2, 2, 13640, 13640),
  1, &Concat_546_output_array, &Concat_546_output_array_intq)

/* Tensor #74 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_102_out_0_bias, AI_STATIC,
  74, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_102_out_0_bias_array, NULL)

/* Tensor #75 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_102_out_0_output, AI_STATIC,
  75, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Conv2D_102_out_0_output_array, NULL)

/* Tensor #76 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_102_out_0_scratch0, AI_STATIC,
  76, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_102_out_0_scratch0_array, NULL)

/* Tensor #77 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_102_out_0_weights, AI_STATIC,
  77, 0x0,
  AI_SHAPE_INIT(4, 192, 1, 1, 64), AI_STRIDE_INIT(4, 4, 768, 49152, 49152),
  1, &Conv2D_102_out_0_weights_array, NULL)

/* Tensor #78 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_105_out_0_bias, AI_STATIC,
  78, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_105_out_0_bias_array, NULL)

/* Tensor #79 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_105_out_0_output, AI_STATIC,
  79, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_105_out_0_output_array, NULL)

/* Tensor #80 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_105_out_0_scratch0, AI_STATIC,
  80, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_105_out_0_scratch0_array, NULL)

/* Tensor #81 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_105_out_0_weights, AI_STATIC,
  81, 0x0,
  AI_SHAPE_INIT(4, 64, 1, 1, 384), AI_STRIDE_INIT(4, 4, 256, 98304, 98304),
  1, &Conv2D_105_out_0_weights_array, NULL)

/* Tensor #82 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_110_out_0_bias, AI_STATIC,
  82, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_110_out_0_bias_array, NULL)

/* Tensor #83 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_110_out_0_output, AI_STATIC,
  83, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_110_out_0_output_array, NULL)

/* Tensor #84 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_110_out_0_weights, AI_STATIC,
  84, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 384), AI_STRIDE_INIT(4, 1, 384, 384, 384),
  1, &Conv2D_110_out_0_weights_array, NULL)

/* Tensor #85 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_114_out_0_bias, AI_STATIC,
  85, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_114_out_0_bias_array, NULL)

/* Tensor #86 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_114_out_0_output, AI_STATIC,
  86, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Conv2D_114_out_0_output_array, NULL)

/* Tensor #87 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_114_out_0_scratch0, AI_STATIC,
  87, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_114_out_0_scratch0_array, NULL)

/* Tensor #88 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_114_out_0_weights, AI_STATIC,
  88, 0x0,
  AI_SHAPE_INIT(4, 384, 1, 1, 64), AI_STRIDE_INIT(4, 4, 1536, 98304, 98304),
  1, &Conv2D_114_out_0_weights_array, NULL)

/* Tensor #89 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_120_out_0_bias, AI_STATIC,
  89, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_120_out_0_bias_array, NULL)

/* Tensor #90 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_120_out_0_output, AI_STATIC,
  90, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_120_out_0_output_array, NULL)

/* Tensor #91 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_120_out_0_scratch0, AI_STATIC,
  91, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_120_out_0_scratch0_array, NULL)

/* Tensor #92 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_120_out_0_weights, AI_STATIC,
  92, 0x0,
  AI_SHAPE_INIT(4, 64, 1, 1, 384), AI_STRIDE_INIT(4, 4, 256, 98304, 98304),
  1, &Conv2D_120_out_0_weights_array, NULL)

/* Tensor #93 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_125_out_0_bias, AI_STATIC,
  93, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_125_out_0_bias_array, NULL)

/* Tensor #94 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_125_out_0_output, AI_STATIC,
  94, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_125_out_0_output_array, NULL)

/* Tensor #95 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_125_out_0_weights, AI_STATIC,
  95, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 384), AI_STRIDE_INIT(4, 1, 384, 384, 384),
  1, &Conv2D_125_out_0_weights_array, NULL)

/* Tensor #96 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_129_out_0_bias, AI_STATIC,
  96, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_129_out_0_bias_array, NULL)

/* Tensor #97 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_129_out_0_output, AI_STATIC,
  97, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Conv2D_129_out_0_output_array, NULL)

/* Tensor #98 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_129_out_0_scratch0, AI_STATIC,
  98, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_129_out_0_scratch0_array, NULL)

/* Tensor #99 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_129_out_0_weights, AI_STATIC,
  99, 0x0,
  AI_SHAPE_INIT(4, 384, 1, 1, 64), AI_STRIDE_INIT(4, 4, 1536, 98304, 98304),
  1, &Conv2D_129_out_0_weights_array, NULL)

/* Tensor #100 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_135_out_0_bias, AI_STATIC,
  100, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_135_out_0_bias_array, NULL)

/* Tensor #101 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_135_out_0_output, AI_STATIC,
  101, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_135_out_0_output_array, NULL)

/* Tensor #102 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_135_out_0_scratch0, AI_STATIC,
  102, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_135_out_0_scratch0_array, NULL)

/* Tensor #103 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_135_out_0_weights, AI_STATIC,
  103, 0x0,
  AI_SHAPE_INIT(4, 64, 1, 1, 384), AI_STRIDE_INIT(4, 4, 256, 98304, 98304),
  1, &Conv2D_135_out_0_weights_array, NULL)

/* Tensor #104 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_140_out_0_bias, AI_STATIC,
  104, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_140_out_0_bias_array, NULL)

/* Tensor #105 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_140_out_0_output, AI_STATIC,
  105, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_140_out_0_output_array, NULL)

/* Tensor #106 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_140_out_0_weights, AI_STATIC,
  106, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 384), AI_STRIDE_INIT(4, 1, 384, 384, 384),
  1, &Conv2D_140_out_0_weights_array, NULL)

/* Tensor #107 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_144_out_0_bias, AI_STATIC,
  107, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_144_out_0_bias_array, NULL)

/* Tensor #108 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_144_out_0_output, AI_STATIC,
  108, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 16, 16), AI_STRIDE_INIT(4, 4, 4, 256, 4096),
  1, &Conv2D_144_out_0_output_array, NULL)

/* Tensor #109 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_144_out_0_scratch0, AI_STATIC,
  109, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_144_out_0_scratch0_array, NULL)

/* Tensor #110 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_144_out_0_weights, AI_STATIC,
  110, 0x0,
  AI_SHAPE_INIT(4, 384, 1, 1, 64), AI_STRIDE_INIT(4, 4, 1536, 98304, 98304),
  1, &Conv2D_144_out_0_weights_array, NULL)

/* Tensor #111 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_14_out_0_bias, AI_STATIC,
  111, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_14_out_0_bias_array, NULL)

/* Tensor #112 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_14_out_0_output, AI_STATIC,
  112, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 128, 128), AI_STRIDE_INIT(4, 4, 4, 128, 16384),
  1, &Conv2D_14_out_0_output_array, NULL)

/* Tensor #113 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_14_out_0_weights, AI_STATIC,
  113, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 32), AI_STRIDE_INIT(4, 1, 32, 32, 32),
  1, &Conv2D_14_out_0_weights_array, NULL)

/* Tensor #114 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_150_out_0_bias, AI_STATIC,
  114, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_150_out_0_bias_array, NULL)

/* Tensor #115 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_150_out_0_output, AI_STATIC,
  115, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_150_out_0_output_array, NULL)

/* Tensor #116 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_150_out_0_scratch0, AI_STATIC,
  116, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &Conv2D_150_out_0_scratch0_array, NULL)

/* Tensor #117 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_150_out_0_weights, AI_STATIC,
  117, 0x0,
  AI_SHAPE_INIT(4, 64, 1, 1, 384), AI_STRIDE_INIT(4, 4, 256, 98304, 98304),
  1, &Conv2D_150_out_0_weights_array, NULL)

/* Tensor #118 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_155_out_0_bias, AI_STATIC,
  118, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_155_out_0_bias_array, NULL)

/* Tensor #119 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_155_out_0_output, AI_STATIC,
  119, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1536, 24576),
  1, &Conv2D_155_out_0_output_array, NULL)

/* Tensor #120 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_155_out_0_weights, AI_STATIC,
  120, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 384), AI_STRIDE_INIT(4, 1, 384, 384, 384),
  1, &Conv2D_155_out_0_weights_array, NULL)

/* Tensor #121 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_159_out_0_bias, AI_STATIC,
  121, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_159_out_0_bias_array, NULL)

/* Tensor #122 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_159_out_0_output, AI_STATIC,
  122, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 16, 16), AI_STRIDE_INIT(4, 4, 4, 384, 6144),
  1, &Conv2D_159_out_0_output_array, NULL)

/* Tensor #123 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_159_out_0_scratch0, AI_STATIC,
  123, 0x0,
  AI_SHAPE_INIT(4, 1, 384, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1536, 1536),
  1, &Conv2D_159_out_0_scratch0_array, NULL)

/* Tensor #124 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_159_out_0_weights, AI_STATIC,
  124, 0x0,
  AI_SHAPE_INIT(4, 384, 1, 1, 96), AI_STRIDE_INIT(4, 4, 1536, 147456, 147456),
  1, &Conv2D_159_out_0_weights_array, NULL)

/* Tensor #125 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_162_out_0_bias, AI_STATIC,
  125, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_162_out_0_bias_array, NULL)

/* Tensor #126 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_162_out_0_output, AI_STATIC,
  126, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Conv2D_162_out_0_output_array, NULL)

/* Tensor #127 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_162_out_0_scratch0, AI_STATIC,
  127, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_162_out_0_scratch0_array, NULL)

/* Tensor #128 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_162_out_0_weights, AI_STATIC,
  128, 0x0,
  AI_SHAPE_INIT(4, 96, 1, 1, 576), AI_STRIDE_INIT(4, 4, 384, 221184, 221184),
  1, &Conv2D_162_out_0_weights_array, NULL)

/* Tensor #129 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_167_out_0_bias, AI_STATIC,
  129, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_167_out_0_bias_array, NULL)

/* Tensor #130 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_167_out_0_output, AI_STATIC,
  130, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Conv2D_167_out_0_output_array, NULL)

/* Tensor #131 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_167_out_0_weights, AI_STATIC,
  131, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 576), AI_STRIDE_INIT(4, 1, 576, 576, 576),
  1, &Conv2D_167_out_0_weights_array, NULL)

/* Tensor #132 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_171_out_0_bias, AI_STATIC,
  132, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_171_out_0_bias_array, NULL)

/* Tensor #133 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_171_out_0_output, AI_STATIC,
  133, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 16, 16), AI_STRIDE_INIT(4, 4, 4, 384, 6144),
  1, &Conv2D_171_out_0_output_array, NULL)

/* Tensor #134 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_171_out_0_scratch0, AI_STATIC,
  134, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_171_out_0_scratch0_array, NULL)

/* Tensor #135 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_171_out_0_weights, AI_STATIC,
  135, 0x0,
  AI_SHAPE_INIT(4, 576, 1, 1, 96), AI_STRIDE_INIT(4, 4, 2304, 221184, 221184),
  1, &Conv2D_171_out_0_weights_array, NULL)

/* Tensor #136 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_177_out_0_bias, AI_STATIC,
  136, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_177_out_0_bias_array, NULL)

/* Tensor #137 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_177_out_0_output, AI_STATIC,
  137, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Conv2D_177_out_0_output_array, NULL)

/* Tensor #138 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_177_out_0_scratch0, AI_STATIC,
  138, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_177_out_0_scratch0_array, NULL)

/* Tensor #139 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_177_out_0_weights, AI_STATIC,
  139, 0x0,
  AI_SHAPE_INIT(4, 96, 1, 1, 576), AI_STRIDE_INIT(4, 4, 384, 221184, 221184),
  1, &Conv2D_177_out_0_weights_array, NULL)

/* Tensor #140 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_182_out_0_bias, AI_STATIC,
  140, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_182_out_0_bias_array, NULL)

/* Tensor #141 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_182_out_0_output, AI_STATIC,
  141, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Conv2D_182_out_0_output_array, NULL)

/* Tensor #142 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_182_out_0_weights, AI_STATIC,
  142, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 576), AI_STRIDE_INIT(4, 1, 576, 576, 576),
  1, &Conv2D_182_out_0_weights_array, NULL)

/* Tensor #143 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_186_out_0_bias, AI_STATIC,
  143, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_186_out_0_bias_array, NULL)

/* Tensor #144 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_186_out_0_output, AI_STATIC,
  144, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 16, 16), AI_STRIDE_INIT(4, 4, 4, 384, 6144),
  1, &Conv2D_186_out_0_output_array, NULL)

/* Tensor #145 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_186_out_0_scratch0, AI_STATIC,
  145, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_186_out_0_scratch0_array, NULL)

/* Tensor #146 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_186_out_0_weights, AI_STATIC,
  146, 0x0,
  AI_SHAPE_INIT(4, 576, 1, 1, 96), AI_STRIDE_INIT(4, 4, 2304, 221184, 221184),
  1, &Conv2D_186_out_0_weights_array, NULL)

/* Tensor #147 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_18_out_0_bias, AI_STATIC,
  147, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &Conv2D_18_out_0_bias_array, NULL)

/* Tensor #148 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_18_out_0_output, AI_STATIC,
  148, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 128, 128), AI_STRIDE_INIT(4, 4, 4, 64, 8192),
  1, &Conv2D_18_out_0_output_array, NULL)

/* Tensor #149 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_18_out_0_scratch0, AI_STATIC,
  149, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_18_out_0_scratch0_array, NULL)

/* Tensor #150 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_18_out_0_weights, AI_STATIC,
  150, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 16), AI_STRIDE_INIT(4, 4, 128, 2048, 2048),
  1, &Conv2D_18_out_0_weights_array, NULL)

/* Tensor #151 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_192_out_0_bias, AI_STATIC,
  151, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_192_out_0_bias_array, NULL)

/* Tensor #152 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_192_out_0_output, AI_STATIC,
  152, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_192_out_0_output_array, NULL)

/* Tensor #153 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_192_out_0_scratch0, AI_STATIC,
  153, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_192_out_0_scratch0_array, NULL)

/* Tensor #154 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_192_out_0_weights, AI_STATIC,
  154, 0x0,
  AI_SHAPE_INIT(4, 96, 1, 1, 128), AI_STRIDE_INIT(4, 4, 384, 49152, 49152),
  1, &Conv2D_192_out_0_weights_array, NULL)

/* Tensor #155 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_195_out_0_bias, AI_STATIC,
  155, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_195_out_0_bias_array, NULL)

/* Tensor #156 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_195_out_0_output, AI_STATIC,
  156, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 16, 16), AI_STRIDE_INIT(4, 4, 4, 2304, 36864),
  1, &Conv2D_195_out_0_output_array, NULL)

/* Tensor #157 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_195_out_0_scratch0, AI_STATIC,
  157, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_195_out_0_scratch0_array, NULL)

/* Tensor #158 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_195_out_0_weights, AI_STATIC,
  158, 0x0,
  AI_SHAPE_INIT(4, 96, 1, 1, 576), AI_STRIDE_INIT(4, 4, 384, 221184, 221184),
  1, &Conv2D_195_out_0_weights_array, NULL)

/* Tensor #159 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_200_out_0_bias, AI_STATIC,
  159, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_200_out_0_bias_array, NULL)

/* Tensor #160 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_200_out_0_output, AI_STATIC,
  160, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 8, 8), AI_STRIDE_INIT(4, 4, 4, 2304, 18432),
  1, &Conv2D_200_out_0_output_array, NULL)

/* Tensor #161 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_200_out_0_weights, AI_STATIC,
  161, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 576), AI_STRIDE_INIT(4, 1, 576, 576, 576),
  1, &Conv2D_200_out_0_weights_array, NULL)

/* Tensor #162 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_204_out_0_bias, AI_STATIC,
  162, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_204_out_0_bias_array, NULL)

/* Tensor #163 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_204_out_0_output, AI_STATIC,
  163, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 8, 8), AI_STRIDE_INIT(4, 4, 4, 640, 5120),
  1, &Conv2D_204_out_0_output_array, NULL)

/* Tensor #164 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_204_out_0_scratch0, AI_STATIC,
  164, 0x0,
  AI_SHAPE_INIT(4, 1, 576, 1, 1), AI_STRIDE_INIT(4, 4, 4, 2304, 2304),
  1, &Conv2D_204_out_0_scratch0_array, NULL)

/* Tensor #165 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_204_out_0_weights, AI_STATIC,
  165, 0x0,
  AI_SHAPE_INIT(4, 576, 1, 1, 160), AI_STRIDE_INIT(4, 4, 2304, 368640, 368640),
  1, &Conv2D_204_out_0_weights_array, NULL)

/* Tensor #166 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_207_out_0_bias, AI_STATIC,
  166, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_207_out_0_bias_array, NULL)

/* Tensor #167 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_207_out_0_output, AI_STATIC,
  167, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_207_out_0_output_array, NULL)

/* Tensor #168 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_207_out_0_scratch0, AI_STATIC,
  168, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_207_out_0_scratch0_array, NULL)

/* Tensor #169 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_207_out_0_weights, AI_STATIC,
  169, 0x0,
  AI_SHAPE_INIT(4, 160, 1, 1, 960), AI_STRIDE_INIT(4, 4, 640, 614400, 614400),
  1, &Conv2D_207_out_0_weights_array, NULL)

/* Tensor #170 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_212_out_0_bias, AI_STATIC,
  170, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_212_out_0_bias_array, NULL)

/* Tensor #171 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_212_out_0_output, AI_STATIC,
  171, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_212_out_0_output_array, NULL)

/* Tensor #172 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_212_out_0_weights, AI_STATIC,
  172, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 960), AI_STRIDE_INIT(4, 1, 960, 960, 960),
  1, &Conv2D_212_out_0_weights_array, NULL)

/* Tensor #173 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_216_out_0_bias, AI_STATIC,
  173, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_216_out_0_bias_array, NULL)

/* Tensor #174 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_216_out_0_output, AI_STATIC,
  174, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 8, 8), AI_STRIDE_INIT(4, 4, 4, 640, 5120),
  1, &Conv2D_216_out_0_output_array, NULL)

/* Tensor #175 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_216_out_0_scratch0, AI_STATIC,
  175, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_216_out_0_scratch0_array, NULL)

/* Tensor #176 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_216_out_0_weights, AI_STATIC,
  176, 0x0,
  AI_SHAPE_INIT(4, 960, 1, 1, 160), AI_STRIDE_INIT(4, 4, 3840, 614400, 614400),
  1, &Conv2D_216_out_0_weights_array, NULL)

/* Tensor #177 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_21_out_0_bias, AI_STATIC,
  177, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_21_out_0_bias_array, NULL)

/* Tensor #178 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_21_out_0_output, AI_STATIC,
  178, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 128, 128), AI_STRIDE_INIT(4, 4, 4, 384, 49152),
  1, &Conv2D_21_out_0_output_array, NULL)

/* Tensor #179 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_21_out_0_scratch0, AI_STATIC,
  179, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &Conv2D_21_out_0_scratch0_array, NULL)

/* Tensor #180 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_21_out_0_weights, AI_STATIC,
  180, 0x0,
  AI_SHAPE_INIT(4, 16, 1, 1, 96), AI_STRIDE_INIT(4, 4, 64, 6144, 6144),
  1, &Conv2D_21_out_0_weights_array, NULL)

/* Tensor #181 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_222_out_0_bias, AI_STATIC,
  181, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_222_out_0_bias_array, NULL)

/* Tensor #182 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_222_out_0_output, AI_STATIC,
  182, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_222_out_0_output_array, NULL)

/* Tensor #183 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_222_out_0_scratch0, AI_STATIC,
  183, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_222_out_0_scratch0_array, NULL)

/* Tensor #184 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_222_out_0_weights, AI_STATIC,
  184, 0x0,
  AI_SHAPE_INIT(4, 160, 1, 1, 960), AI_STRIDE_INIT(4, 4, 640, 614400, 614400),
  1, &Conv2D_222_out_0_weights_array, NULL)

/* Tensor #185 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_227_out_0_bias, AI_STATIC,
  185, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_227_out_0_bias_array, NULL)

/* Tensor #186 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_227_out_0_output, AI_STATIC,
  186, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_227_out_0_output_array, NULL)

/* Tensor #187 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_227_out_0_weights, AI_STATIC,
  187, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 960), AI_STRIDE_INIT(4, 1, 960, 960, 960),
  1, &Conv2D_227_out_0_weights_array, NULL)

/* Tensor #188 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_231_out_0_bias, AI_STATIC,
  188, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_231_out_0_bias_array, NULL)

/* Tensor #189 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_231_out_0_output, AI_STATIC,
  189, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 8, 8), AI_STRIDE_INIT(4, 4, 4, 640, 5120),
  1, &Conv2D_231_out_0_output_array, NULL)

/* Tensor #190 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_231_out_0_scratch0, AI_STATIC,
  190, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_231_out_0_scratch0_array, NULL)

/* Tensor #191 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_231_out_0_weights, AI_STATIC,
  191, 0x0,
  AI_SHAPE_INIT(4, 960, 1, 1, 160), AI_STRIDE_INIT(4, 4, 3840, 614400, 614400),
  1, &Conv2D_231_out_0_weights_array, NULL)

/* Tensor #192 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_237_out_0_bias, AI_STATIC,
  192, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_237_out_0_bias_array, NULL)

/* Tensor #193 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_237_out_0_output, AI_STATIC,
  193, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_237_out_0_output_array, NULL)

/* Tensor #194 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_237_out_0_scratch0, AI_STATIC,
  194, 0x0,
  AI_SHAPE_INIT(4, 1, 160, 1, 1), AI_STRIDE_INIT(4, 4, 4, 640, 640),
  1, &Conv2D_237_out_0_scratch0_array, NULL)

/* Tensor #195 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_237_out_0_weights, AI_STATIC,
  195, 0x0,
  AI_SHAPE_INIT(4, 160, 1, 1, 960), AI_STRIDE_INIT(4, 4, 640, 614400, 614400),
  1, &Conv2D_237_out_0_weights_array, NULL)

/* Tensor #196 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_242_out_0_bias, AI_STATIC,
  196, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_242_out_0_bias_array, NULL)

/* Tensor #197 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_242_out_0_output, AI_STATIC,
  197, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 8, 8), AI_STRIDE_INIT(4, 4, 4, 3840, 30720),
  1, &Conv2D_242_out_0_output_array, NULL)

/* Tensor #198 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_242_out_0_weights, AI_STATIC,
  198, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 960), AI_STRIDE_INIT(4, 1, 960, 960, 960),
  1, &Conv2D_242_out_0_weights_array, NULL)

/* Tensor #199 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_246_out_0_bias, AI_STATIC,
  199, 0x0,
  AI_SHAPE_INIT(4, 1, 320, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1280, 1280),
  1, &Conv2D_246_out_0_bias_array, NULL)

/* Tensor #200 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_246_out_0_output, AI_STATIC,
  200, 0x0,
  AI_SHAPE_INIT(4, 1, 320, 8, 8), AI_STRIDE_INIT(4, 4, 4, 1280, 10240),
  1, &Conv2D_246_out_0_output_array, NULL)

/* Tensor #201 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_246_out_0_scratch0, AI_STATIC,
  201, 0x0,
  AI_SHAPE_INIT(4, 1, 960, 1, 1), AI_STRIDE_INIT(4, 4, 4, 3840, 3840),
  1, &Conv2D_246_out_0_scratch0_array, NULL)

/* Tensor #202 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_246_out_0_weights, AI_STATIC,
  202, 0x0,
  AI_SHAPE_INIT(4, 960, 1, 1, 320), AI_STRIDE_INIT(4, 4, 3840, 1228800, 1228800),
  1, &Conv2D_246_out_0_weights_array, NULL)

/* Tensor #203 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_249_out_0_bias, AI_STATIC,
  203, 0x0,
  AI_SHAPE_INIT(4, 1, 1280, 1, 1), AI_STRIDE_INIT(4, 4, 4, 5120, 5120),
  1, &Conv2D_249_out_0_bias_array, NULL)

/* Tensor #204 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_249_out_0_output, AI_STATIC,
  204, 0x0,
  AI_SHAPE_INIT(4, 1, 1280, 8, 8), AI_STRIDE_INIT(4, 4, 4, 5120, 40960),
  1, &Conv2D_249_out_0_output_array, NULL)

/* Tensor #205 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_249_out_0_scratch0, AI_STATIC,
  205, 0x0,
  AI_SHAPE_INIT(4, 1, 320, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1280, 1280),
  1, &Conv2D_249_out_0_scratch0_array, NULL)

/* Tensor #206 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_249_out_0_weights, AI_STATIC,
  206, 0x0,
  AI_SHAPE_INIT(4, 320, 1, 1, 1280), AI_STRIDE_INIT(4, 4, 1280, 1638400, 1638400),
  1, &Conv2D_249_out_0_weights_array, NULL)

/* Tensor #207 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output, AI_STATIC,
  207, 0x1,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 2, 2, 256, 2048),
  1, &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array, &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array_intq)

/* Tensor #208 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_253_out_0_bias, AI_STATIC,
  208, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_253_out_0_bias_array, NULL)

/* Tensor #209 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_253_out_0_output, AI_STATIC,
  209, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_253_out_0_output_array, NULL)

/* Tensor #210 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_253_out_0_scratch0, AI_STATIC,
  210, 0x0,
  AI_SHAPE_INIT(4, 1, 1280, 1, 1), AI_STRIDE_INIT(4, 4, 4, 5120, 5120),
  1, &Conv2D_253_out_0_scratch0_array, NULL)

/* Tensor #211 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_253_out_0_weights, AI_STATIC,
  211, 0x0,
  AI_SHAPE_INIT(4, 1280, 1, 1, 128), AI_STRIDE_INIT(4, 4, 5120, 655360, 655360),
  1, &Conv2D_253_out_0_weights_array, NULL)

/* Tensor #212 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_257_out_0_bias, AI_STATIC,
  212, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_257_out_0_bias_array, NULL)

/* Tensor #213 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_257_out_0_output, AI_STATIC,
  213, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_257_out_0_output_array, NULL)

/* Tensor #214 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_257_out_0_weights, AI_STATIC,
  214, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_257_out_0_weights_array, NULL)

/* Tensor #215 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_260_out_0_bias, AI_STATIC,
  215, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_260_out_0_bias_array, NULL)

/* Tensor #216 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_260_out_0_output, AI_STATIC,
  216, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_260_out_0_output_array, NULL)

/* Tensor #217 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_260_out_0_scratch0, AI_STATIC,
  217, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_260_out_0_scratch0_array, NULL)

/* Tensor #218 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_260_out_0_weights, AI_STATIC,
  218, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_260_out_0_weights_array, NULL)

/* Tensor #219 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_265_out_0_bias, AI_STATIC,
  219, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_265_out_0_bias_array, NULL)

/* Tensor #220 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_265_out_0_output, AI_STATIC,
  220, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_265_out_0_output_array, NULL)

/* Tensor #221 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_265_out_0_weights, AI_STATIC,
  221, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_265_out_0_weights_array, NULL)

/* Tensor #222 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_268_out_0_bias, AI_STATIC,
  222, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_268_out_0_bias_array, NULL)

/* Tensor #223 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_268_out_0_output, AI_STATIC,
  223, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_268_out_0_output_array, NULL)

/* Tensor #224 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_268_out_0_scratch0, AI_STATIC,
  224, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_268_out_0_scratch0_array, NULL)

/* Tensor #225 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_268_out_0_weights, AI_STATIC,
  225, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_268_out_0_weights_array, NULL)

/* Tensor #226 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_26_out_0_bias, AI_STATIC,
  226, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_26_out_0_bias_array, NULL)

/* Tensor #227 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_26_out_0_output, AI_STATIC,
  227, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 64, 64), AI_STRIDE_INIT(4, 4, 4, 384, 24576),
  1, &Conv2D_26_out_0_output_array, NULL)

/* Tensor #228 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_26_out_0_weights, AI_STATIC,
  228, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 96), AI_STRIDE_INIT(4, 1, 96, 96, 96),
  1, &Conv2D_26_out_0_weights_array, NULL)

/* Tensor #229 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_273_out_0_bias, AI_STATIC,
  229, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_273_out_0_bias_array, NULL)

/* Tensor #230 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_273_out_0_output, AI_STATIC,
  230, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_273_out_0_output_array, NULL)

/* Tensor #231 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_273_out_0_weights, AI_STATIC,
  231, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_273_out_0_weights_array, NULL)

/* Tensor #232 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_276_out_0_bias, AI_STATIC,
  232, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_276_out_0_bias_array, NULL)

/* Tensor #233 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_276_out_0_output, AI_STATIC,
  233, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_276_out_0_output_array, NULL)

/* Tensor #234 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_276_out_0_scratch0, AI_STATIC,
  234, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_276_out_0_scratch0_array, NULL)

/* Tensor #235 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_276_out_0_weights, AI_STATIC,
  235, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_276_out_0_weights_array, NULL)

/* Tensor #236 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_281_out_0_bias, AI_STATIC,
  236, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_281_out_0_bias_array, NULL)

/* Tensor #237 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_281_out_0_output, AI_STATIC,
  237, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_281_out_0_output_array, NULL)

/* Tensor #238 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_281_out_0_weights, AI_STATIC,
  238, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_281_out_0_weights_array, NULL)

/* Tensor #239 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_284_out_0_bias, AI_STATIC,
  239, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_284_out_0_bias_array, NULL)

/* Tensor #240 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_284_out_0_output, AI_STATIC,
  240, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_284_out_0_output_array, NULL)

/* Tensor #241 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_284_out_0_scratch0, AI_STATIC,
  241, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_284_out_0_scratch0_array, NULL)

/* Tensor #242 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_284_out_0_weights, AI_STATIC,
  242, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_284_out_0_weights_array, NULL)

/* Tensor #243 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_289_out_0_bias, AI_STATIC,
  243, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_289_out_0_bias_array, NULL)

/* Tensor #244 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_289_out_0_output, AI_STATIC,
  244, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_289_out_0_output_array, NULL)

/* Tensor #245 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_289_out_0_weights, AI_STATIC,
  245, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_289_out_0_weights_array, NULL)

/* Tensor #246 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output, AI_STATIC,
  246, 0x1,
  AI_SHAPE_INIT(4, 1, 405, 8, 8), AI_STRIDE_INIT(4, 2, 2, 810, 6480),
  1, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #247 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output0, AI_STATIC,
  247, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 320), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #248 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_bias, AI_STATIC,
  248, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1620, 1620),
  1, &Conv2D_292_out_0_bias_array, NULL)

/* Tensor #249 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_output, AI_STATIC,
  249, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 8, 8), AI_STRIDE_INIT(4, 4, 4, 1620, 12960),
  1, &Conv2D_292_out_0_output_array, NULL)

/* Tensor #250 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_scratch0, AI_STATIC,
  250, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_292_out_0_scratch0_array, NULL)

/* Tensor #251 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_292_out_0_weights, AI_STATIC,
  251, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 405), AI_STRIDE_INIT(4, 4, 512, 207360, 207360),
  1, &Conv2D_292_out_0_weights_array, NULL)

/* Tensor #252 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_299_out_0_bias, AI_STATIC,
  252, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_299_out_0_bias_array, NULL)

/* Tensor #253 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_299_out_0_output, AI_STATIC,
  253, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 8, 8), AI_STRIDE_INIT(4, 4, 4, 512, 4096),
  1, &Conv2D_299_out_0_output_array, NULL)

/* Tensor #254 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_299_out_0_weights, AI_STATIC,
  254, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_299_out_0_weights_array, NULL)

/* Tensor #255 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output, AI_STATIC,
  255, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 8, 8), AI_STRIDE_INIT(4, 2, 2, 40, 320),
  1, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #256 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output0, AI_STATIC,
  256, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 320), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #257 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_bias, AI_STATIC,
  257, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 1, 1), AI_STRIDE_INIT(4, 4, 4, 80, 80),
  1, &Conv2D_302_out_0_bias_array, NULL)

/* Tensor #258 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_output, AI_STATIC,
  258, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 8, 8), AI_STRIDE_INIT(4, 4, 4, 80, 640),
  1, &Conv2D_302_out_0_output_array, NULL)

/* Tensor #259 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_scratch0, AI_STATIC,
  259, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_302_out_0_scratch0_array, NULL)

/* Tensor #260 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_302_out_0_weights, AI_STATIC,
  260, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 20), AI_STRIDE_INIT(4, 4, 512, 10240, 10240),
  1, &Conv2D_302_out_0_weights_array, NULL)

/* Tensor #261 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_309_out_0_bias, AI_STATIC,
  261, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_309_out_0_bias_array, NULL)

/* Tensor #262 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_309_out_0_output, AI_STATIC,
  262, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_309_out_0_output_array, NULL)

/* Tensor #263 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_309_out_0_weights, AI_STATIC,
  263, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_309_out_0_weights_array, NULL)

/* Tensor #264 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_30_out_0_bias, AI_STATIC,
  264, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &Conv2D_30_out_0_bias_array, NULL)

/* Tensor #265 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_30_out_0_output, AI_STATIC,
  265, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 64, 64), AI_STRIDE_INIT(4, 4, 4, 96, 6144),
  1, &Conv2D_30_out_0_output_array, NULL)

/* Tensor #266 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_30_out_0_scratch0, AI_STATIC,
  266, 0x0,
  AI_SHAPE_INIT(4, 1, 96, 1, 1), AI_STRIDE_INIT(4, 4, 4, 384, 384),
  1, &Conv2D_30_out_0_scratch0_array, NULL)

/* Tensor #267 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_30_out_0_weights, AI_STATIC,
  267, 0x0,
  AI_SHAPE_INIT(4, 96, 1, 1, 24), AI_STRIDE_INIT(4, 4, 384, 9216, 9216),
  1, &Conv2D_30_out_0_weights_array, NULL)

/* Tensor #268 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_312_out_0_bias, AI_STATIC,
  268, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_312_out_0_bias_array, NULL)

/* Tensor #269 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_312_out_0_output, AI_STATIC,
  269, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_312_out_0_output_array, NULL)

/* Tensor #270 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_312_out_0_scratch0, AI_STATIC,
  270, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_312_out_0_scratch0_array, NULL)

/* Tensor #271 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_312_out_0_weights, AI_STATIC,
  271, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_312_out_0_weights_array, NULL)

/* Tensor #272 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_317_out_0_bias, AI_STATIC,
  272, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_317_out_0_bias_array, NULL)

/* Tensor #273 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_317_out_0_output, AI_STATIC,
  273, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_317_out_0_output_array, NULL)

/* Tensor #274 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_317_out_0_weights, AI_STATIC,
  274, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_317_out_0_weights_array, NULL)

/* Tensor #275 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_320_out_0_bias, AI_STATIC,
  275, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_320_out_0_bias_array, NULL)

/* Tensor #276 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_320_out_0_output, AI_STATIC,
  276, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_320_out_0_output_array, NULL)

/* Tensor #277 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_320_out_0_scratch0, AI_STATIC,
  277, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_320_out_0_scratch0_array, NULL)

/* Tensor #278 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_320_out_0_weights, AI_STATIC,
  278, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_320_out_0_weights_array, NULL)

/* Tensor #279 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_325_out_0_bias, AI_STATIC,
  279, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_325_out_0_bias_array, NULL)

/* Tensor #280 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_325_out_0_output, AI_STATIC,
  280, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_325_out_0_output_array, NULL)

/* Tensor #281 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_325_out_0_weights, AI_STATIC,
  281, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_325_out_0_weights_array, NULL)

/* Tensor #282 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_328_out_0_bias, AI_STATIC,
  282, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_328_out_0_bias_array, NULL)

/* Tensor #283 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_328_out_0_output, AI_STATIC,
  283, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_328_out_0_output_array, NULL)

/* Tensor #284 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_328_out_0_scratch0, AI_STATIC,
  284, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_328_out_0_scratch0_array, NULL)

/* Tensor #285 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_328_out_0_weights, AI_STATIC,
  285, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_328_out_0_weights_array, NULL)

/* Tensor #286 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_333_out_0_bias, AI_STATIC,
  286, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_333_out_0_bias_array, NULL)

/* Tensor #287 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_333_out_0_output, AI_STATIC,
  287, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_333_out_0_output_array, NULL)

/* Tensor #288 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_333_out_0_weights, AI_STATIC,
  288, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_333_out_0_weights_array, NULL)

/* Tensor #289 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_336_out_0_bias, AI_STATIC,
  289, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_336_out_0_bias_array, NULL)

/* Tensor #290 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_336_out_0_output, AI_STATIC,
  290, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_336_out_0_output_array, NULL)

/* Tensor #291 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_336_out_0_scratch0, AI_STATIC,
  291, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_336_out_0_scratch0_array, NULL)

/* Tensor #292 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_336_out_0_weights, AI_STATIC,
  292, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_336_out_0_weights_array, NULL)

/* Tensor #293 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_33_out_0_bias, AI_STATIC,
  293, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_33_out_0_bias_array, NULL)

/* Tensor #294 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_33_out_0_output, AI_STATIC,
  294, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Conv2D_33_out_0_output_array, NULL)

/* Tensor #295 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_33_out_0_scratch0, AI_STATIC,
  295, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &Conv2D_33_out_0_scratch0_array, NULL)

/* Tensor #296 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_33_out_0_weights, AI_STATIC,
  296, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 144), AI_STRIDE_INIT(4, 4, 96, 13824, 13824),
  1, &Conv2D_33_out_0_weights_array, NULL)

/* Tensor #297 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_341_out_0_bias, AI_STATIC,
  297, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_341_out_0_bias_array, NULL)

/* Tensor #298 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_341_out_0_output, AI_STATIC,
  298, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_341_out_0_output_array, NULL)

/* Tensor #299 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_341_out_0_weights, AI_STATIC,
  299, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_341_out_0_weights_array, NULL)

/* Tensor #300 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_344_out_0_bias, AI_STATIC,
  300, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_344_out_0_bias_array, NULL)

/* Tensor #301 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_344_out_0_output, AI_STATIC,
  301, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_344_out_0_output_array, NULL)

/* Tensor #302 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_344_out_0_scratch0, AI_STATIC,
  302, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_344_out_0_scratch0_array, NULL)

/* Tensor #303 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_344_out_0_weights, AI_STATIC,
  303, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_344_out_0_weights_array, NULL)

/* Tensor #304 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_349_out_0_bias, AI_STATIC,
  304, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_349_out_0_bias_array, NULL)

/* Tensor #305 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_349_out_0_output, AI_STATIC,
  305, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_349_out_0_output_array, NULL)

/* Tensor #306 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_349_out_0_weights, AI_STATIC,
  306, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_349_out_0_weights_array, NULL)

/* Tensor #307 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output, AI_STATIC,
  307, 0x1,
  AI_SHAPE_INIT(4, 1, 405, 4, 4), AI_STRIDE_INIT(4, 2, 2, 810, 3240),
  1, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #308 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output0, AI_STATIC,
  308, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 80), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #309 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_bias, AI_STATIC,
  309, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1620, 1620),
  1, &Conv2D_352_out_0_bias_array, NULL)

/* Tensor #310 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_output, AI_STATIC,
  310, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 4, 4), AI_STRIDE_INIT(4, 4, 4, 1620, 6480),
  1, &Conv2D_352_out_0_output_array, NULL)

/* Tensor #311 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_scratch0, AI_STATIC,
  311, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_352_out_0_scratch0_array, NULL)

/* Tensor #312 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_352_out_0_weights, AI_STATIC,
  312, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 405), AI_STRIDE_INIT(4, 4, 512, 207360, 207360),
  1, &Conv2D_352_out_0_weights_array, NULL)

/* Tensor #313 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_359_out_0_bias, AI_STATIC,
  313, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_359_out_0_bias_array, NULL)

/* Tensor #314 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_359_out_0_output, AI_STATIC,
  314, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 4, 4), AI_STRIDE_INIT(4, 4, 4, 512, 2048),
  1, &Conv2D_359_out_0_output_array, NULL)

/* Tensor #315 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_359_out_0_weights, AI_STATIC,
  315, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_359_out_0_weights_array, NULL)

/* Tensor #316 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output, AI_STATIC,
  316, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 4, 4), AI_STRIDE_INIT(4, 2, 2, 40, 160),
  1, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #317 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output0, AI_STATIC,
  317, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 80), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #318 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_bias, AI_STATIC,
  318, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 1, 1), AI_STRIDE_INIT(4, 4, 4, 80, 80),
  1, &Conv2D_362_out_0_bias_array, NULL)

/* Tensor #319 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_output, AI_STATIC,
  319, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 4, 4), AI_STRIDE_INIT(4, 4, 4, 80, 320),
  1, &Conv2D_362_out_0_output_array, NULL)

/* Tensor #320 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_scratch0, AI_STATIC,
  320, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_362_out_0_scratch0_array, NULL)

/* Tensor #321 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_362_out_0_weights, AI_STATIC,
  321, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 20), AI_STRIDE_INIT(4, 4, 512, 10240, 10240),
  1, &Conv2D_362_out_0_weights_array, NULL)

/* Tensor #322 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_369_out_0_bias, AI_STATIC,
  322, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_369_out_0_bias_array, NULL)

/* Tensor #323 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_369_out_0_output, AI_STATIC,
  323, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_369_out_0_output_array, NULL)

/* Tensor #324 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_369_out_0_weights, AI_STATIC,
  324, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_369_out_0_weights_array, NULL)

/* Tensor #325 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_372_out_0_bias, AI_STATIC,
  325, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_372_out_0_bias_array, NULL)

/* Tensor #326 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_372_out_0_output, AI_STATIC,
  326, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_372_out_0_output_array, NULL)

/* Tensor #327 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_372_out_0_scratch0, AI_STATIC,
  327, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_372_out_0_scratch0_array, NULL)

/* Tensor #328 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_372_out_0_weights, AI_STATIC,
  328, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_372_out_0_weights_array, NULL)

/* Tensor #329 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_377_out_0_bias, AI_STATIC,
  329, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_377_out_0_bias_array, NULL)

/* Tensor #330 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_377_out_0_output, AI_STATIC,
  330, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_377_out_0_output_array, NULL)

/* Tensor #331 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_377_out_0_weights, AI_STATIC,
  331, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_377_out_0_weights_array, NULL)

/* Tensor #332 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_380_out_0_bias, AI_STATIC,
  332, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_380_out_0_bias_array, NULL)

/* Tensor #333 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_380_out_0_output, AI_STATIC,
  333, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_380_out_0_output_array, NULL)

/* Tensor #334 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_380_out_0_scratch0, AI_STATIC,
  334, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_380_out_0_scratch0_array, NULL)

/* Tensor #335 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_380_out_0_weights, AI_STATIC,
  335, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_380_out_0_weights_array, NULL)

/* Tensor #336 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_385_out_0_bias, AI_STATIC,
  336, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_385_out_0_bias_array, NULL)

/* Tensor #337 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_385_out_0_output, AI_STATIC,
  337, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_385_out_0_output_array, NULL)

/* Tensor #338 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_385_out_0_weights, AI_STATIC,
  338, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_385_out_0_weights_array, NULL)

/* Tensor #339 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_388_out_0_bias, AI_STATIC,
  339, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_388_out_0_bias_array, NULL)

/* Tensor #340 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_388_out_0_output, AI_STATIC,
  340, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_388_out_0_output_array, NULL)

/* Tensor #341 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_388_out_0_scratch0, AI_STATIC,
  341, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_388_out_0_scratch0_array, NULL)

/* Tensor #342 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_388_out_0_weights, AI_STATIC,
  342, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_388_out_0_weights_array, NULL)

/* Tensor #343 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_38_out_0_bias, AI_STATIC,
  343, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_38_out_0_bias_array, NULL)

/* Tensor #344 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_38_out_0_output, AI_STATIC,
  344, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Conv2D_38_out_0_output_array, NULL)

/* Tensor #345 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_38_out_0_weights, AI_STATIC,
  345, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 144), AI_STRIDE_INIT(4, 1, 144, 144, 144),
  1, &Conv2D_38_out_0_weights_array, NULL)

/* Tensor #346 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_393_out_0_bias, AI_STATIC,
  346, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_393_out_0_bias_array, NULL)

/* Tensor #347 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_393_out_0_output, AI_STATIC,
  347, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_393_out_0_output_array, NULL)

/* Tensor #348 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_393_out_0_weights, AI_STATIC,
  348, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_393_out_0_weights_array, NULL)

/* Tensor #349 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_396_out_0_bias, AI_STATIC,
  349, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_396_out_0_bias_array, NULL)

/* Tensor #350 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_396_out_0_output, AI_STATIC,
  350, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_396_out_0_output_array, NULL)

/* Tensor #351 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_396_out_0_scratch0, AI_STATIC,
  351, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_396_out_0_scratch0_array, NULL)

/* Tensor #352 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_396_out_0_weights, AI_STATIC,
  352, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_396_out_0_weights_array, NULL)

/* Tensor #353 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_401_out_0_bias, AI_STATIC,
  353, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_401_out_0_bias_array, NULL)

/* Tensor #354 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_401_out_0_output, AI_STATIC,
  354, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_401_out_0_output_array, NULL)

/* Tensor #355 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_401_out_0_weights, AI_STATIC,
  355, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_401_out_0_weights_array, NULL)

/* Tensor #356 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_404_out_0_bias, AI_STATIC,
  356, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_404_out_0_bias_array, NULL)

/* Tensor #357 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_404_out_0_output, AI_STATIC,
  357, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_404_out_0_output_array, NULL)

/* Tensor #358 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_404_out_0_scratch0, AI_STATIC,
  358, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_404_out_0_scratch0_array, NULL)

/* Tensor #359 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_404_out_0_weights, AI_STATIC,
  359, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_404_out_0_weights_array, NULL)

/* Tensor #360 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_409_out_0_bias, AI_STATIC,
  360, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_409_out_0_bias_array, NULL)

/* Tensor #361 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_409_out_0_output, AI_STATIC,
  361, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_409_out_0_output_array, NULL)

/* Tensor #362 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_409_out_0_weights, AI_STATIC,
  362, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_409_out_0_weights_array, NULL)

/* Tensor #363 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output, AI_STATIC,
  363, 0x1,
  AI_SHAPE_INIT(4, 1, 405, 2, 2), AI_STRIDE_INIT(4, 2, 2, 810, 1620),
  1, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #364 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output0, AI_STATIC,
  364, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 20), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #365 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_bias, AI_STATIC,
  365, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1620, 1620),
  1, &Conv2D_412_out_0_bias_array, NULL)

/* Tensor #366 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_output, AI_STATIC,
  366, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 2, 2), AI_STRIDE_INIT(4, 4, 4, 1620, 3240),
  1, &Conv2D_412_out_0_output_array, NULL)

/* Tensor #367 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_scratch0, AI_STATIC,
  367, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_412_out_0_scratch0_array, NULL)

/* Tensor #368 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_412_out_0_weights, AI_STATIC,
  368, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 405), AI_STRIDE_INIT(4, 4, 512, 207360, 207360),
  1, &Conv2D_412_out_0_weights_array, NULL)

/* Tensor #369 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_419_out_0_bias, AI_STATIC,
  369, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_419_out_0_bias_array, NULL)

/* Tensor #370 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_419_out_0_output, AI_STATIC,
  370, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 2, 2), AI_STRIDE_INIT(4, 4, 4, 512, 1024),
  1, &Conv2D_419_out_0_output_array, NULL)

/* Tensor #371 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_419_out_0_weights, AI_STATIC,
  371, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_419_out_0_weights_array, NULL)

/* Tensor #372 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output, AI_STATIC,
  372, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 2, 2), AI_STRIDE_INIT(4, 2, 2, 40, 80),
  1, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #373 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output0, AI_STATIC,
  373, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 20), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #374 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_bias, AI_STATIC,
  374, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 1, 1), AI_STRIDE_INIT(4, 4, 4, 80, 80),
  1, &Conv2D_422_out_0_bias_array, NULL)

/* Tensor #375 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_output, AI_STATIC,
  375, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 2, 2), AI_STRIDE_INIT(4, 4, 4, 80, 160),
  1, &Conv2D_422_out_0_output_array, NULL)

/* Tensor #376 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_scratch0, AI_STATIC,
  376, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_422_out_0_scratch0_array, NULL)

/* Tensor #377 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_422_out_0_weights, AI_STATIC,
  377, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 20), AI_STRIDE_INIT(4, 4, 512, 10240, 10240),
  1, &Conv2D_422_out_0_weights_array, NULL)

/* Tensor #378 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_42_out_0_bias, AI_STATIC,
  378, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &Conv2D_42_out_0_bias_array, NULL)

/* Tensor #379 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_42_out_0_output, AI_STATIC,
  379, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 64, 64), AI_STRIDE_INIT(4, 4, 4, 96, 6144),
  1, &Conv2D_42_out_0_output_array, NULL)

/* Tensor #380 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_42_out_0_scratch0, AI_STATIC,
  380, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_42_out_0_scratch0_array, NULL)

/* Tensor #381 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_42_out_0_weights, AI_STATIC,
  381, 0x0,
  AI_SHAPE_INIT(4, 144, 1, 1, 24), AI_STRIDE_INIT(4, 4, 576, 13824, 13824),
  1, &Conv2D_42_out_0_weights_array, NULL)

/* Tensor #382 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_433_out_0_bias, AI_STATIC,
  382, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_433_out_0_bias_array, NULL)

/* Tensor #383 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_433_out_0_output, AI_STATIC,
  383, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_433_out_0_output_array, NULL)

/* Tensor #384 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_433_out_0_weights, AI_STATIC,
  384, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_433_out_0_weights_array, NULL)

/* Tensor #385 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_436_out_0_bias, AI_STATIC,
  385, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_436_out_0_bias_array, NULL)

/* Tensor #386 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_436_out_0_output, AI_STATIC,
  386, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_436_out_0_output_array, NULL)

/* Tensor #387 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_436_out_0_scratch0, AI_STATIC,
  387, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_436_out_0_scratch0_array, NULL)

/* Tensor #388 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_436_out_0_weights, AI_STATIC,
  388, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_436_out_0_weights_array, NULL)

/* Tensor #389 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_441_out_0_bias, AI_STATIC,
  389, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_441_out_0_bias_array, NULL)

/* Tensor #390 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_441_out_0_output, AI_STATIC,
  390, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_441_out_0_output_array, NULL)

/* Tensor #391 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_441_out_0_weights, AI_STATIC,
  391, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_441_out_0_weights_array, NULL)

/* Tensor #392 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_444_out_0_bias, AI_STATIC,
  392, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_444_out_0_bias_array, NULL)

/* Tensor #393 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_444_out_0_output, AI_STATIC,
  393, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_444_out_0_output_array, NULL)

/* Tensor #394 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_444_out_0_scratch0, AI_STATIC,
  394, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_444_out_0_scratch0_array, NULL)

/* Tensor #395 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_444_out_0_weights, AI_STATIC,
  395, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_444_out_0_weights_array, NULL)

/* Tensor #396 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_449_out_0_bias, AI_STATIC,
  396, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_449_out_0_bias_array, NULL)

/* Tensor #397 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_449_out_0_output, AI_STATIC,
  397, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_449_out_0_output_array, NULL)

/* Tensor #398 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_449_out_0_weights, AI_STATIC,
  398, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_449_out_0_weights_array, NULL)

/* Tensor #399 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_452_out_0_bias, AI_STATIC,
  399, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_452_out_0_bias_array, NULL)

/* Tensor #400 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_452_out_0_output, AI_STATIC,
  400, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_452_out_0_output_array, NULL)

/* Tensor #401 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_452_out_0_scratch0, AI_STATIC,
  401, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_452_out_0_scratch0_array, NULL)

/* Tensor #402 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_452_out_0_weights, AI_STATIC,
  402, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_452_out_0_weights_array, NULL)

/* Tensor #403 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_457_out_0_bias, AI_STATIC,
  403, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_457_out_0_bias_array, NULL)

/* Tensor #404 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_457_out_0_output, AI_STATIC,
  404, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_457_out_0_output_array, NULL)

/* Tensor #405 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_457_out_0_weights, AI_STATIC,
  405, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_457_out_0_weights_array, NULL)

/* Tensor #406 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_460_out_0_bias, AI_STATIC,
  406, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_460_out_0_bias_array, NULL)

/* Tensor #407 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_460_out_0_output, AI_STATIC,
  407, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_460_out_0_output_array, NULL)

/* Tensor #408 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_460_out_0_scratch0, AI_STATIC,
  408, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_460_out_0_scratch0_array, NULL)

/* Tensor #409 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_460_out_0_weights, AI_STATIC,
  409, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_460_out_0_weights_array, NULL)

/* Tensor #410 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_465_out_0_bias, AI_STATIC,
  410, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_465_out_0_bias_array, NULL)

/* Tensor #411 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_465_out_0_output, AI_STATIC,
  411, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_465_out_0_output_array, NULL)

/* Tensor #412 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_465_out_0_weights, AI_STATIC,
  412, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_465_out_0_weights_array, NULL)

/* Tensor #413 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_468_out_0_bias, AI_STATIC,
  413, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_468_out_0_bias_array, NULL)

/* Tensor #414 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_468_out_0_output, AI_STATIC,
  414, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_468_out_0_output_array, NULL)

/* Tensor #415 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_468_out_0_scratch0, AI_STATIC,
  415, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_468_out_0_scratch0_array, NULL)

/* Tensor #416 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_468_out_0_weights, AI_STATIC,
  416, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_468_out_0_weights_array, NULL)

/* Tensor #417 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_473_out_0_bias, AI_STATIC,
  417, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_473_out_0_bias_array, NULL)

/* Tensor #418 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_473_out_0_output, AI_STATIC,
  418, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_473_out_0_output_array, NULL)

/* Tensor #419 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_473_out_0_weights, AI_STATIC,
  419, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_473_out_0_weights_array, NULL)

/* Tensor #420 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output, AI_STATIC,
  420, 0x1,
  AI_SHAPE_INIT(4, 1, 405, 16, 16), AI_STRIDE_INIT(4, 2, 2, 810, 12960),
  1, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #421 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output0, AI_STATIC,
  421, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 1280), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #422 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_bias, AI_STATIC,
  422, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1620, 1620),
  1, &Conv2D_476_out_0_bias_array, NULL)

/* Tensor #423 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_output, AI_STATIC,
  423, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 16, 16), AI_STRIDE_INIT(4, 4, 4, 1620, 25920),
  1, &Conv2D_476_out_0_output_array, NULL)

/* Tensor #424 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_scratch0, AI_STATIC,
  424, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_476_out_0_scratch0_array, NULL)

/* Tensor #425 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_476_out_0_weights, AI_STATIC,
  425, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 405), AI_STRIDE_INIT(4, 4, 512, 207360, 207360),
  1, &Conv2D_476_out_0_weights_array, NULL)

/* Tensor #426 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_483_out_0_bias, AI_STATIC,
  426, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_483_out_0_bias_array, NULL)

/* Tensor #427 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_483_out_0_output, AI_STATIC,
  427, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Conv2D_483_out_0_output_array, NULL)

/* Tensor #428 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_483_out_0_weights, AI_STATIC,
  428, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_483_out_0_weights_array, NULL)

/* Tensor #429 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output, AI_STATIC,
  429, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 16, 16), AI_STRIDE_INIT(4, 2, 2, 40, 640),
  1, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #430 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output0, AI_STATIC,
  430, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 1280), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #431 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_bias, AI_STATIC,
  431, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 1, 1), AI_STRIDE_INIT(4, 4, 4, 80, 80),
  1, &Conv2D_486_out_0_bias_array, NULL)

/* Tensor #432 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_output, AI_STATIC,
  432, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 16, 16), AI_STRIDE_INIT(4, 4, 4, 80, 1280),
  1, &Conv2D_486_out_0_output_array, NULL)

/* Tensor #433 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_scratch0, AI_STATIC,
  433, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_486_out_0_scratch0_array, NULL)

/* Tensor #434 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_486_out_0_weights, AI_STATIC,
  434, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 20), AI_STRIDE_INIT(4, 4, 512, 10240, 10240),
  1, &Conv2D_486_out_0_weights_array, NULL)

/* Tensor #435 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_48_out_0_bias, AI_STATIC,
  435, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_48_out_0_bias_array, NULL)

/* Tensor #436 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_48_out_0_output, AI_STATIC,
  436, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 64, 64), AI_STRIDE_INIT(4, 4, 4, 576, 36864),
  1, &Conv2D_48_out_0_output_array, NULL)

/* Tensor #437 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_48_out_0_scratch0, AI_STATIC,
  437, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &Conv2D_48_out_0_scratch0_array, NULL)

/* Tensor #438 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_48_out_0_weights, AI_STATIC,
  438, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 144), AI_STRIDE_INIT(4, 4, 96, 13824, 13824),
  1, &Conv2D_48_out_0_weights_array, NULL)

/* Tensor #439 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_497_out_0_bias, AI_STATIC,
  439, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_497_out_0_bias_array, NULL)

/* Tensor #440 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_497_out_0_output, AI_STATIC,
  440, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_497_out_0_output_array, NULL)

/* Tensor #441 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_497_out_0_weights, AI_STATIC,
  441, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_497_out_0_weights_array, NULL)

/* Tensor #442 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_500_out_0_bias, AI_STATIC,
  442, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_500_out_0_bias_array, NULL)

/* Tensor #443 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_500_out_0_output, AI_STATIC,
  443, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_500_out_0_output_array, NULL)

/* Tensor #444 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_500_out_0_scratch0, AI_STATIC,
  444, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_500_out_0_scratch0_array, NULL)

/* Tensor #445 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_500_out_0_weights, AI_STATIC,
  445, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_500_out_0_weights_array, NULL)

/* Tensor #446 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_505_out_0_bias, AI_STATIC,
  446, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_505_out_0_bias_array, NULL)

/* Tensor #447 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_505_out_0_output, AI_STATIC,
  447, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_505_out_0_output_array, NULL)

/* Tensor #448 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_505_out_0_weights, AI_STATIC,
  448, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_505_out_0_weights_array, NULL)

/* Tensor #449 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_508_out_0_bias, AI_STATIC,
  449, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_508_out_0_bias_array, NULL)

/* Tensor #450 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_508_out_0_output, AI_STATIC,
  450, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_508_out_0_output_array, NULL)

/* Tensor #451 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_508_out_0_scratch0, AI_STATIC,
  451, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_508_out_0_scratch0_array, NULL)

/* Tensor #452 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_508_out_0_weights, AI_STATIC,
  452, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_508_out_0_weights_array, NULL)

/* Tensor #453 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_513_out_0_bias, AI_STATIC,
  453, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_513_out_0_bias_array, NULL)

/* Tensor #454 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_513_out_0_output, AI_STATIC,
  454, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_513_out_0_output_array, NULL)

/* Tensor #455 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_513_out_0_weights, AI_STATIC,
  455, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_513_out_0_weights_array, NULL)

/* Tensor #456 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_516_out_0_bias, AI_STATIC,
  456, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_516_out_0_bias_array, NULL)

/* Tensor #457 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_516_out_0_output, AI_STATIC,
  457, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_516_out_0_output_array, NULL)

/* Tensor #458 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_516_out_0_scratch0, AI_STATIC,
  458, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_516_out_0_scratch0_array, NULL)

/* Tensor #459 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_516_out_0_weights, AI_STATIC,
  459, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_516_out_0_weights_array, NULL)

/* Tensor #460 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_521_out_0_bias, AI_STATIC,
  460, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_521_out_0_bias_array, NULL)

/* Tensor #461 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_521_out_0_output, AI_STATIC,
  461, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_521_out_0_output_array, NULL)

/* Tensor #462 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_521_out_0_weights, AI_STATIC,
  462, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_521_out_0_weights_array, NULL)

/* Tensor #463 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_524_out_0_bias, AI_STATIC,
  463, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_524_out_0_bias_array, NULL)

/* Tensor #464 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_524_out_0_output, AI_STATIC,
  464, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_524_out_0_output_array, NULL)

/* Tensor #465 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_524_out_0_scratch0, AI_STATIC,
  465, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_524_out_0_scratch0_array, NULL)

/* Tensor #466 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_524_out_0_weights, AI_STATIC,
  466, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_524_out_0_weights_array, NULL)

/* Tensor #467 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_529_out_0_bias, AI_STATIC,
  467, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_529_out_0_bias_array, NULL)

/* Tensor #468 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_529_out_0_output, AI_STATIC,
  468, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_529_out_0_output_array, NULL)

/* Tensor #469 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_529_out_0_weights, AI_STATIC,
  469, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_529_out_0_weights_array, NULL)

/* Tensor #470 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_532_out_0_bias, AI_STATIC,
  470, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_532_out_0_bias_array, NULL)

/* Tensor #471 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_532_out_0_output, AI_STATIC,
  471, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_532_out_0_output_array, NULL)

/* Tensor #472 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_532_out_0_scratch0, AI_STATIC,
  472, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_532_out_0_scratch0_array, NULL)

/* Tensor #473 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_532_out_0_weights, AI_STATIC,
  473, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 128), AI_STRIDE_INIT(4, 4, 512, 65536, 65536),
  1, &Conv2D_532_out_0_weights_array, NULL)

/* Tensor #474 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_537_out_0_bias, AI_STATIC,
  474, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_537_out_0_bias_array, NULL)

/* Tensor #475 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_537_out_0_output, AI_STATIC,
  475, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_537_out_0_output_array, NULL)

/* Tensor #476 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_537_out_0_weights, AI_STATIC,
  476, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_537_out_0_weights_array, NULL)

/* Tensor #477 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_53_out_0_bias, AI_STATIC,
  477, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_53_out_0_bias_array, NULL)

/* Tensor #478 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_53_out_0_output, AI_STATIC,
  478, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 32, 32), AI_STRIDE_INIT(4, 4, 4, 576, 18432),
  1, &Conv2D_53_out_0_output_array, NULL)

/* Tensor #479 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_53_out_0_weights, AI_STATIC,
  479, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 144), AI_STRIDE_INIT(4, 1, 144, 144, 144),
  1, &Conv2D_53_out_0_weights_array, NULL)

/* Tensor #480 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output, AI_STATIC,
  480, 0x1,
  AI_SHAPE_INIT(4, 1, 405, 32, 32), AI_STRIDE_INIT(4, 2, 2, 810, 25920),
  1, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #481 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output0, AI_STATIC,
  481, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 5120), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #482 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_bias, AI_STATIC,
  482, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 1, 1), AI_STRIDE_INIT(4, 4, 4, 1620, 1620),
  1, &Conv2D_540_out_0_bias_array, NULL)

/* Tensor #483 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_output, AI_STATIC,
  483, 0x0,
  AI_SHAPE_INIT(4, 1, 405, 32, 32), AI_STRIDE_INIT(4, 4, 4, 1620, 51840),
  1, &Conv2D_540_out_0_output_array, NULL)

/* Tensor #484 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_scratch0, AI_STATIC,
  484, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_540_out_0_scratch0_array, NULL)

/* Tensor #485 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_540_out_0_weights, AI_STATIC,
  485, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 405), AI_STRIDE_INIT(4, 4, 512, 207360, 207360),
  1, &Conv2D_540_out_0_weights_array, NULL)

/* Tensor #486 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_552_out_0_bias, AI_STATIC,
  486, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_552_out_0_bias_array, NULL)

/* Tensor #487 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_552_out_0_output, AI_STATIC,
  487, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_552_out_0_output_array, NULL)

/* Tensor #488 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_552_out_0_weights, AI_STATIC,
  488, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 128), AI_STRIDE_INIT(4, 1, 128, 128, 128),
  1, &Conv2D_552_out_0_weights_array, NULL)

/* Tensor #489 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output, AI_STATIC,
  489, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 32, 32), AI_STRIDE_INIT(4, 2, 2, 40, 1280),
  1, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #490 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output0, AI_STATIC,
  490, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 5120), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array_intq)

/* Tensor #491 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_bias, AI_STATIC,
  491, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 1, 1), AI_STRIDE_INIT(4, 4, 4, 80, 80),
  1, &Conv2D_555_out_0_bias_array, NULL)

/* Tensor #492 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_output, AI_STATIC,
  492, 0x0,
  AI_SHAPE_INIT(4, 1, 20, 32, 32), AI_STRIDE_INIT(4, 4, 4, 80, 2560),
  1, &Conv2D_555_out_0_output_array, NULL)

/* Tensor #493 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_scratch0, AI_STATIC,
  493, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_555_out_0_scratch0_array, NULL)

/* Tensor #494 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_555_out_0_weights, AI_STATIC,
  494, 0x0,
  AI_SHAPE_INIT(4, 128, 1, 1, 20), AI_STRIDE_INIT(4, 4, 512, 10240, 10240),
  1, &Conv2D_555_out_0_weights_array, NULL)

/* Tensor #495 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_57_out_0_bias, AI_STATIC,
  495, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_57_out_0_bias_array, NULL)

/* Tensor #496 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_57_out_0_output, AI_STATIC,
  496, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 32, 32), AI_STRIDE_INIT(4, 4, 4, 128, 4096),
  1, &Conv2D_57_out_0_output_array, NULL)

/* Tensor #497 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_57_out_0_scratch0, AI_STATIC,
  497, 0x0,
  AI_SHAPE_INIT(4, 1, 144, 1, 1), AI_STRIDE_INIT(4, 4, 4, 576, 576),
  1, &Conv2D_57_out_0_scratch0_array, NULL)

/* Tensor #498 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_57_out_0_weights, AI_STATIC,
  498, 0x0,
  AI_SHAPE_INIT(4, 144, 1, 1, 32), AI_STRIDE_INIT(4, 4, 576, 18432, 18432),
  1, &Conv2D_57_out_0_weights_array, NULL)

/* Tensor #499 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_60_out_0_bias, AI_STATIC,
  499, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_60_out_0_bias_array, NULL)

/* Tensor #500 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_60_out_0_output, AI_STATIC,
  500, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Conv2D_60_out_0_output_array, NULL)

/* Tensor #501 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_60_out_0_scratch0, AI_STATIC,
  501, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_60_out_0_scratch0_array, NULL)

/* Tensor #502 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_60_out_0_weights, AI_STATIC,
  502, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 192), AI_STRIDE_INIT(4, 4, 128, 24576, 24576),
  1, &Conv2D_60_out_0_weights_array, NULL)

/* Tensor #503 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_65_out_0_bias, AI_STATIC,
  503, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_65_out_0_bias_array, NULL)

/* Tensor #504 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_65_out_0_output, AI_STATIC,
  504, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Conv2D_65_out_0_output_array, NULL)

/* Tensor #505 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_65_out_0_weights, AI_STATIC,
  505, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 192), AI_STRIDE_INIT(4, 1, 192, 192, 192),
  1, &Conv2D_65_out_0_weights_array, NULL)

/* Tensor #506 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_69_out_0_bias, AI_STATIC,
  506, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_69_out_0_bias_array, NULL)

/* Tensor #507 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_69_out_0_output, AI_STATIC,
  507, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 32, 32), AI_STRIDE_INIT(4, 4, 4, 128, 4096),
  1, &Conv2D_69_out_0_output_array, NULL)

/* Tensor #508 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_69_out_0_scratch0, AI_STATIC,
  508, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_69_out_0_scratch0_array, NULL)

/* Tensor #509 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_69_out_0_weights, AI_STATIC,
  509, 0x0,
  AI_SHAPE_INIT(4, 192, 1, 1, 32), AI_STRIDE_INIT(4, 4, 768, 24576, 24576),
  1, &Conv2D_69_out_0_weights_array, NULL)

/* Tensor #510 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_75_out_0_bias, AI_STATIC,
  510, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_75_out_0_bias_array, NULL)

/* Tensor #511 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_75_out_0_output, AI_STATIC,
  511, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Conv2D_75_out_0_output_array, NULL)

/* Tensor #512 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_75_out_0_scratch0, AI_STATIC,
  512, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_75_out_0_scratch0_array, NULL)

/* Tensor #513 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_75_out_0_weights, AI_STATIC,
  513, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 192), AI_STRIDE_INIT(4, 4, 128, 24576, 24576),
  1, &Conv2D_75_out_0_weights_array, NULL)

/* Tensor #514 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_80_out_0_bias, AI_STATIC,
  514, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_80_out_0_bias_array, NULL)

/* Tensor #515 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_80_out_0_output, AI_STATIC,
  515, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Conv2D_80_out_0_output_array, NULL)

/* Tensor #516 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_80_out_0_weights, AI_STATIC,
  516, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 192), AI_STRIDE_INIT(4, 1, 192, 192, 192),
  1, &Conv2D_80_out_0_weights_array, NULL)

/* Tensor #517 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_84_out_0_bias, AI_STATIC,
  517, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_84_out_0_bias_array, NULL)

/* Tensor #518 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_84_out_0_output, AI_STATIC,
  518, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 32, 32), AI_STRIDE_INIT(4, 4, 4, 128, 4096),
  1, &Conv2D_84_out_0_output_array, NULL)

/* Tensor #519 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_84_out_0_scratch0, AI_STATIC,
  519, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_84_out_0_scratch0_array, NULL)

/* Tensor #520 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_84_out_0_weights, AI_STATIC,
  520, 0x0,
  AI_SHAPE_INIT(4, 192, 1, 1, 32), AI_STRIDE_INIT(4, 4, 768, 24576, 24576),
  1, &Conv2D_84_out_0_weights_array, NULL)

/* Tensor #521 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_90_out_0_bias, AI_STATIC,
  521, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 1, 1), AI_STRIDE_INIT(4, 4, 4, 512, 512),
  1, &Conv2D_90_out_0_bias_array, NULL)

/* Tensor #522 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_90_out_0_output, AI_STATIC,
  522, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Conv2D_90_out_0_output_array, NULL)

/* Tensor #523 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_90_out_0_scratch0, AI_STATIC,
  523, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_90_out_0_scratch0_array, NULL)

/* Tensor #524 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_90_out_0_weights, AI_STATIC,
  524, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 128), AI_STRIDE_INIT(4, 4, 128, 16384, 16384),
  1, &Conv2D_90_out_0_weights_array, NULL)

/* Tensor #525 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_93_out_0_bias, AI_STATIC,
  525, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_93_out_0_bias_array, NULL)

/* Tensor #526 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_93_out_0_output, AI_STATIC,
  526, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 32, 32), AI_STRIDE_INIT(4, 4, 4, 768, 24576),
  1, &Conv2D_93_out_0_output_array, NULL)

/* Tensor #527 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_93_out_0_scratch0, AI_STATIC,
  527, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_93_out_0_scratch0_array, NULL)

/* Tensor #528 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_93_out_0_weights, AI_STATIC,
  528, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 192), AI_STRIDE_INIT(4, 4, 128, 24576, 24576),
  1, &Conv2D_93_out_0_weights_array, NULL)

/* Tensor #529 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_98_out_0_bias, AI_STATIC,
  529, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 1, 1), AI_STRIDE_INIT(4, 4, 4, 768, 768),
  1, &Conv2D_98_out_0_bias_array, NULL)

/* Tensor #530 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_98_out_0_output, AI_STATIC,
  530, 0x0,
  AI_SHAPE_INIT(4, 1, 192, 16, 16), AI_STRIDE_INIT(4, 4, 4, 768, 12288),
  1, &Conv2D_98_out_0_output_array, NULL)

/* Tensor #531 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_98_out_0_weights, AI_STATIC,
  531, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 192), AI_STRIDE_INIT(4, 1, 192, 192, 192),
  1, &Conv2D_98_out_0_weights_array, NULL)

/* Tensor #532 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_9_out_0_bias, AI_STATIC,
  532, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &Conv2D_9_out_0_bias_array, NULL)

/* Tensor #533 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_9_out_0_output, AI_STATIC,
  533, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 128, 128), AI_STRIDE_INIT(4, 4, 4, 128, 16384),
  1, &Conv2D_9_out_0_output_array, NULL)

/* Tensor #534 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_9_out_0_scratch0, AI_STATIC,
  534, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 3), AI_STRIDE_INIT(4, 4, 4, 12, 36),
  1, &Conv2D_9_out_0_scratch0_array, NULL)

/* Tensor #535 */
AI_TENSOR_OBJ_DECLARE(
  Conv2D_9_out_0_weights, AI_STATIC,
  535, 0x0,
  AI_SHAPE_INIT(4, 3, 3, 3, 32), AI_STRIDE_INIT(4, 4, 12, 384, 1152),
  1, &Conv2D_9_out_0_weights_array, NULL)

/* Tensor #536 */
AI_TENSOR_OBJ_DECLARE(
  Identity_1_out_0_const, AI_STATIC,
  536, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 4, 6820), AI_STRIDE_INIT(4, 4, 4, 4, 16),
  1, &Identity_1_out_0_const_array, NULL)

/* Tensor #537 */
AI_TENSOR_OBJ_DECLARE(
  Identity_1_out_0_const_to_output_copy_output, AI_STATIC,
  537, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 4, 6820), AI_STRIDE_INIT(4, 4, 4, 4, 16),
  1, &Identity_1_out_0_const_to_output_copy_output_array, NULL)

/* Tensor #538 */
AI_TENSOR_OBJ_DECLARE(
  Input_2_out_0_Transpose_0_0_input_mul_conversion_output, AI_STATIC,
  538, 0x0,
  AI_SHAPE_INIT(4, 1, 256, 3, 256), AI_STRIDE_INIT(4, 4, 4, 1024, 3072),
  1, &Input_2_out_0_Transpose_0_0_input_mul_conversion_output_array, NULL)

/* Tensor #539 */
AI_TENSOR_OBJ_DECLARE(
  Input_2_out_0_Transpose_output, AI_STATIC,
  539, 0x1,
  AI_SHAPE_INIT(4, 1, 256, 3, 256), AI_STRIDE_INIT(4, 2, 2, 512, 1536),
  1, &Input_2_out_0_Transpose_output_array, &Input_2_out_0_Transpose_output_array_intq)

/* Tensor #540 */
AI_TENSOR_OBJ_DECLARE(
  Input_2_out_0_output, AI_STATIC,
  540, 0x1,
  AI_SHAPE_INIT(4, 1, 3, 256, 256), AI_STRIDE_INIT(4, 2, 2, 6, 1536),
  1, &Input_2_out_0_output_array, &Input_2_out_0_output_array_intq)

/* Tensor #541 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_296_out_0_to_chfirst_output, AI_STATIC,
  541, 0x1,
  AI_SHAPE_INIT(4, 1, 320, 1, 81), AI_STRIDE_INIT(4, 2, 2, 640, 640),
  1, &Reshape_296_out_0_to_chfirst_output_array, &Reshape_296_out_0_to_chfirst_output_array_intq)

/* Tensor #542 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_306_out_0_to_chfirst_output, AI_STATIC,
  542, 0x1,
  AI_SHAPE_INIT(4, 1, 320, 1, 4), AI_STRIDE_INIT(4, 2, 2, 640, 640),
  1, &Reshape_306_out_0_to_chfirst_output_array, &Reshape_306_out_0_to_chfirst_output_array_intq)

/* Tensor #543 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_356_out_0_to_chfirst_output, AI_STATIC,
  543, 0x1,
  AI_SHAPE_INIT(4, 1, 80, 1, 81), AI_STRIDE_INIT(4, 2, 2, 160, 160),
  1, &Reshape_356_out_0_to_chfirst_output_array, &Reshape_356_out_0_to_chfirst_output_array_intq)

/* Tensor #544 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_366_out_0_to_chfirst_output, AI_STATIC,
  544, 0x1,
  AI_SHAPE_INIT(4, 1, 80, 1, 4), AI_STRIDE_INIT(4, 2, 2, 160, 160),
  1, &Reshape_366_out_0_to_chfirst_output_array, &Reshape_366_out_0_to_chfirst_output_array_intq)

/* Tensor #545 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_416_out_0_to_chfirst_output, AI_STATIC,
  545, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 1, 81), AI_STRIDE_INIT(4, 2, 2, 40, 40),
  1, &Reshape_416_out_0_to_chfirst_output_array, &Reshape_416_out_0_to_chfirst_output_array_intq)

/* Tensor #546 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_426_out_0_to_chfirst_output, AI_STATIC,
  546, 0x1,
  AI_SHAPE_INIT(4, 1, 20, 1, 4), AI_STRIDE_INIT(4, 2, 2, 40, 40),
  1, &Reshape_426_out_0_to_chfirst_output_array, &Reshape_426_out_0_to_chfirst_output_array_intq)

/* Tensor #547 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_480_out_0_to_chfirst_output, AI_STATIC,
  547, 0x1,
  AI_SHAPE_INIT(4, 1, 1280, 1, 81), AI_STRIDE_INIT(4, 2, 2, 2560, 2560),
  1, &Reshape_480_out_0_to_chfirst_output_array, &Reshape_480_out_0_to_chfirst_output_array_intq)

/* Tensor #548 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_490_out_0_to_chfirst_output, AI_STATIC,
  548, 0x1,
  AI_SHAPE_INIT(4, 1, 1280, 1, 4), AI_STRIDE_INIT(4, 2, 2, 2560, 2560),
  1, &Reshape_490_out_0_to_chfirst_output_array, &Reshape_490_out_0_to_chfirst_output_array_intq)

/* Tensor #549 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_544_out_0_to_chfirst_output, AI_STATIC,
  549, 0x1,
  AI_SHAPE_INIT(4, 1, 5120, 1, 81), AI_STRIDE_INIT(4, 2, 2, 10240, 10240),
  1, &Reshape_544_out_0_to_chfirst_output_array, &Reshape_544_out_0_to_chfirst_output_array_intq)

/* Tensor #550 */
AI_TENSOR_OBJ_DECLARE(
  Reshape_559_out_0_to_chfirst_output, AI_STATIC,
  550, 0x1,
  AI_SHAPE_INIT(4, 1, 5120, 1, 4), AI_STRIDE_INIT(4, 2, 2, 10240, 10240),
  1, &Reshape_559_out_0_to_chfirst_output_array, &Reshape_559_out_0_to_chfirst_output_array_intq)

/* Tensor #551 */
AI_TENSOR_OBJ_DECLARE(
  Resize_428_out_0_0_1_Add_429_out_0_conversion_output, AI_STATIC,
  551, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 4, 4, 512, 8192),
  1, &Resize_428_out_0_0_1_Add_429_out_0_conversion_output_array, NULL)

/* Tensor #552 */
AI_TENSOR_OBJ_DECLARE(
  Resize_428_out_0_output, AI_STATIC,
  552, 0x1,
  AI_SHAPE_INIT(4, 1, 128, 16, 16), AI_STRIDE_INIT(4, 2, 2, 256, 4096),
  1, &Resize_428_out_0_output_array, &Resize_428_out_0_output_array_intq)

/* Tensor #553 */
AI_TENSOR_OBJ_DECLARE(
  Resize_492_out_0_0_1_Add_493_out_0_conversion_output, AI_STATIC,
  553, 0x0,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 4, 4, 512, 16384),
  1, &Resize_492_out_0_0_1_Add_493_out_0_conversion_output_array, NULL)

/* Tensor #554 */
AI_TENSOR_OBJ_DECLARE(
  Resize_492_out_0_output, AI_STATIC,
  554, 0x1,
  AI_SHAPE_INIT(4, 1, 128, 32, 32), AI_STRIDE_INIT(4, 2, 2, 256, 8192),
  1, &Resize_492_out_0_output_array, &Resize_492_out_0_output_array_intq)

/* Tensor #555 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output, AI_STATIC,
  555, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 256, 256), AI_STRIDE_INIT(4, 4, 4, 12, 3072),
  1, &Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output_array, NULL)

/* Tensor #556 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_3_out_0_output, AI_STATIC,
  556, 0x1,
  AI_SHAPE_INIT(4, 1, 3, 256, 256), AI_STRIDE_INIT(4, 2, 2, 6, 1536),
  1, &Transpose_3_out_0_output_array, &Transpose_3_out_0_output_array_intq)

/* Tensor #557 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output, AI_STATIC,
  557, 0x1,
  AI_SHAPE_INIT(4, 1, 81, 1, 6820), AI_STRIDE_INIT(4, 2, 2, 162, 162),
  1, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array_intq)

/* Tensor #558 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output, AI_STATIC,
  558, 0x0,
  AI_SHAPE_INIT(4, 1, 81, 1, 6820), AI_STRIDE_INIT(4, 4, 4, 324, 324),
  1, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output_array, NULL)

/* Tensor #559 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_output, AI_STATIC,
  559, 0x0,
  AI_SHAPE_INIT(4, 1, 6820, 1, 81), AI_STRIDE_INIT(4, 4, 4, 27280, 27280),
  1, &Transpose_550_out_0_QuantizeLinear_Input_output_array, NULL)

/* Tensor #560 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output, AI_STATIC,
  560, 0x1,
  AI_SHAPE_INIT(4, 1, 4, 1, 6820), AI_STRIDE_INIT(4, 2, 2, 8, 8),
  1, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array_intq)

/* Tensor #561 */
AI_TENSOR_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_output, AI_STATIC,
  561, 0x1,
  AI_SHAPE_INIT(4, 1, 6820, 1, 4), AI_STRIDE_INIT(4, 2, 2, 13640, 13640),
  1, &Transpose_564_out_0_QuantizeLinear_Input_output_array, &Transpose_564_out_0_QuantizeLinear_Input_output_array_intq)

/* Tensor #562 */
AI_TENSOR_OBJ_DECLARE(
  input_mul_output, AI_STATIC,
  562, 0x0,
  AI_SHAPE_INIT(4, 1, 256, 3, 256), AI_STRIDE_INIT(4, 4, 4, 1024, 3072),
  1, &input_mul_output_array, NULL)

/* Tensor #563 */
AI_TENSOR_OBJ_DECLARE(
  input_sub_0_0_Transpose_3_out_0_conversion_output, AI_STATIC,
  563, 0x1,
  AI_SHAPE_INIT(4, 1, 256, 3, 256), AI_STRIDE_INIT(4, 2, 2, 512, 1536),
  1, &input_sub_0_0_Transpose_3_out_0_conversion_output_array, &input_sub_0_0_Transpose_3_out_0_conversion_output_array_intq)

/* Tensor #564 */
AI_TENSOR_OBJ_DECLARE(
  input_sub_output, AI_STATIC,
  564, 0x0,
  AI_SHAPE_INIT(4, 1, 256, 3, 256), AI_STRIDE_INIT(4, 4, 4, 1024, 3072),
  1, &input_sub_output_array, NULL)

/* Tensor #565 */
AI_TENSOR_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D, AI_STATIC,
  565, 0x1,
  AI_SHAPE_INIT(4, 1, 1, 1, 1), AI_STRIDE_INIT(4, 1, 1, 1, 1),
  1, &norm_scale_DequantizeLinear_Output_const_4D_array, &norm_scale_DequantizeLinear_Output_const_4D_array_intq)

/* Tensor #566 */
AI_TENSOR_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output, AI_STATIC,
  566, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 1, 1), AI_STRIDE_INIT(4, 4, 4, 4, 4),
  1, &norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output_array, NULL)

/* Tensor #567 */
AI_TENSOR_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D, AI_STATIC,
  567, 0x1,
  AI_SHAPE_INIT(4, 1, 1, 1, 1), AI_STRIDE_INIT(4, 1, 1, 1, 1),
  1, &norm_shift_DequantizeLinear_Output_const_4D_array, &norm_shift_DequantizeLinear_Output_const_4D_array_intq)

/* Tensor #568 */
AI_TENSOR_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output, AI_STATIC,
  568, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 1, 1), AI_STRIDE_INIT(4, 4, 4, 4, 4),
  1, &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output_array, NULL)



/**  Layer declarations section  **********************************************/


AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_564_out_0_QuantizeLinear_Input_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_layer, 1,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_chain,
  NULL, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 5, &Reshape_559_out_0_to_chfirst_output, &Reshape_490_out_0_to_chfirst_output, &Reshape_306_out_0_to_chfirst_output, &Reshape_366_out_0_to_chfirst_output, &Reshape_426_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_564_out_0_QuantizeLinear_Input_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_564_out_0_QuantizeLinear_Input_layer, 908,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &Transpose_564_out_0_QuantizeLinear_Input_chain,
  NULL, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_426_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_426_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_426_out_0_to_chfirst_layer, 426,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_426_out_0_to_chfirst_chain,
  NULL, &Transpose_564_out_0_QuantizeLinear_Input_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_422_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_layer, 422,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_426_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_422_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_419_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_422_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_422_out_0_weights, &Conv2D_422_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_422_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_422_out_0_layer, 422,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_422_out_0_chain,
  NULL, &Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_419_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_407_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_419_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_419_out_0_weights, &Conv2D_419_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_419_out_0_layer, 419,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_419_out_0_chain,
  NULL, &Conv2D_422_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_layer, 1,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_chain,
  NULL, &Conv2D_419_out_0_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_550_out_0_QuantizeLinear_Input_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_layer, 1,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_chain,
  NULL, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_550_out_0_QuantizeLinear_Input_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_550_out_0_QuantizeLinear_Input_layer, 914,
  SM_TYPE, 0x0, NULL,
  sm, forward_sm,
  &Transpose_550_out_0_QuantizeLinear_Input_chain,
  NULL, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_layer, AI_STATIC, 
  .nl_params = NULL, 
  .axis = AI_SHAPE_HEIGHT, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Concat_546_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_layer, 909,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_is16of32,
  &Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_chain,
  NULL, &Transpose_550_out_0_QuantizeLinear_Input_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Concat_546_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 5, &Reshape_544_out_0_to_chfirst_output, &Reshape_480_out_0_to_chfirst_output, &Reshape_296_out_0_to_chfirst_output, &Reshape_356_out_0_to_chfirst_output, &Reshape_416_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Concat_546_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Concat_546_layer, 909,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &Concat_546_chain,
  NULL, &Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_416_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_416_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_416_out_0_to_chfirst_layer, 416,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_416_out_0_to_chfirst_chain,
  NULL, &Concat_546_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_412_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_layer, 412,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_416_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_412_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_409_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_412_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_412_out_0_weights, &Conv2D_412_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_412_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_412_out_0_layer, 412,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_412_out_0_chain,
  NULL, &Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_409_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_407_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_409_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_409_out_0_weights, &Conv2D_409_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_409_out_0_layer, 409,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_409_out_0_chain,
  NULL, &Conv2D_412_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_407_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_407_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_407_out_0_nl_params_data, Clip_407_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_407_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_404_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_407_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_407_out_0_layer, 407,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_407_out_0_chain,
  NULL, &Conv2D_409_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_407_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_404_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_401_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_404_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_404_out_0_weights, &Conv2D_404_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_404_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_404_out_0_layer, 404,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_404_out_0_chain,
  NULL, &Clip_407_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_401_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_399_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_401_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_401_out_0_weights, &Conv2D_401_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_401_out_0_layer, 401,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_401_out_0_chain,
  NULL, &Conv2D_404_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_399_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_399_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_399_out_0_nl_params_data, Clip_399_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_399_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_396_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_399_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_399_out_0_layer, 399,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_399_out_0_chain,
  NULL, &Conv2D_401_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_399_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_396_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_393_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_396_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_396_out_0_weights, &Conv2D_396_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_396_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_396_out_0_layer, 396,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_396_out_0_chain,
  NULL, &Clip_399_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_393_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_391_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_393_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_393_out_0_weights, &Conv2D_393_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_393_out_0_layer, 393,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_393_out_0_chain,
  NULL, &Conv2D_396_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_391_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_391_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_391_out_0_nl_params_data, Clip_391_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_391_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_388_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_391_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_391_out_0_layer, 391,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_391_out_0_chain,
  NULL, &Conv2D_393_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_391_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_388_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_385_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_388_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_388_out_0_weights, &Conv2D_388_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_388_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_388_out_0_layer, 388,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_388_out_0_chain,
  NULL, &Clip_391_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_385_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_383_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_385_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_385_out_0_weights, &Conv2D_385_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_385_out_0_layer, 385,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_385_out_0_chain,
  NULL, &Conv2D_388_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_383_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_383_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_383_out_0_nl_params_data, Clip_383_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_383_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_380_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_383_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_383_out_0_layer, 383,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_383_out_0_chain,
  NULL, &Conv2D_385_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_383_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_380_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_377_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_380_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_380_out_0_weights, &Conv2D_380_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_380_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_380_out_0_layer, 380,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_380_out_0_chain,
  NULL, &Clip_383_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_377_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_375_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_377_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_377_out_0_weights, &Conv2D_377_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_377_out_0_layer, 377,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_377_out_0_chain,
  NULL, &Conv2D_380_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_375_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_375_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_375_out_0_nl_params_data, Clip_375_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_375_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_372_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_375_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_375_out_0_layer, 375,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_375_out_0_chain,
  NULL, &Conv2D_377_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_375_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_372_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_369_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_372_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_372_out_0_weights, &Conv2D_372_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_372_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_372_out_0_layer, 372,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_372_out_0_chain,
  NULL, &Clip_375_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_369_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_315_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_369_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_369_out_0_weights, &Conv2D_369_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_369_out_0_layer, 369,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_369_out_0_chain,
  NULL, &Conv2D_372_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_366_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_366_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_366_out_0_to_chfirst_layer, 366,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_366_out_0_to_chfirst_chain,
  NULL, &Conv2D_369_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_362_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_layer, 362,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_366_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_362_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_359_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_362_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_362_out_0_weights, &Conv2D_362_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_362_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_362_out_0_layer, 362,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_362_out_0_chain,
  NULL, &Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_359_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_347_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_359_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_359_out_0_weights, &Conv2D_359_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_359_out_0_layer, 359,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_359_out_0_chain,
  NULL, &Conv2D_362_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_356_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_356_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_356_out_0_to_chfirst_layer, 356,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_356_out_0_to_chfirst_chain,
  NULL, &Conv2D_359_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_352_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_layer, 352,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_356_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_352_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_349_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_352_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_352_out_0_weights, &Conv2D_352_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_352_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_352_out_0_layer, 352,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_352_out_0_chain,
  NULL, &Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_349_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_347_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_349_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_349_out_0_weights, &Conv2D_349_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_349_out_0_layer, 349,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_349_out_0_chain,
  NULL, &Conv2D_352_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_347_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_347_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_347_out_0_nl_params_data, Clip_347_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_347_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_344_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_347_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_347_out_0_layer, 347,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_347_out_0_chain,
  NULL, &Conv2D_349_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_347_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_344_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_341_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_344_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_344_out_0_weights, &Conv2D_344_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_344_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_344_out_0_layer, 344,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_344_out_0_chain,
  NULL, &Clip_347_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_341_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_339_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_341_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_341_out_0_weights, &Conv2D_341_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_341_out_0_layer, 341,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_341_out_0_chain,
  NULL, &Conv2D_344_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_339_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_339_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_339_out_0_nl_params_data, Clip_339_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_339_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_336_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_339_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_339_out_0_layer, 339,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_339_out_0_chain,
  NULL, &Conv2D_341_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_339_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_336_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_333_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_336_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_336_out_0_weights, &Conv2D_336_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_336_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_336_out_0_layer, 336,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_336_out_0_chain,
  NULL, &Clip_339_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_333_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_331_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_333_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_333_out_0_weights, &Conv2D_333_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_333_out_0_layer, 333,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_333_out_0_chain,
  NULL, &Conv2D_336_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_331_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_331_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_331_out_0_nl_params_data, Clip_331_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_331_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_328_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_331_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_331_out_0_layer, 331,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_331_out_0_chain,
  NULL, &Conv2D_333_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_331_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_328_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_325_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_328_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_328_out_0_weights, &Conv2D_328_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_328_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_328_out_0_layer, 328,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_328_out_0_chain,
  NULL, &Clip_331_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_325_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_323_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_325_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_325_out_0_weights, &Conv2D_325_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_325_out_0_layer, 325,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_325_out_0_chain,
  NULL, &Conv2D_328_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_323_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_323_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_323_out_0_nl_params_data, Clip_323_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_323_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_320_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_323_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_323_out_0_layer, 323,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_323_out_0_chain,
  NULL, &Conv2D_325_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_323_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_320_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_317_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_320_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_320_out_0_weights, &Conv2D_320_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_320_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_320_out_0_layer, 320,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_320_out_0_chain,
  NULL, &Clip_323_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_317_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_315_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_317_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_317_out_0_weights, &Conv2D_317_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_317_out_0_layer, 317,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_317_out_0_chain,
  NULL, &Conv2D_320_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_315_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_315_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_315_out_0_nl_params_data, Clip_315_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_315_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_312_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_315_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_315_out_0_layer, 315,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_315_out_0_chain,
  NULL, &Conv2D_317_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_315_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_312_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_309_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_312_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_312_out_0_weights, &Conv2D_312_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_312_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_312_out_0_layer, 312,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_312_out_0_chain,
  NULL, &Clip_315_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_309_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_309_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_309_out_0_weights, &Conv2D_309_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_309_out_0_layer, 309,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_309_out_0_chain,
  NULL, &Conv2D_312_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_306_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_306_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_306_out_0_to_chfirst_layer, 306,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_306_out_0_to_chfirst_chain,
  NULL, &Conv2D_309_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_302_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_layer, 302,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_306_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_302_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_299_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_302_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_302_out_0_weights, &Conv2D_302_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_302_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_302_out_0_layer, 302,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_302_out_0_chain,
  NULL, &Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_299_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_287_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_299_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_299_out_0_weights, &Conv2D_299_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_299_out_0_layer, 299,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_299_out_0_chain,
  NULL, &Conv2D_302_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_296_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_296_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_296_out_0_to_chfirst_layer, 296,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_296_out_0_to_chfirst_chain,
  NULL, &Conv2D_299_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_292_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_layer, 292,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_296_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_292_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_289_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_292_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_292_out_0_weights, &Conv2D_292_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_292_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_292_out_0_layer, 292,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_292_out_0_chain,
  NULL, &Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_289_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_287_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_289_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_289_out_0_weights, &Conv2D_289_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_289_out_0_layer, 289,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_289_out_0_chain,
  NULL, &Conv2D_292_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_287_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_287_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_287_out_0_nl_params_data, Clip_287_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_287_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_284_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_287_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_287_out_0_layer, 287,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_287_out_0_chain,
  NULL, &Conv2D_289_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_287_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_284_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_281_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_284_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_284_out_0_weights, &Conv2D_284_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_284_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_284_out_0_layer, 284,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_284_out_0_chain,
  NULL, &Clip_287_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_281_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_279_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_281_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_281_out_0_weights, &Conv2D_281_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_281_out_0_layer, 281,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_281_out_0_chain,
  NULL, &Conv2D_284_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_279_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_279_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_279_out_0_nl_params_data, Clip_279_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_279_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_276_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_279_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_279_out_0_layer, 279,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_279_out_0_chain,
  NULL, &Conv2D_281_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_279_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_276_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_273_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_276_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_276_out_0_weights, &Conv2D_276_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_276_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_276_out_0_layer, 276,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_276_out_0_chain,
  NULL, &Clip_279_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_273_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_271_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_273_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_273_out_0_weights, &Conv2D_273_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_273_out_0_layer, 273,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_273_out_0_chain,
  NULL, &Conv2D_276_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_271_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_271_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_271_out_0_nl_params_data, Clip_271_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_271_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_268_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_271_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_271_out_0_layer, 271,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_271_out_0_chain,
  NULL, &Conv2D_273_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_271_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_268_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_265_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_268_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_268_out_0_weights, &Conv2D_268_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_268_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_268_out_0_layer, 268,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_268_out_0_chain,
  NULL, &Clip_271_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_265_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_263_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_265_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_265_out_0_weights, &Conv2D_265_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_265_out_0_layer, 265,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_265_out_0_chain,
  NULL, &Conv2D_268_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_263_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_263_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_263_out_0_nl_params_data, Clip_263_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_263_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_260_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_263_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_263_out_0_layer, 263,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_263_out_0_chain,
  NULL, &Conv2D_265_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_263_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_260_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_257_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_260_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_260_out_0_weights, &Conv2D_260_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_260_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_260_out_0_layer, 260,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_260_out_0_chain,
  NULL, &Clip_263_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_257_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_257_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_257_out_0_weights, &Conv2D_257_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_257_out_0_layer, 257,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_257_out_0_chain,
  NULL, &Conv2D_260_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_490_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_490_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_490_out_0_to_chfirst_layer, 490,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_490_out_0_to_chfirst_chain,
  NULL, &Conv2D_257_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_486_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_layer, 486,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_490_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_486_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_483_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_486_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_486_out_0_weights, &Conv2D_486_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_486_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_486_out_0_layer, 486,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_486_out_0_chain,
  NULL, &Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_483_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_471_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_483_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_483_out_0_weights, &Conv2D_483_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_483_out_0_layer, 483,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_483_out_0_chain,
  NULL, &Conv2D_486_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_480_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_480_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_480_out_0_to_chfirst_layer, 480,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_480_out_0_to_chfirst_chain,
  NULL, &Conv2D_483_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_476_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_layer, 476,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_480_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_476_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_473_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_476_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_476_out_0_weights, &Conv2D_476_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_476_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_476_out_0_layer, 476,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_476_out_0_chain,
  NULL, &Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_473_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_471_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_473_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_473_out_0_weights, &Conv2D_473_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_473_out_0_layer, 473,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_473_out_0_chain,
  NULL, &Conv2D_476_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_471_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_471_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_471_out_0_nl_params_data, Clip_471_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_471_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_468_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_471_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_471_out_0_layer, 471,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_471_out_0_chain,
  NULL, &Conv2D_473_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_471_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_468_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_465_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_468_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_468_out_0_weights, &Conv2D_468_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_468_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_468_out_0_layer, 468,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_468_out_0_chain,
  NULL, &Clip_471_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_465_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_463_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_465_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_465_out_0_weights, &Conv2D_465_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_465_out_0_layer, 465,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_465_out_0_chain,
  NULL, &Conv2D_468_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_463_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_463_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_463_out_0_nl_params_data, Clip_463_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_463_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_460_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_463_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_463_out_0_layer, 463,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_463_out_0_chain,
  NULL, &Conv2D_465_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_463_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_460_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_457_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_460_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_460_out_0_weights, &Conv2D_460_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_460_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_460_out_0_layer, 460,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_460_out_0_chain,
  NULL, &Clip_463_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_457_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_455_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_457_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_457_out_0_weights, &Conv2D_457_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_457_out_0_layer, 457,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_457_out_0_chain,
  NULL, &Conv2D_460_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_455_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_455_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_455_out_0_nl_params_data, Clip_455_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_455_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_452_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_455_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_455_out_0_layer, 455,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_455_out_0_chain,
  NULL, &Conv2D_457_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_455_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_452_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_449_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_452_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_452_out_0_weights, &Conv2D_452_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_452_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_452_out_0_layer, 452,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_452_out_0_chain,
  NULL, &Clip_455_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_449_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_447_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_449_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_449_out_0_weights, &Conv2D_449_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_449_out_0_layer, 449,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_449_out_0_chain,
  NULL, &Conv2D_452_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_447_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_447_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_447_out_0_nl_params_data, Clip_447_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_447_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_444_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_447_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_447_out_0_layer, 447,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_447_out_0_chain,
  NULL, &Conv2D_449_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_447_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_444_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_441_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_444_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_444_out_0_weights, &Conv2D_444_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_444_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_444_out_0_layer, 444,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_444_out_0_chain,
  NULL, &Clip_447_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_441_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_439_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_441_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_441_out_0_weights, &Conv2D_441_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_441_out_0_layer, 441,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_441_out_0_chain,
  NULL, &Conv2D_444_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_559_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_559_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_559_out_0_to_chfirst_layer, 559,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_559_out_0_to_chfirst_chain,
  NULL, &Conv2D_441_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_555_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_layer, 555,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_559_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_555_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_552_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_555_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_555_out_0_weights, &Conv2D_555_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_555_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_555_out_0_layer, 555,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_555_out_0_chain,
  NULL, &Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_552_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_535_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_552_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_552_out_0_weights, &Conv2D_552_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_552_out_0_layer, 552,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_552_out_0_chain,
  NULL, &Conv2D_555_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Reshape_544_out_0_to_chfirst_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output0),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Reshape_544_out_0_to_chfirst_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Reshape_544_out_0_to_chfirst_layer, 544,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Reshape_544_out_0_to_chfirst_chain,
  NULL, &Conv2D_552_out_0_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_WIDTH, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_540_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_layer, 540,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_chain,
  NULL, &Reshape_544_out_0_to_chfirst_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_540_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_537_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_540_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_540_out_0_weights, &Conv2D_540_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_540_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_540_out_0_layer, 540,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_540_out_0_chain,
  NULL, &Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_537_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_535_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_537_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_537_out_0_weights, &Conv2D_537_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_537_out_0_layer, 537,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_537_out_0_chain,
  NULL, &Conv2D_540_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_535_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_535_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_535_out_0_nl_params_data, Clip_535_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_535_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_532_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_535_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_535_out_0_layer, 535,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_535_out_0_chain,
  NULL, &Conv2D_537_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_535_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_532_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_529_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_532_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_532_out_0_weights, &Conv2D_532_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_532_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_532_out_0_layer, 532,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_532_out_0_chain,
  NULL, &Clip_535_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_529_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_527_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_529_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_529_out_0_weights, &Conv2D_529_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_529_out_0_layer, 529,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_529_out_0_chain,
  NULL, &Conv2D_532_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_527_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_527_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_527_out_0_nl_params_data, Clip_527_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_527_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_524_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_527_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_527_out_0_layer, 527,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_527_out_0_chain,
  NULL, &Conv2D_529_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_527_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_524_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_521_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_524_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_524_out_0_weights, &Conv2D_524_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_524_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_524_out_0_layer, 524,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_524_out_0_chain,
  NULL, &Clip_527_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_521_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_519_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_521_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_521_out_0_weights, &Conv2D_521_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_521_out_0_layer, 521,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_521_out_0_chain,
  NULL, &Conv2D_524_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_519_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_519_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_519_out_0_nl_params_data, Clip_519_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_519_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_516_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_519_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_519_out_0_layer, 519,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_519_out_0_chain,
  NULL, &Conv2D_521_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_519_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_516_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_513_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_516_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_516_out_0_weights, &Conv2D_516_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_516_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_516_out_0_layer, 516,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_516_out_0_chain,
  NULL, &Clip_519_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_513_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_511_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_513_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_513_out_0_weights, &Conv2D_513_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_513_out_0_layer, 513,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_513_out_0_chain,
  NULL, &Conv2D_516_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_511_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_511_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_511_out_0_nl_params_data, Clip_511_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_511_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_508_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_511_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_511_out_0_layer, 511,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_511_out_0_chain,
  NULL, &Conv2D_513_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_511_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_508_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_505_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_508_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_508_out_0_weights, &Conv2D_508_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_508_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_508_out_0_layer, 508,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_508_out_0_chain,
  NULL, &Clip_511_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_505_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_503_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_505_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_505_out_0_weights, &Conv2D_505_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_505_out_0_layer, 505,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_505_out_0_chain,
  NULL, &Conv2D_508_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_503_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_503_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_503_out_0_nl_params_data, Clip_503_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_503_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_500_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_503_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_503_out_0_layer, 503,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_503_out_0_chain,
  NULL, &Conv2D_505_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_503_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_500_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_497_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_500_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_500_out_0_weights, &Conv2D_500_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_500_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_500_out_0_layer, 500,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_500_out_0_chain,
  NULL, &Clip_503_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_497_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_493_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_497_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_497_out_0_weights, &Conv2D_497_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_497_out_0_layer, 497,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_497_out_0_chain,
  NULL, &Conv2D_500_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_493_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_90_out_0_output, &Resize_492_out_0_0_1_Add_493_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_493_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_493_out_0_layer, 493,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_493_out_0_chain,
  NULL, &Conv2D_497_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Resize_492_out_0_0_1_Add_493_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_492_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_492_out_0_0_1_Add_493_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Resize_492_out_0_0_1_Add_493_out_0_conversion_layer, 492,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_is16of32,
  &Resize_492_out_0_0_1_Add_493_out_0_conversion_chain,
  NULL, &Add_493_out_0_layer, AI_STATIC, 
)


AI_STATIC_CONST ai_float Resize_492_out_0_scales_data[] = { 0.5, 0.5, 1.0, 1.0 };
AI_ARRAY_OBJ_DECLARE(
    Resize_492_out_0_scales, AI_ARRAY_FORMAT_FLOAT,
    Resize_492_out_0_scales_data, Resize_492_out_0_scales_data, 4, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Resize_492_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_439_out_0_0_0_Resize_492_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_492_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Resize_492_out_0_layer, 492,
  UPSAMPLE_TYPE, 0x0, NULL,
  upsample, forward_upsample_generic,
  &Resize_492_out_0_chain,
  NULL, &Resize_492_out_0_0_1_Add_493_out_0_conversion_layer, AI_STATIC, 
  .scales = &Resize_492_out_0_scales, 
  .center = true, 
  .mode = AI_UPSAMPLE_BILINEAR, 
  .nearest_mode = AI_ROUND_FLOOR, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_439_out_0_0_0_Resize_492_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_439_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_439_out_0_0_0_Resize_492_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_439_out_0_0_0_Resize_492_out_0_conversion_layer, 439,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Clip_439_out_0_0_0_Resize_492_out_0_conversion_chain,
  NULL, &Resize_492_out_0_layer, AI_STATIC, 
)


AI_STATIC_CONST ai_float Clip_439_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_439_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_439_out_0_nl_params_data, Clip_439_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_439_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_436_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_439_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_439_out_0_layer, 439,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_439_out_0_chain,
  NULL, &Clip_439_out_0_0_0_Resize_492_out_0_conversion_layer, AI_STATIC, 
  .nl_params = &Clip_439_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_436_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_433_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_436_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_436_out_0_weights, &Conv2D_436_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_436_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_436_out_0_layer, 436,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_436_out_0_chain,
  NULL, &Clip_439_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_433_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_429_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_433_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_433_out_0_weights, &Conv2D_433_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_433_out_0_layer, 433,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_433_out_0_chain,
  NULL, &Conv2D_436_out_0_layer, AI_STATIC, 
  .groups = 128, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_429_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_192_out_0_output, &Resize_428_out_0_0_1_Add_429_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_429_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_429_out_0_layer, 429,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_429_out_0_chain,
  NULL, &Conv2D_433_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Resize_428_out_0_0_1_Add_429_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_428_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_428_out_0_0_1_Add_429_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Resize_428_out_0_0_1_Add_429_out_0_conversion_layer, 428,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_is16of32,
  &Resize_428_out_0_0_1_Add_429_out_0_conversion_chain,
  NULL, &Add_429_out_0_layer, AI_STATIC, 
)


AI_STATIC_CONST ai_float Resize_428_out_0_scales_data[] = { 0.5, 0.5, 1.0, 1.0 };
AI_ARRAY_OBJ_DECLARE(
    Resize_428_out_0_scales, AI_ARRAY_FORMAT_FLOAT,
    Resize_428_out_0_scales_data, Resize_428_out_0_scales_data, 4, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Resize_428_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Resize_428_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Resize_428_out_0_layer, 428,
  UPSAMPLE_TYPE, 0x0, NULL,
  upsample, forward_upsample_generic,
  &Resize_428_out_0_chain,
  NULL, &Resize_428_out_0_0_1_Add_429_out_0_conversion_layer, AI_STATIC, 
  .scales = &Resize_428_out_0_scales, 
  .center = true, 
  .mode = AI_UPSAMPLE_BILINEAR, 
  .nearest_mode = AI_ROUND_FLOOR, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_layer, 253,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_chain,
  NULL, &Resize_428_out_0_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_253_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_252_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_253_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_253_out_0_weights, &Conv2D_253_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_253_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_253_out_0_layer, 253,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_253_out_0_chain,
  NULL, &Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_252_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_252_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_252_out_0_nl_params_data, Clip_252_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_252_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_249_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_252_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_252_out_0_layer, 252,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_252_out_0_chain,
  NULL, &Conv2D_253_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_252_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_249_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_246_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_249_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_249_out_0_weights, &Conv2D_249_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_249_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_249_out_0_layer, 249,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_249_out_0_chain,
  NULL, &Clip_252_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_246_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_245_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_246_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_246_out_0_weights, &Conv2D_246_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_246_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_246_out_0_layer, 246,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_246_out_0_chain,
  NULL, &Conv2D_249_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_245_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_245_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_245_out_0_nl_params_data, Clip_245_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_245_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_242_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_245_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_245_out_0_layer, 245,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_245_out_0_chain,
  NULL, &Conv2D_246_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_245_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_242_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_240_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_242_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_242_out_0_weights, &Conv2D_242_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_242_out_0_layer, 242,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_242_out_0_chain,
  NULL, &Clip_245_out_0_layer, AI_STATIC, 
  .groups = 960, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_240_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_240_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_240_out_0_nl_params_data, Clip_240_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_240_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_237_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_240_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_240_out_0_layer, 240,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_240_out_0_chain,
  NULL, &Conv2D_242_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_240_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_237_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_234_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_237_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_237_out_0_weights, &Conv2D_237_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_237_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_237_out_0_layer, 237,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_237_out_0_chain,
  NULL, &Clip_240_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_234_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Add_219_out_0_output, &Conv2D_231_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_234_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_234_out_0_layer, 234,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_234_out_0_chain,
  NULL, &Conv2D_237_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_231_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_230_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_231_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_231_out_0_weights, &Conv2D_231_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_231_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_231_out_0_layer, 231,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_231_out_0_chain,
  NULL, &Add_234_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_230_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_230_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_230_out_0_nl_params_data, Clip_230_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_230_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_227_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_230_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_230_out_0_layer, 230,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_230_out_0_chain,
  NULL, &Conv2D_231_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_230_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_227_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_225_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_227_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_227_out_0_weights, &Conv2D_227_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_227_out_0_layer, 227,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_227_out_0_chain,
  NULL, &Clip_230_out_0_layer, AI_STATIC, 
  .groups = 960, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_225_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_225_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_225_out_0_nl_params_data, Clip_225_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_225_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_222_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_225_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_225_out_0_layer, 225,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_225_out_0_chain,
  NULL, &Conv2D_227_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_225_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_222_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_219_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_222_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_222_out_0_weights, &Conv2D_222_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_222_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_222_out_0_layer, 222,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_222_out_0_chain,
  NULL, &Clip_225_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_219_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_204_out_0_output, &Conv2D_216_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_219_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_219_out_0_layer, 219,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_219_out_0_chain,
  NULL, &Conv2D_222_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_216_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_215_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_216_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_216_out_0_weights, &Conv2D_216_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_216_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_216_out_0_layer, 216,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_216_out_0_chain,
  NULL, &Add_219_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_215_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_215_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_215_out_0_nl_params_data, Clip_215_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_215_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_212_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_215_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_215_out_0_layer, 215,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_215_out_0_chain,
  NULL, &Conv2D_216_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_215_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_212_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_210_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_212_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_212_out_0_weights, &Conv2D_212_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_212_out_0_layer, 212,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_212_out_0_chain,
  NULL, &Clip_215_out_0_layer, AI_STATIC, 
  .groups = 960, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_210_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_210_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_210_out_0_nl_params_data, Clip_210_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_210_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_207_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_210_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_210_out_0_layer, 210,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_210_out_0_chain,
  NULL, &Conv2D_212_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_210_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_207_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_204_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_207_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_207_out_0_weights, &Conv2D_207_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_207_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_207_out_0_layer, 207,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_207_out_0_chain,
  NULL, &Clip_210_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_204_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_203_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_204_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_204_out_0_weights, &Conv2D_204_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_204_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_204_out_0_layer, 204,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_204_out_0_chain,
  NULL, &Conv2D_207_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_203_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_203_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_203_out_0_nl_params_data, Clip_203_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_203_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_200_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_203_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_203_out_0_layer, 203,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_203_out_0_chain,
  NULL, &Conv2D_204_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_203_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_200_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_198_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_200_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_200_out_0_weights, &Conv2D_200_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_200_out_0_layer, 200,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_200_out_0_chain,
  NULL, &Clip_203_out_0_layer, AI_STATIC, 
  .groups = 576, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_198_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_198_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_198_out_0_nl_params_data, Clip_198_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_198_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_195_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_198_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_198_out_0_layer, 198,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_198_out_0_chain,
  NULL, &Conv2D_200_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_198_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_195_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_189_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_195_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_195_out_0_weights, &Conv2D_195_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_195_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_195_out_0_layer, 195,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_195_out_0_chain,
  NULL, &Clip_198_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_192_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_189_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_192_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_192_out_0_weights, &Conv2D_192_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_192_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_192_out_0_layer, 192,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_192_out_0_chain,
  NULL, &Conv2D_195_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_189_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Add_174_out_0_output, &Conv2D_186_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_189_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_189_out_0_layer, 189,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_189_out_0_chain,
  NULL, &Conv2D_192_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_186_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_185_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_186_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_186_out_0_weights, &Conv2D_186_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_186_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_186_out_0_layer, 186,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_186_out_0_chain,
  NULL, &Add_189_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_185_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_185_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_185_out_0_nl_params_data, Clip_185_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_185_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_182_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_185_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_185_out_0_layer, 185,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_185_out_0_chain,
  NULL, &Conv2D_186_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_185_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_182_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_180_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_182_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_182_out_0_weights, &Conv2D_182_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_182_out_0_layer, 182,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_182_out_0_chain,
  NULL, &Clip_185_out_0_layer, AI_STATIC, 
  .groups = 576, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_180_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_180_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_180_out_0_nl_params_data, Clip_180_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_180_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_177_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_180_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_180_out_0_layer, 180,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_180_out_0_chain,
  NULL, &Conv2D_182_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_180_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_177_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_174_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_177_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_177_out_0_weights, &Conv2D_177_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_177_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_177_out_0_layer, 177,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_177_out_0_chain,
  NULL, &Clip_180_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_174_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_159_out_0_output, &Conv2D_171_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_174_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_174_out_0_layer, 174,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_174_out_0_chain,
  NULL, &Conv2D_177_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_171_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_170_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_171_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_171_out_0_weights, &Conv2D_171_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_171_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_171_out_0_layer, 171,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_171_out_0_chain,
  NULL, &Add_174_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_170_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_170_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_170_out_0_nl_params_data, Clip_170_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_170_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_167_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_170_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_170_out_0_layer, 170,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_170_out_0_chain,
  NULL, &Conv2D_171_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_170_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_167_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_165_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_167_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_167_out_0_weights, &Conv2D_167_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_167_out_0_layer, 167,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_167_out_0_chain,
  NULL, &Clip_170_out_0_layer, AI_STATIC, 
  .groups = 576, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_165_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_165_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_165_out_0_nl_params_data, Clip_165_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_165_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_162_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_165_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_165_out_0_layer, 165,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_165_out_0_chain,
  NULL, &Conv2D_167_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_165_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_162_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_159_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_162_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_162_out_0_weights, &Conv2D_162_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_162_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_162_out_0_layer, 162,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_162_out_0_chain,
  NULL, &Clip_165_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_159_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_158_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_159_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_159_out_0_weights, &Conv2D_159_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_159_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_159_out_0_layer, 159,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_159_out_0_chain,
  NULL, &Conv2D_162_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_158_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_158_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_158_out_0_nl_params_data, Clip_158_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_158_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_155_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_158_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_158_out_0_layer, 158,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_158_out_0_chain,
  NULL, &Conv2D_159_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_158_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_155_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_153_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_155_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_155_out_0_weights, &Conv2D_155_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_155_out_0_layer, 155,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_155_out_0_chain,
  NULL, &Clip_158_out_0_layer, AI_STATIC, 
  .groups = 384, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_153_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_153_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_153_out_0_nl_params_data, Clip_153_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_153_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_150_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_153_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_153_out_0_layer, 153,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_153_out_0_chain,
  NULL, &Conv2D_155_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_153_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_150_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_147_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_150_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_150_out_0_weights, &Conv2D_150_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_150_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_150_out_0_layer, 150,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_150_out_0_chain,
  NULL, &Clip_153_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_147_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Add_132_out_0_output, &Conv2D_144_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_147_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_147_out_0_layer, 147,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_147_out_0_chain,
  NULL, &Conv2D_150_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_144_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_143_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_144_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_144_out_0_weights, &Conv2D_144_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_144_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_144_out_0_layer, 144,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_144_out_0_chain,
  NULL, &Add_147_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_143_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_143_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_143_out_0_nl_params_data, Clip_143_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_143_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_140_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_143_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_143_out_0_layer, 143,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_143_out_0_chain,
  NULL, &Conv2D_144_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_143_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_140_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_138_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_140_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_140_out_0_weights, &Conv2D_140_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_140_out_0_layer, 140,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_140_out_0_chain,
  NULL, &Clip_143_out_0_layer, AI_STATIC, 
  .groups = 384, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_138_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_138_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_138_out_0_nl_params_data, Clip_138_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_138_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_135_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_138_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_138_out_0_layer, 138,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_138_out_0_chain,
  NULL, &Conv2D_140_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_138_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_135_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_132_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_135_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_135_out_0_weights, &Conv2D_135_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_135_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_135_out_0_layer, 135,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_135_out_0_chain,
  NULL, &Clip_138_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_132_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Add_117_out_0_output, &Conv2D_129_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_132_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_132_out_0_layer, 132,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_132_out_0_chain,
  NULL, &Conv2D_135_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_129_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_128_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_129_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_129_out_0_weights, &Conv2D_129_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_129_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_129_out_0_layer, 129,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_129_out_0_chain,
  NULL, &Add_132_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_128_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_128_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_128_out_0_nl_params_data, Clip_128_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_128_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_125_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_128_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_128_out_0_layer, 128,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_128_out_0_chain,
  NULL, &Conv2D_129_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_128_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_125_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_123_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_125_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_125_out_0_weights, &Conv2D_125_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_125_out_0_layer, 125,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_125_out_0_chain,
  NULL, &Clip_128_out_0_layer, AI_STATIC, 
  .groups = 384, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_123_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_123_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_123_out_0_nl_params_data, Clip_123_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_123_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_120_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_123_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_123_out_0_layer, 123,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_123_out_0_chain,
  NULL, &Conv2D_125_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_123_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_120_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_117_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_120_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_120_out_0_weights, &Conv2D_120_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_120_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_120_out_0_layer, 120,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_120_out_0_chain,
  NULL, &Clip_123_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_117_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_102_out_0_output, &Conv2D_114_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_117_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_117_out_0_layer, 117,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_117_out_0_chain,
  NULL, &Conv2D_120_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_114_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_113_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_114_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_114_out_0_weights, &Conv2D_114_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_114_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_114_out_0_layer, 114,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_114_out_0_chain,
  NULL, &Add_117_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_113_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_113_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_113_out_0_nl_params_data, Clip_113_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_113_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_110_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_113_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_113_out_0_layer, 113,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_113_out_0_chain,
  NULL, &Conv2D_114_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_113_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_110_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_108_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_110_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_110_out_0_weights, &Conv2D_110_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_110_out_0_layer, 110,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_110_out_0_chain,
  NULL, &Clip_113_out_0_layer, AI_STATIC, 
  .groups = 384, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_108_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_108_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_108_out_0_nl_params_data, Clip_108_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_108_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_105_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_108_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_108_out_0_layer, 108,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_108_out_0_chain,
  NULL, &Conv2D_110_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_108_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_105_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_102_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_105_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_105_out_0_weights, &Conv2D_105_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_105_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_105_out_0_layer, 105,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_105_out_0_chain,
  NULL, &Clip_108_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_102_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_101_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_102_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_102_out_0_weights, &Conv2D_102_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_102_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_102_out_0_layer, 102,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_102_out_0_chain,
  NULL, &Conv2D_105_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_101_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_101_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_101_out_0_nl_params_data, Clip_101_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_101_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_98_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_101_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_101_out_0_layer, 101,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_101_out_0_chain,
  NULL, &Conv2D_102_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_101_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_98_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_96_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_98_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_98_out_0_weights, &Conv2D_98_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_98_out_0_layer, 98,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_98_out_0_chain,
  NULL, &Clip_101_out_0_layer, AI_STATIC, 
  .groups = 192, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_96_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_96_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_96_out_0_nl_params_data, Clip_96_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_96_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_93_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_96_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_96_out_0_layer, 96,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_96_out_0_chain,
  NULL, &Conv2D_98_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_96_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_93_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_87_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_93_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_93_out_0_weights, &Conv2D_93_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_93_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_93_out_0_layer, 93,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_93_out_0_chain,
  NULL, &Clip_96_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_90_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_87_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_90_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_90_out_0_weights, &Conv2D_90_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_90_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_90_out_0_layer, 90,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_90_out_0_chain,
  NULL, &Conv2D_93_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_87_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Add_72_out_0_output, &Conv2D_84_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_87_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_87_out_0_layer, 87,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_87_out_0_chain,
  NULL, &Conv2D_90_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_84_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_83_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_84_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_84_out_0_weights, &Conv2D_84_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_84_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_84_out_0_layer, 84,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_84_out_0_chain,
  NULL, &Add_87_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_83_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_83_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_83_out_0_nl_params_data, Clip_83_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_83_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_80_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_83_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_83_out_0_layer, 83,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_83_out_0_chain,
  NULL, &Conv2D_84_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_83_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_80_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_78_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_80_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_80_out_0_weights, &Conv2D_80_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_80_out_0_layer, 80,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_80_out_0_chain,
  NULL, &Clip_83_out_0_layer, AI_STATIC, 
  .groups = 192, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_78_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_78_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_78_out_0_nl_params_data, Clip_78_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_78_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_75_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_78_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_78_out_0_layer, 78,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_78_out_0_chain,
  NULL, &Conv2D_80_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_78_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_75_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_72_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_75_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_75_out_0_weights, &Conv2D_75_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_75_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_75_out_0_layer, 75,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_75_out_0_chain,
  NULL, &Clip_78_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_72_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_57_out_0_output, &Conv2D_69_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_72_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_72_out_0_layer, 72,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_72_out_0_chain,
  NULL, &Conv2D_75_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_69_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_68_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_69_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_69_out_0_weights, &Conv2D_69_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_69_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_69_out_0_layer, 69,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_69_out_0_chain,
  NULL, &Add_72_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_68_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_68_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_68_out_0_nl_params_data, Clip_68_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_68_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_65_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_68_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_68_out_0_layer, 68,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_68_out_0_chain,
  NULL, &Conv2D_69_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_68_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_65_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_63_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_65_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_65_out_0_weights, &Conv2D_65_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_65_out_0_layer, 65,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_65_out_0_chain,
  NULL, &Clip_68_out_0_layer, AI_STATIC, 
  .groups = 192, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_63_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_63_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_63_out_0_nl_params_data, Clip_63_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_63_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_60_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_63_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_63_out_0_layer, 63,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_63_out_0_chain,
  NULL, &Conv2D_65_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_63_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_60_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_57_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_60_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_60_out_0_weights, &Conv2D_60_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_60_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_60_out_0_layer, 60,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_60_out_0_chain,
  NULL, &Clip_63_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_57_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_56_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_57_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_57_out_0_weights, &Conv2D_57_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_57_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_57_out_0_layer, 57,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_57_out_0_chain,
  NULL, &Conv2D_60_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_56_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_56_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_56_out_0_nl_params_data, Clip_56_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_56_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_53_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_56_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_56_out_0_layer, 56,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_56_out_0_chain,
  NULL, &Conv2D_57_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_56_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_53_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_51_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_53_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_53_out_0_weights, &Conv2D_53_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_53_out_0_layer, 53,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_53_out_0_chain,
  NULL, &Clip_56_out_0_layer, AI_STATIC, 
  .groups = 144, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_51_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_51_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_51_out_0_nl_params_data, Clip_51_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_51_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_48_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_51_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_51_out_0_layer, 51,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_51_out_0_chain,
  NULL, &Conv2D_53_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_51_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_48_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_45_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_48_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_48_out_0_weights, &Conv2D_48_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_48_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_48_out_0_layer, 48,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_48_out_0_chain,
  NULL, &Clip_51_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Add_45_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_30_out_0_output, &Conv2D_42_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Add_45_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Add_45_out_0_layer, 45,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &Add_45_out_0_chain,
  NULL, &Conv2D_48_out_0_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_42_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_41_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_42_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_42_out_0_weights, &Conv2D_42_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_42_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_42_out_0_layer, 42,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_42_out_0_chain,
  NULL, &Add_45_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_41_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_41_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_41_out_0_nl_params_data, Clip_41_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_41_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_38_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_41_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_41_out_0_layer, 41,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_41_out_0_chain,
  NULL, &Conv2D_42_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_41_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_38_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_36_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_38_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_38_out_0_weights, &Conv2D_38_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_38_out_0_layer, 38,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_38_out_0_chain,
  NULL, &Clip_41_out_0_layer, AI_STATIC, 
  .groups = 144, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_36_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_36_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_36_out_0_nl_params_data, Clip_36_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_36_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_33_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_36_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_36_out_0_layer, 36,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_36_out_0_chain,
  NULL, &Conv2D_38_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_36_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_33_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_30_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_33_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_33_out_0_weights, &Conv2D_33_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_33_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_33_out_0_layer, 33,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_33_out_0_chain,
  NULL, &Clip_36_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_30_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_29_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_30_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_30_out_0_weights, &Conv2D_30_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_30_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_30_out_0_layer, 30,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_30_out_0_chain,
  NULL, &Conv2D_33_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_29_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_29_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_29_out_0_nl_params_data, Clip_29_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_29_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_26_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_29_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_29_out_0_layer, 29,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_29_out_0_chain,
  NULL, &Conv2D_30_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_29_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_26_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_24_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_26_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_26_out_0_weights, &Conv2D_26_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_26_out_0_layer, 26,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_26_out_0_chain,
  NULL, &Clip_29_out_0_layer, AI_STATIC, 
  .groups = 96, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_24_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_24_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_24_out_0_nl_params_data, Clip_24_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_24_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_21_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_24_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_24_out_0_layer, 24,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_24_out_0_chain,
  NULL, &Conv2D_26_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_24_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_21_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_18_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_21_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_21_out_0_weights, &Conv2D_21_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_21_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_21_out_0_layer, 21,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_21_out_0_chain,
  NULL, &Clip_24_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_18_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_17_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_18_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_18_out_0_weights, &Conv2D_18_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_18_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_18_out_0_layer, 18,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_18_out_0_chain,
  NULL, &Conv2D_21_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_17_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_17_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_17_out_0_nl_params_data, Clip_17_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_17_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_14_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_17_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_17_out_0_layer, 17,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_17_out_0_chain,
  NULL, &Conv2D_18_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_17_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_14_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_12_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_14_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_14_out_0_weights, &Conv2D_14_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_14_out_0_layer, 14,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_dw_if32of32wf32,
  &Conv2D_14_out_0_chain,
  NULL, &Clip_17_out_0_layer, AI_STATIC, 
  .groups = 32, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


AI_STATIC_CONST ai_float Clip_12_out_0_nl_params_data[] = { 0.0, 6.0 };
AI_ARRAY_OBJ_DECLARE(
    Clip_12_out_0_nl_params, AI_ARRAY_FORMAT_FLOAT,
    Clip_12_out_0_nl_params_data, Clip_12_out_0_nl_params_data, 2, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  Clip_12_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_9_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Clip_12_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Clip_12_out_0_layer, 12,
  NL_TYPE, 0x0, NULL,
  nl, forward_clip,
  &Clip_12_out_0_chain,
  NULL, &Conv2D_14_out_0_layer, AI_STATIC, 
  .nl_params = &Clip_12_out_0_nl_params, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Conv2D_9_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Conv2D_9_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &Conv2D_9_out_0_weights, &Conv2D_9_out_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Conv2D_9_out_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  Conv2D_9_out_0_layer, 9,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &Conv2D_9_out_0_chain,
  NULL, &Clip_12_out_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_3_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_layer, 3,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_is16of32,
  &Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_chain,
  NULL, &Conv2D_9_out_0_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Transpose_3_out_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_sub_0_0_Transpose_3_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Transpose_3_out_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Transpose_3_out_0_layer, 3,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Transpose_3_out_0_chain,
  NULL, &Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_WIDTH, AI_SHAPE_HEIGHT, AI_SHAPE_CHANNEL, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  input_sub_0_0_Transpose_3_out_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_sub_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_sub_0_0_Transpose_3_out_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  input_sub_0_0_Transpose_3_out_0_conversion_layer, 254,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_if32os16,
  &input_sub_0_0_Transpose_3_out_0_conversion_chain,
  NULL, &Transpose_3_out_0_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  input_sub_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &input_mul_output, &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_sub_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  input_sub_layer, 254,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &input_sub_chain,
  NULL, &input_sub_0_0_Transpose_3_out_0_conversion_layer, AI_STATIC, 
  .operation = ai_sum_f32, 
  .buffer_operation = ai_sum_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  input_mul_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &Input_2_out_0_Transpose_0_0_input_mul_conversion_output, &norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_mul_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  input_mul_layer, 251,
  ELTWISE_TYPE, 0x0, NULL,
  eltwise, forward_eltwise,
  &input_mul_chain,
  NULL, &input_sub_layer, AI_STATIC, 
  .operation = ai_mul_f32, 
  .buffer_operation = ai_mul_buffer_f32, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Input_2_out_0_Transpose_0_0_input_mul_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Input_2_out_0_Transpose_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Input_2_out_0_Transpose_0_0_input_mul_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Input_2_out_0_Transpose_0_0_input_mul_conversion_layer, 2,
  NL_TYPE, 0x0, NULL,
  nl, node_convert_is16of32,
  &Input_2_out_0_Transpose_0_0_input_mul_conversion_chain,
  NULL, &input_mul_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Input_2_out_0_Transpose_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Input_2_out_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Input_2_out_0_Transpose_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Input_2_out_0_Transpose_layer, 2,
  TRANSPOSE_TYPE, 0x0, NULL,
  transpose, forward_transpose,
  &Input_2_out_0_Transpose_chain,
  NULL, &Input_2_out_0_Transpose_0_0_input_mul_conversion_layer, AI_STATIC, 
  .out_mapping = AI_SHAPE_INIT(6, AI_SHAPE_IN_CHANNEL, AI_SHAPE_HEIGHT, AI_SHAPE_CHANNEL, AI_SHAPE_WIDTH, AI_SHAPE_DEPTH, AI_SHAPE_EXTENSION), 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  Identity_1_out_0_const_to_output_copy_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Identity_1_out_0_const),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &Identity_1_out_0_const_to_output_copy_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  Identity_1_out_0_const_to_output_copy_layer, 1,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &Identity_1_out_0_const_to_output_copy_chain,
  NULL, &Input_2_out_0_Transpose_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &norm_scale_DequantizeLinear_Output_const_4D),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_layer, 248,
  NL_TYPE, 0x0, NULL,
  nl, node_convert,
  &norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_chain,
  NULL, &Identity_1_out_0_const_to_output_copy_layer, AI_STATIC, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D_0_conversion_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &norm_shift_DequantizeLinear_Output_const_4D),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  norm_shift_DequantizeLinear_Output_const_4D_0_conversion_layer, 249,
  NL_TYPE, 0x0, NULL,
  nl, node_convert,
  &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_chain,
  NULL, &norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_layer, AI_STATIC, 
)


#if (AI_TOOLS_API_VERSION < AI_TOOLS_API_VERSION_1_5)

AI_NETWORK_OBJ_DECLARE(
  AI_NET_OBJ_INSTANCE, AI_STATIC,
  AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
    AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 12514556, 1, 1),
    12514556, NULL, NULL),
  AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
    AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 7474176, 1, 1),
    7474176, NULL, NULL),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_NETWORK_IN_NUM, &Input_2_out_0_output),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_NETWORK_OUT_NUM, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output, &Identity_1_out_0_const_to_output_copy_output),
  &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_layer, 0x99f074f9, NULL)

#else

AI_NETWORK_OBJ_DECLARE(
  AI_NET_OBJ_INSTANCE, AI_STATIC,
  AI_BUFFER_ARRAY_OBJ_INIT_STATIC(
  	AI_FLAG_NONE, 1,
    AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
      AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 12514556, 1, 1),
      12514556, NULL, NULL)
  ),
  AI_BUFFER_ARRAY_OBJ_INIT_STATIC(
  	AI_FLAG_NONE, 1,
    AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
      AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 7474176, 1, 1),
      7474176, NULL, NULL)
  ),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_NETWORK_IN_NUM, &Input_2_out_0_output),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_NETWORK_OUT_NUM, &Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output, &Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output, &Identity_1_out_0_const_to_output_copy_output),
  &norm_shift_DequantizeLinear_Output_const_4D_0_conversion_layer, 0x99f074f9, NULL)

#endif	/*(AI_TOOLS_API_VERSION < AI_TOOLS_API_VERSION_1_5)*/



/******************************************************************************/
AI_DECLARE_STATIC
ai_bool network_configure_activations(
  ai_network* net_ctx, const ai_network_params* params)
{
  AI_ASSERT(net_ctx)

  if (ai_platform_get_activations_map(g_network_activations_map, 1, params)) {
    /* Updating activations (byte) offsets */
    
    Input_2_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 6425608);
    Input_2_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425608);
    norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 6425604);
    norm_shift_DequantizeLinear_Output_const_4D_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425604);
    norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 6425600);
    norm_scale_DequantizeLinear_Output_const_4D_0_1_input_mul_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425600);
    Identity_1_out_0_const_to_output_copy_output_array.data = AI_PTR(g_network_activations_map[0] + 6316480);
    Identity_1_out_0_const_to_output_copy_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6316480);
    Input_2_out_0_Transpose_output_array.data = AI_PTR(g_network_activations_map[0] + 6818824);
    Input_2_out_0_Transpose_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6818824);
    Input_2_out_0_Transpose_0_0_input_mul_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 6425608);
    Input_2_out_0_Transpose_0_0_input_mul_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425608);
    input_mul_output_array.data = AI_PTR(g_network_activations_map[0] + 6425608);
    input_mul_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425608);
    input_sub_output_array.data = AI_PTR(g_network_activations_map[0] + 6425608);
    input_sub_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425608);
    input_sub_0_0_Transpose_3_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 6425608);
    input_sub_0_0_Transpose_3_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425608);
    Transpose_3_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5923264);
    Transpose_3_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5923264);
    Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 6425600);
    Transpose_3_out_0_0_0_Conv2D_9_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425600);
    Conv2D_9_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 7212032);
    Conv2D_9_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 7212032);
    Conv2D_9_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 4219328);
    Conv2D_9_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 4219328);
    Clip_12_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 4219328);
    Clip_12_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 4219328);
    Conv2D_14_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 4186176);
    Conv2D_14_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 4186176);
    Clip_17_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 4186176);
    Clip_17_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 4186176);
    Conv2D_18_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 6316352);
    Conv2D_18_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 6316352);
    Conv2D_18_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 6425600);
    Conv2D_18_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 6425600);
    Conv2D_21_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 6316416);
    Conv2D_21_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 6316416);
    Conv2D_21_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 24960);
    Conv2D_21_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 24960);
    Clip_24_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 24960);
    Clip_24_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 24960);
    Conv2D_26_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_26_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Clip_29_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1572864);
    Clip_29_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1572864);
    Conv2D_30_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_30_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_30_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 384);
    Conv2D_30_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 384);
    Conv2D_33_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_33_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_33_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 393600);
    Conv2D_33_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 393600);
    Clip_36_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 2752896);
    Clip_36_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2752896);
    Conv2D_38_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 393600);
    Conv2D_38_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 393600);
    Clip_41_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 2752896);
    Clip_41_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2752896);
    Conv2D_42_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 393600);
    Conv2D_42_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 393600);
    Conv2D_42_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 394176);
    Conv2D_42_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 394176);
    Add_45_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787392);
    Add_45_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787392);
    Conv2D_48_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_48_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_48_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180608);
    Conv2D_48_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180608);
    Clip_51_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 3539904);
    Clip_51_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 3539904);
    Conv2D_53_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_53_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Clip_56_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 589824);
    Clip_56_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 589824);
    Conv2D_57_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_57_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_57_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 576);
    Conv2D_57_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 576);
    Conv2D_60_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_60_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_60_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 131648);
    Conv2D_60_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 131648);
    Clip_63_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918080);
    Clip_63_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918080);
    Conv2D_65_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 131648);
    Conv2D_65_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 131648);
    Clip_68_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918080);
    Clip_68_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918080);
    Conv2D_69_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 131648);
    Conv2D_69_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 131648);
    Conv2D_69_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 132416);
    Conv2D_69_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 132416);
    Add_72_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 263488);
    Add_72_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 263488);
    Conv2D_75_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_75_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_75_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 394560);
    Conv2D_75_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 394560);
    Clip_78_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180992);
    Clip_78_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180992);
    Conv2D_80_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 394560);
    Conv2D_80_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 394560);
    Clip_83_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180992);
    Clip_83_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180992);
    Conv2D_84_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_84_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_84_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 768);
    Conv2D_84_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 768);
    Add_87_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 131840);
    Add_87_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 131840);
    Conv2D_90_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_90_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_90_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 262912);
    Conv2D_90_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 262912);
    Conv2D_93_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_93_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_93_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_93_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_96_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1573632);
    Clip_96_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1573632);
    Conv2D_98_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_98_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Clip_101_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_101_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_102_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_102_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_102_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 768);
    Conv2D_102_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 768);
    Conv2D_105_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_105_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_105_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_105_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_108_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_108_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_110_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_110_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_113_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_113_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_114_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 66304);
    Conv2D_114_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 66304);
    Conv2D_114_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 67840);
    Conv2D_114_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 67840);
    Add_117_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 133376);
    Add_117_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 133376);
    Conv2D_120_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_120_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_120_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_120_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_123_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_123_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_125_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_125_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_128_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_128_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_129_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_129_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_129_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1536);
    Conv2D_129_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1536);
    Add_132_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 67072);
    Add_132_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 67072);
    Conv2D_135_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_135_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_135_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_135_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_138_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_138_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_140_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_140_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_143_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_143_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_144_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_144_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_144_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1536);
    Conv2D_144_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1536);
    Add_147_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 132608);
    Add_147_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 132608);
    Conv2D_150_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_150_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_150_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_150_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_153_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_153_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_155_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_155_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_158_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1180416);
    Clip_158_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1180416);
    Conv2D_159_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_159_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_159_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1536);
    Conv2D_159_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1536);
    Conv2D_162_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_162_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_162_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_162_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_165_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1377024);
    Clip_165_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1377024);
    Conv2D_167_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_167_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_170_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1377024);
    Clip_170_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1377024);
    Conv2D_171_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 99840);
    Conv2D_171_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 99840);
    Conv2D_171_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 102144);
    Conv2D_171_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 102144);
    Add_174_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Add_174_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_177_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_177_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_177_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 885504);
    Conv2D_177_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 885504);
    Clip_180_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1475328);
    Clip_180_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1475328);
    Conv2D_182_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 885504);
    Conv2D_182_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 885504);
    Clip_185_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1475328);
    Clip_185_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1475328);
    Conv2D_186_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_186_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_186_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 2304);
    Conv2D_186_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2304);
    Add_189_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 100608);
    Add_189_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 100608);
    Conv2D_192_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_192_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_192_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_192_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_195_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_195_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_195_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_195_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_198_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1508096);
    Clip_198_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1508096);
    Conv2D_200_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_200_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Clip_203_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_203_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_204_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_204_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_204_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 2304);
    Conv2D_204_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2304);
    Conv2D_207_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_207_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_207_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_207_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_210_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1164032);
    Clip_210_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1164032);
    Conv2D_212_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_212_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_215_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1164032);
    Clip_215_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1164032);
    Conv2D_216_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 43264);
    Conv2D_216_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 43264);
    Conv2D_216_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 47104);
    Conv2D_216_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 47104);
    Add_219_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 88064);
    Add_219_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 88064);
    Conv2D_222_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_222_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_222_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_222_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_225_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1164032);
    Clip_225_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1164032);
    Conv2D_227_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_227_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_230_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1164032);
    Clip_230_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1164032);
    Conv2D_231_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_231_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_231_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 3840);
    Conv2D_231_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 3840);
    Add_234_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 44800);
    Add_234_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 44800);
    Conv2D_237_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_237_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_237_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_237_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_240_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Clip_240_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_242_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_242_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Clip_245_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Clip_245_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_246_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 245760);
    Conv2D_246_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 245760);
    Conv2D_246_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_246_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_249_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_249_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_249_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1000192);
    Conv2D_249_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1000192);
    Clip_252_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1327872);
    Clip_252_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1327872);
    Conv2D_253_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_253_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_253_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_253_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_253_out_0_0_0_Resize_428_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Resize_428_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 54272);
    Resize_428_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 54272);
    Resize_428_out_0_0_1_Add_429_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 119808);
    Resize_428_out_0_0_1_Add_429_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 119808);
    Add_429_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 918272);
    Add_429_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 918272);
    Conv2D_433_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_433_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_436_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_436_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_436_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Conv2D_436_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Clip_439_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_439_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_439_out_0_0_0_Resize_492_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Resize_492_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 787200);
    Resize_492_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 787200);
    Resize_492_out_0_0_1_Add_493_out_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 1049344);
    Resize_492_out_0_0_1_Add_493_out_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1049344);
    Add_493_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1573632);
    Add_493_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1573632);
    Conv2D_497_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_497_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_500_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_500_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_500_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_500_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Clip_503_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_503_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_505_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_505_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_508_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_508_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_508_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_508_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_511_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Clip_511_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_513_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_513_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_516_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_516_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_516_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_516_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Clip_519_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_519_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_521_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_521_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_524_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_524_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_524_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_524_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_527_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Clip_527_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_529_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_529_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_532_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_532_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_532_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_532_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Clip_535_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Clip_535_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_537_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_537_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_540_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_540_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_540_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1217536);
    Conv2D_540_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1217536);
    Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 2876416);
    Conv2D_540_out_0_0_0_Reshape_544_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2876416);
    Reshape_544_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 693248);
    Reshape_544_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 693248);
    Conv2D_552_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1522688);
    Conv2D_552_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1522688);
    Conv2D_555_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_555_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_555_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_555_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 250880);
    Conv2D_555_out_0_0_0_Reshape_559_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 250880);
    Reshape_559_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 168960);
    Reshape_559_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 168960);
    Conv2D_441_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_441_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_444_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_444_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_444_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_444_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_447_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Clip_447_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_449_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_449_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_452_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_452_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_452_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_452_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Clip_455_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_455_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_457_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_457_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_460_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_460_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_460_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_460_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_463_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Clip_463_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_465_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_465_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_468_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_468_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_468_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_468_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Clip_471_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Clip_471_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_473_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_473_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_476_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_476_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_476_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1522688);
    Conv2D_476_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1522688);
    Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_476_out_0_0_0_Reshape_480_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Reshape_480_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 417280);
    Reshape_480_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 417280);
    Conv2D_483_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_483_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_486_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_486_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_486_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_486_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 58368);
    Conv2D_486_out_0_0_0_Reshape_490_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 58368);
    Reshape_490_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 37888);
    Reshape_490_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 37888);
    Conv2D_257_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_257_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_260_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_260_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_260_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_260_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Clip_263_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Clip_263_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_265_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_265_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_268_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_268_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_268_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_268_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Clip_271_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Clip_271_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_273_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_273_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_276_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_276_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_276_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_276_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Clip_279_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Clip_279_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_281_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_281_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_284_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_284_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_284_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_284_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Clip_287_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Clip_287_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_289_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_289_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_292_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_292_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_292_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_292_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 113664);
    Conv2D_292_out_0_0_0_Reshape_296_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 113664);
    Reshape_296_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Reshape_296_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_299_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_299_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_302_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_302_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_302_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_302_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 80896);
    Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_302_out_0_0_0_Reshape_306_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Reshape_306_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 2560);
    Reshape_306_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2560);
    Conv2D_309_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_309_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_312_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_312_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_312_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_312_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_315_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 13312);
    Clip_315_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 13312);
    Conv2D_317_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_317_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_320_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_320_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_320_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_320_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Clip_323_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_323_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_325_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_325_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_328_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_328_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_328_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_328_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_331_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Clip_331_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_333_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_333_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_336_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_336_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_336_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_336_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Clip_339_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_339_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_341_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_341_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_344_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_344_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_344_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_344_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_347_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 21504);
    Clip_347_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 21504);
    Conv2D_349_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_349_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_352_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_352_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_352_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_352_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 74048);
    Conv2D_352_out_0_0_0_Reshape_356_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 74048);
    Reshape_356_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Reshape_356_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Conv2D_359_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_359_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_362_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_362_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_362_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 512);
    Conv2D_362_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 512);
    Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 1792);
    Conv2D_362_out_0_0_0_Reshape_366_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1792);
    Reshape_366_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 0);
    Reshape_366_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 0);
    Conv2D_369_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_369_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_372_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_372_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_372_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_372_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Clip_375_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_375_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_377_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_377_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_380_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_380_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_380_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_380_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_383_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Clip_383_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_385_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_385_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_388_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_388_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_388_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_388_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Clip_391_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_391_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_393_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_393_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_396_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_396_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_396_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_396_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_399_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Clip_399_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_401_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_401_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_404_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_404_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_404_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_404_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Clip_407_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 5120);
    Clip_407_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 5120);
    Conv2D_409_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_409_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_412_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_412_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_412_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 9216);
    Conv2D_412_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 9216);
    Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 15696);
    Conv2D_412_out_0_0_0_Reshape_416_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 15696);
    Reshape_416_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Reshape_416_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Concat_546_output_array.data = AI_PTR(g_network_activations_map[0] + 1522688);
    Concat_546_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1522688);
    Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 2627528);
    Concat_546_0_0_Transpose_550_out_0_QuantizeLinear_Input_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2627528);
    Transpose_550_out_0_QuantizeLinear_Input_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Transpose_550_out_0_QuantizeLinear_Input_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output_array.data = AI_PTR(g_network_activations_map[0] + 2419600);
    Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 2419600);
    Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 209920);
    Transpose_550_out_0_QuantizeLinear_Input_Transpose_0_0_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 209920);
    Conv2D_419_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_419_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 7168);
    Conv2D_422_out_0_scratch0_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_422_out_0_scratch0_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_422_out_0_output_array.data = AI_PTR(g_network_activations_map[0] + 1152);
    Conv2D_422_out_0_output_array.data_start = AI_PTR(g_network_activations_map[0] + 1152);
    Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array.data = AI_PTR(g_network_activations_map[0] + 640);
    Conv2D_422_out_0_0_0_Reshape_426_out_0_to_chfirst_conversion_output_array.data_start = AI_PTR(g_network_activations_map[0] + 640);
    Reshape_426_out_0_to_chfirst_output_array.data = AI_PTR(g_network_activations_map[0] + 800);
    Reshape_426_out_0_to_chfirst_output_array.data_start = AI_PTR(g_network_activations_map[0] + 800);
    Transpose_564_out_0_QuantizeLinear_Input_output_array.data = AI_PTR(g_network_activations_map[0] + 48128);
    Transpose_564_out_0_QuantizeLinear_Input_output_array.data_start = AI_PTR(g_network_activations_map[0] + 48128);
    Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array.data = AI_PTR(g_network_activations_map[0] + 102688);
    Transpose_564_out_0_QuantizeLinear_Input_Transpose_1_output_array.data_start = AI_PTR(g_network_activations_map[0] + 102688);
    return true;
  }
  AI_ERROR_TRAP(net_ctx, INIT_FAILED, NETWORK_ACTIVATIONS);
  return false;
}




/******************************************************************************/
AI_DECLARE_STATIC
ai_bool network_configure_weights(
  ai_network* net_ctx, const ai_network_params* params)
{
  AI_ASSERT(net_ctx)

  if (ai_platform_get_weights_map(g_network_weights_map, 1, params)) {
    /* Updating weights (byte) offsets */
    
    norm_shift_DequantizeLinear_Output_const_4D_array.format |= AI_FMT_FLAG_CONST;
    norm_shift_DequantizeLinear_Output_const_4D_array.data = AI_PTR(g_network_weights_map[0] + 0);
    norm_shift_DequantizeLinear_Output_const_4D_array.data_start = AI_PTR(g_network_weights_map[0] + 0);
    norm_scale_DequantizeLinear_Output_const_4D_array.format |= AI_FMT_FLAG_CONST;
    norm_scale_DequantizeLinear_Output_const_4D_array.data = AI_PTR(g_network_weights_map[0] + 4);
    norm_scale_DequantizeLinear_Output_const_4D_array.data_start = AI_PTR(g_network_weights_map[0] + 4);
    Identity_1_out_0_const_array.format |= AI_FMT_FLAG_CONST;
    Identity_1_out_0_const_array.data = AI_PTR(g_network_weights_map[0] + 8);
    Identity_1_out_0_const_array.data_start = AI_PTR(g_network_weights_map[0] + 8);
    Conv2D_9_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_9_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 109128);
    Conv2D_9_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 109128);
    Conv2D_9_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_9_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 112584);
    Conv2D_9_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 112584);
    Conv2D_14_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_14_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 112712);
    Conv2D_14_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 112712);
    Conv2D_14_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_14_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 113864);
    Conv2D_14_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 113864);
    Conv2D_18_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_18_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 113992);
    Conv2D_18_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 113992);
    Conv2D_18_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_18_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 116040);
    Conv2D_18_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 116040);
    Conv2D_21_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_21_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 116104);
    Conv2D_21_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 116104);
    Conv2D_21_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_21_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 122248);
    Conv2D_21_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 122248);
    Conv2D_26_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_26_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 122632);
    Conv2D_26_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 122632);
    Conv2D_26_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_26_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 126088);
    Conv2D_26_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 126088);
    Conv2D_30_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_30_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 126472);
    Conv2D_30_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 126472);
    Conv2D_30_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_30_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 135688);
    Conv2D_30_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 135688);
    Conv2D_33_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_33_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 135784);
    Conv2D_33_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 135784);
    Conv2D_33_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_33_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 149608);
    Conv2D_33_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 149608);
    Conv2D_38_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_38_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 150184);
    Conv2D_38_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 150184);
    Conv2D_38_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_38_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 155368);
    Conv2D_38_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 155368);
    Conv2D_42_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_42_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 155944);
    Conv2D_42_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 155944);
    Conv2D_42_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_42_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 169768);
    Conv2D_42_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 169768);
    Conv2D_48_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_48_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 169864);
    Conv2D_48_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 169864);
    Conv2D_48_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_48_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 183688);
    Conv2D_48_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 183688);
    Conv2D_53_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_53_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 184264);
    Conv2D_53_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 184264);
    Conv2D_53_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_53_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 189448);
    Conv2D_53_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 189448);
    Conv2D_57_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_57_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 190024);
    Conv2D_57_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 190024);
    Conv2D_57_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_57_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 208456);
    Conv2D_57_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 208456);
    Conv2D_60_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_60_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 208584);
    Conv2D_60_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 208584);
    Conv2D_60_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_60_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 233160);
    Conv2D_60_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 233160);
    Conv2D_65_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_65_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 233928);
    Conv2D_65_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 233928);
    Conv2D_65_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_65_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 240840);
    Conv2D_65_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 240840);
    Conv2D_69_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_69_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 241608);
    Conv2D_69_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 241608);
    Conv2D_69_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_69_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 266184);
    Conv2D_69_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 266184);
    Conv2D_75_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_75_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 266312);
    Conv2D_75_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 266312);
    Conv2D_75_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_75_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 290888);
    Conv2D_75_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 290888);
    Conv2D_80_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_80_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 291656);
    Conv2D_80_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 291656);
    Conv2D_80_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_80_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 298568);
    Conv2D_80_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 298568);
    Conv2D_84_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_84_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 299336);
    Conv2D_84_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 299336);
    Conv2D_84_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_84_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 323912);
    Conv2D_84_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 323912);
    Conv2D_90_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_90_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 324040);
    Conv2D_90_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 324040);
    Conv2D_90_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_90_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 340424);
    Conv2D_90_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 340424);
    Conv2D_93_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_93_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 340936);
    Conv2D_93_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 340936);
    Conv2D_93_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_93_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 365512);
    Conv2D_93_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 365512);
    Conv2D_98_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_98_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 366280);
    Conv2D_98_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 366280);
    Conv2D_98_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_98_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 373192);
    Conv2D_98_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 373192);
    Conv2D_102_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_102_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 373960);
    Conv2D_102_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 373960);
    Conv2D_102_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_102_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 423112);
    Conv2D_102_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 423112);
    Conv2D_105_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_105_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 423368);
    Conv2D_105_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 423368);
    Conv2D_105_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_105_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 521672);
    Conv2D_105_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 521672);
    Conv2D_110_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_110_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 523208);
    Conv2D_110_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 523208);
    Conv2D_110_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_110_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 537032);
    Conv2D_110_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 537032);
    Conv2D_114_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_114_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 538568);
    Conv2D_114_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 538568);
    Conv2D_114_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_114_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 636872);
    Conv2D_114_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 636872);
    Conv2D_120_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_120_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 637128);
    Conv2D_120_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 637128);
    Conv2D_120_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_120_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 735432);
    Conv2D_120_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 735432);
    Conv2D_125_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_125_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 736968);
    Conv2D_125_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 736968);
    Conv2D_125_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_125_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 750792);
    Conv2D_125_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 750792);
    Conv2D_129_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_129_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 752328);
    Conv2D_129_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 752328);
    Conv2D_129_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_129_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 850632);
    Conv2D_129_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 850632);
    Conv2D_135_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_135_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 850888);
    Conv2D_135_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 850888);
    Conv2D_135_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_135_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 949192);
    Conv2D_135_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 949192);
    Conv2D_140_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_140_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 950728);
    Conv2D_140_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 950728);
    Conv2D_140_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_140_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 964552);
    Conv2D_140_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 964552);
    Conv2D_144_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_144_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 966088);
    Conv2D_144_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 966088);
    Conv2D_144_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_144_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1064392);
    Conv2D_144_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1064392);
    Conv2D_150_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_150_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1064648);
    Conv2D_150_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1064648);
    Conv2D_150_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_150_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1162952);
    Conv2D_150_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1162952);
    Conv2D_155_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_155_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1164488);
    Conv2D_155_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1164488);
    Conv2D_155_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_155_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1178312);
    Conv2D_155_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1178312);
    Conv2D_159_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_159_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1179848);
    Conv2D_159_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1179848);
    Conv2D_159_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_159_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1327304);
    Conv2D_159_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1327304);
    Conv2D_162_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_162_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1327688);
    Conv2D_162_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1327688);
    Conv2D_162_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_162_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1548872);
    Conv2D_162_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1548872);
    Conv2D_167_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_167_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1551176);
    Conv2D_167_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1551176);
    Conv2D_167_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_167_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1571912);
    Conv2D_167_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1571912);
    Conv2D_171_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_171_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1574216);
    Conv2D_171_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1574216);
    Conv2D_171_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_171_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 1795400);
    Conv2D_171_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 1795400);
    Conv2D_177_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_177_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 1795784);
    Conv2D_177_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 1795784);
    Conv2D_177_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_177_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2016968);
    Conv2D_177_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2016968);
    Conv2D_182_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_182_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2019272);
    Conv2D_182_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2019272);
    Conv2D_182_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_182_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2040008);
    Conv2D_182_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2040008);
    Conv2D_186_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_186_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2042312);
    Conv2D_186_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2042312);
    Conv2D_186_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_186_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2263496);
    Conv2D_186_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2263496);
    Conv2D_192_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_192_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2263880);
    Conv2D_192_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2263880);
    Conv2D_192_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_192_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2313032);
    Conv2D_192_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2313032);
    Conv2D_195_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_195_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2313544);
    Conv2D_195_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2313544);
    Conv2D_195_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_195_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2534728);
    Conv2D_195_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2534728);
    Conv2D_200_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_200_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2537032);
    Conv2D_200_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2537032);
    Conv2D_200_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_200_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2557768);
    Conv2D_200_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2557768);
    Conv2D_204_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_204_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2560072);
    Conv2D_204_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2560072);
    Conv2D_204_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_204_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 2928712);
    Conv2D_204_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 2928712);
    Conv2D_207_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_207_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 2929352);
    Conv2D_207_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 2929352);
    Conv2D_207_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_207_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 3543752);
    Conv2D_207_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 3543752);
    Conv2D_212_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_212_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 3547592);
    Conv2D_212_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 3547592);
    Conv2D_212_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_212_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 3582152);
    Conv2D_212_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 3582152);
    Conv2D_216_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_216_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 3585992);
    Conv2D_216_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 3585992);
    Conv2D_216_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_216_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 4200392);
    Conv2D_216_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 4200392);
    Conv2D_222_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_222_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 4201032);
    Conv2D_222_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 4201032);
    Conv2D_222_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_222_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 4815432);
    Conv2D_222_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 4815432);
    Conv2D_227_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_227_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 4819272);
    Conv2D_227_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 4819272);
    Conv2D_227_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_227_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 4853832);
    Conv2D_227_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 4853832);
    Conv2D_231_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_231_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 4857672);
    Conv2D_231_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 4857672);
    Conv2D_231_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_231_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 5472072);
    Conv2D_231_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 5472072);
    Conv2D_237_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_237_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 5472712);
    Conv2D_237_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 5472712);
    Conv2D_237_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_237_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 6087112);
    Conv2D_237_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 6087112);
    Conv2D_242_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_242_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 6090952);
    Conv2D_242_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 6090952);
    Conv2D_242_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_242_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 6125512);
    Conv2D_242_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 6125512);
    Conv2D_246_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_246_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 6129352);
    Conv2D_246_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 6129352);
    Conv2D_246_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_246_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 7358152);
    Conv2D_246_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 7358152);
    Conv2D_249_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_249_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 7359432);
    Conv2D_249_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 7359432);
    Conv2D_249_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_249_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 8997832);
    Conv2D_249_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 8997832);
    Conv2D_253_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_253_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9002952);
    Conv2D_253_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9002952);
    Conv2D_253_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_253_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9658312);
    Conv2D_253_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9658312);
    Conv2D_433_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_433_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9658824);
    Conv2D_433_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9658824);
    Conv2D_433_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_433_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9663432);
    Conv2D_433_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9663432);
    Conv2D_436_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_436_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9663944);
    Conv2D_436_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9663944);
    Conv2D_436_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_436_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9729480);
    Conv2D_436_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9729480);
    Conv2D_497_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_497_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9729992);
    Conv2D_497_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9729992);
    Conv2D_497_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_497_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9734600);
    Conv2D_497_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9734600);
    Conv2D_500_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_500_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9735112);
    Conv2D_500_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9735112);
    Conv2D_500_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_500_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9800648);
    Conv2D_500_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9800648);
    Conv2D_505_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_505_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9801160);
    Conv2D_505_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9801160);
    Conv2D_505_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_505_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9805768);
    Conv2D_505_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9805768);
    Conv2D_508_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_508_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9806280);
    Conv2D_508_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9806280);
    Conv2D_508_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_508_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9871816);
    Conv2D_508_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9871816);
    Conv2D_513_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_513_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9872328);
    Conv2D_513_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9872328);
    Conv2D_513_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_513_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9876936);
    Conv2D_513_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9876936);
    Conv2D_516_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_516_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9877448);
    Conv2D_516_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9877448);
    Conv2D_516_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_516_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9942984);
    Conv2D_516_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9942984);
    Conv2D_521_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_521_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9943496);
    Conv2D_521_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9943496);
    Conv2D_521_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_521_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 9948104);
    Conv2D_521_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 9948104);
    Conv2D_524_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_524_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 9948616);
    Conv2D_524_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 9948616);
    Conv2D_524_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_524_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10014152);
    Conv2D_524_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10014152);
    Conv2D_529_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_529_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10014664);
    Conv2D_529_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10014664);
    Conv2D_529_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_529_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10019272);
    Conv2D_529_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10019272);
    Conv2D_532_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_532_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10019784);
    Conv2D_532_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10019784);
    Conv2D_532_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_532_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10085320);
    Conv2D_532_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10085320);
    Conv2D_537_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_537_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10085832);
    Conv2D_537_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10085832);
    Conv2D_537_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_537_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10090440);
    Conv2D_537_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10090440);
    Conv2D_540_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_540_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10090952);
    Conv2D_540_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10090952);
    Conv2D_540_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_540_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10298312);
    Conv2D_540_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10298312);
    Conv2D_552_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_552_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10299932);
    Conv2D_552_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10299932);
    Conv2D_552_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_552_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10304540);
    Conv2D_552_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10304540);
    Conv2D_555_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_555_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10305052);
    Conv2D_555_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10305052);
    Conv2D_555_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_555_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10315292);
    Conv2D_555_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10315292);
    Conv2D_441_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_441_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10315372);
    Conv2D_441_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10315372);
    Conv2D_441_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_441_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10319980);
    Conv2D_441_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10319980);
    Conv2D_444_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_444_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10320492);
    Conv2D_444_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10320492);
    Conv2D_444_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_444_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10386028);
    Conv2D_444_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10386028);
    Conv2D_449_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_449_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10386540);
    Conv2D_449_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10386540);
    Conv2D_449_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_449_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10391148);
    Conv2D_449_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10391148);
    Conv2D_452_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_452_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10391660);
    Conv2D_452_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10391660);
    Conv2D_452_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_452_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10457196);
    Conv2D_452_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10457196);
    Conv2D_457_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_457_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10457708);
    Conv2D_457_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10457708);
    Conv2D_457_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_457_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10462316);
    Conv2D_457_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10462316);
    Conv2D_460_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_460_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10462828);
    Conv2D_460_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10462828);
    Conv2D_460_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_460_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10528364);
    Conv2D_460_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10528364);
    Conv2D_465_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_465_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10528876);
    Conv2D_465_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10528876);
    Conv2D_465_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_465_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10533484);
    Conv2D_465_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10533484);
    Conv2D_468_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_468_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10533996);
    Conv2D_468_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10533996);
    Conv2D_468_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_468_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10599532);
    Conv2D_468_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10599532);
    Conv2D_473_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_473_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10600044);
    Conv2D_473_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10600044);
    Conv2D_473_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_473_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10604652);
    Conv2D_473_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10604652);
    Conv2D_476_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_476_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10605164);
    Conv2D_476_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10605164);
    Conv2D_476_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_476_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10812524);
    Conv2D_476_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10812524);
    Conv2D_483_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_483_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10814144);
    Conv2D_483_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10814144);
    Conv2D_483_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_483_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10818752);
    Conv2D_483_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10818752);
    Conv2D_486_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_486_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10819264);
    Conv2D_486_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10819264);
    Conv2D_486_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_486_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10829504);
    Conv2D_486_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10829504);
    Conv2D_257_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_257_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10829584);
    Conv2D_257_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10829584);
    Conv2D_257_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_257_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10834192);
    Conv2D_257_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10834192);
    Conv2D_260_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_260_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10834704);
    Conv2D_260_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10834704);
    Conv2D_260_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_260_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10900240);
    Conv2D_260_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10900240);
    Conv2D_265_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_265_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10900752);
    Conv2D_265_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10900752);
    Conv2D_265_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_265_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10905360);
    Conv2D_265_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10905360);
    Conv2D_268_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_268_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10905872);
    Conv2D_268_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10905872);
    Conv2D_268_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_268_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10971408);
    Conv2D_268_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10971408);
    Conv2D_273_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_273_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10971920);
    Conv2D_273_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10971920);
    Conv2D_273_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_273_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 10976528);
    Conv2D_273_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 10976528);
    Conv2D_276_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_276_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 10977040);
    Conv2D_276_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 10977040);
    Conv2D_276_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_276_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11042576);
    Conv2D_276_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11042576);
    Conv2D_281_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_281_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11043088);
    Conv2D_281_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11043088);
    Conv2D_281_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_281_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11047696);
    Conv2D_281_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11047696);
    Conv2D_284_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_284_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11048208);
    Conv2D_284_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11048208);
    Conv2D_284_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_284_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11113744);
    Conv2D_284_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11113744);
    Conv2D_289_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_289_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11114256);
    Conv2D_289_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11114256);
    Conv2D_289_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_289_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11118864);
    Conv2D_289_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11118864);
    Conv2D_292_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_292_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11119376);
    Conv2D_292_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11119376);
    Conv2D_292_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_292_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11326736);
    Conv2D_292_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11326736);
    Conv2D_299_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_299_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11328356);
    Conv2D_299_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11328356);
    Conv2D_299_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_299_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11332964);
    Conv2D_299_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11332964);
    Conv2D_302_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_302_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11333476);
    Conv2D_302_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11333476);
    Conv2D_302_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_302_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11343716);
    Conv2D_302_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11343716);
    Conv2D_309_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_309_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11343796);
    Conv2D_309_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11343796);
    Conv2D_309_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_309_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11348404);
    Conv2D_309_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11348404);
    Conv2D_312_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_312_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11348916);
    Conv2D_312_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11348916);
    Conv2D_312_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_312_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11414452);
    Conv2D_312_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11414452);
    Conv2D_317_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_317_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11414964);
    Conv2D_317_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11414964);
    Conv2D_317_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_317_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11419572);
    Conv2D_317_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11419572);
    Conv2D_320_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_320_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11420084);
    Conv2D_320_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11420084);
    Conv2D_320_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_320_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11485620);
    Conv2D_320_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11485620);
    Conv2D_325_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_325_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11486132);
    Conv2D_325_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11486132);
    Conv2D_325_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_325_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11490740);
    Conv2D_325_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11490740);
    Conv2D_328_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_328_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11491252);
    Conv2D_328_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11491252);
    Conv2D_328_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_328_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11556788);
    Conv2D_328_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11556788);
    Conv2D_333_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_333_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11557300);
    Conv2D_333_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11557300);
    Conv2D_333_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_333_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11561908);
    Conv2D_333_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11561908);
    Conv2D_336_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_336_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11562420);
    Conv2D_336_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11562420);
    Conv2D_336_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_336_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11627956);
    Conv2D_336_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11627956);
    Conv2D_341_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_341_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11628468);
    Conv2D_341_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11628468);
    Conv2D_341_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_341_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11633076);
    Conv2D_341_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11633076);
    Conv2D_344_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_344_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11633588);
    Conv2D_344_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11633588);
    Conv2D_344_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_344_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11699124);
    Conv2D_344_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11699124);
    Conv2D_349_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_349_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11699636);
    Conv2D_349_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11699636);
    Conv2D_349_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_349_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11704244);
    Conv2D_349_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11704244);
    Conv2D_352_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_352_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11704756);
    Conv2D_352_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11704756);
    Conv2D_352_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_352_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11912116);
    Conv2D_352_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11912116);
    Conv2D_359_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_359_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11913736);
    Conv2D_359_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11913736);
    Conv2D_359_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_359_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11918344);
    Conv2D_359_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11918344);
    Conv2D_362_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_362_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11918856);
    Conv2D_362_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11918856);
    Conv2D_362_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_362_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11929096);
    Conv2D_362_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11929096);
    Conv2D_369_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_369_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11929176);
    Conv2D_369_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11929176);
    Conv2D_369_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_369_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11933784);
    Conv2D_369_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11933784);
    Conv2D_372_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_372_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 11934296);
    Conv2D_372_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 11934296);
    Conv2D_372_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_372_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 11999832);
    Conv2D_372_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 11999832);
    Conv2D_377_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_377_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12000344);
    Conv2D_377_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12000344);
    Conv2D_377_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_377_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12004952);
    Conv2D_377_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12004952);
    Conv2D_380_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_380_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12005464);
    Conv2D_380_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12005464);
    Conv2D_380_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_380_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12071000);
    Conv2D_380_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12071000);
    Conv2D_385_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_385_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12071512);
    Conv2D_385_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12071512);
    Conv2D_385_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_385_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12076120);
    Conv2D_385_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12076120);
    Conv2D_388_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_388_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12076632);
    Conv2D_388_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12076632);
    Conv2D_388_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_388_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12142168);
    Conv2D_388_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12142168);
    Conv2D_393_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_393_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12142680);
    Conv2D_393_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12142680);
    Conv2D_393_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_393_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12147288);
    Conv2D_393_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12147288);
    Conv2D_396_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_396_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12147800);
    Conv2D_396_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12147800);
    Conv2D_396_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_396_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12213336);
    Conv2D_396_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12213336);
    Conv2D_401_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_401_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12213848);
    Conv2D_401_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12213848);
    Conv2D_401_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_401_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12218456);
    Conv2D_401_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12218456);
    Conv2D_404_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_404_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12218968);
    Conv2D_404_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12218968);
    Conv2D_404_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_404_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12284504);
    Conv2D_404_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12284504);
    Conv2D_409_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_409_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12285016);
    Conv2D_409_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12285016);
    Conv2D_409_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_409_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12289624);
    Conv2D_409_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12289624);
    Conv2D_412_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_412_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12290136);
    Conv2D_412_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12290136);
    Conv2D_412_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_412_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12497496);
    Conv2D_412_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12497496);
    Conv2D_419_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_419_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12499116);
    Conv2D_419_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12499116);
    Conv2D_419_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_419_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12503724);
    Conv2D_419_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12503724);
    Conv2D_422_out_0_weights_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_422_out_0_weights_array.data = AI_PTR(g_network_weights_map[0] + 12504236);
    Conv2D_422_out_0_weights_array.data_start = AI_PTR(g_network_weights_map[0] + 12504236);
    Conv2D_422_out_0_bias_array.format |= AI_FMT_FLAG_CONST;
    Conv2D_422_out_0_bias_array.data = AI_PTR(g_network_weights_map[0] + 12514476);
    Conv2D_422_out_0_bias_array.data_start = AI_PTR(g_network_weights_map[0] + 12514476);
    return true;
  }
  AI_ERROR_TRAP(net_ctx, INIT_FAILED, NETWORK_WEIGHTS);
  return false;
}


/**  PUBLIC APIs SECTION  *****************************************************/



AI_DEPRECATED
AI_API_ENTRY
ai_bool ai_network_get_info(
  ai_handle network, ai_network_report* report)
{
  ai_network* net_ctx = AI_NETWORK_ACQUIRE_CTX(network);

  if (report && net_ctx)
  {
    ai_network_report r = {
      .model_name        = AI_NETWORK_MODEL_NAME,
      .model_signature   = AI_NETWORK_MODEL_SIGNATURE,
      .model_datetime    = AI_TOOLS_DATE_TIME,
      
      .compile_datetime  = AI_TOOLS_COMPILE_TIME,
      
      .runtime_revision  = ai_platform_runtime_get_revision(),
      .runtime_version   = ai_platform_runtime_get_version(),

      .tool_revision     = AI_TOOLS_REVISION_ID,
      .tool_version      = {AI_TOOLS_VERSION_MAJOR, AI_TOOLS_VERSION_MINOR,
                            AI_TOOLS_VERSION_MICRO, 0x0},
      .tool_api_version  = AI_STRUCT_INIT,

      .api_version            = ai_platform_api_get_version(),
      .interface_api_version  = ai_platform_interface_api_get_version(),
      
      .n_macc            = 638041785,
      .n_inputs          = 0,
      .inputs            = NULL,
      .n_outputs         = 0,
      .outputs           = NULL,
      .params            = AI_STRUCT_INIT,
      .activations       = AI_STRUCT_INIT,
      .n_nodes           = 0,
      .signature         = 0x99f074f9,
    };

    if (!ai_platform_api_get_network_report(network, &r)) return false;

    *report = r;
    return true;
  }
  return false;
}



AI_API_ENTRY
ai_bool ai_network_get_report(
  ai_handle network, ai_network_report* report)
{
  ai_network* net_ctx = AI_NETWORK_ACQUIRE_CTX(network);

  if (report && net_ctx)
  {
    ai_network_report r = {
      .model_name        = AI_NETWORK_MODEL_NAME,
      .model_signature   = AI_NETWORK_MODEL_SIGNATURE,
      .model_datetime    = AI_TOOLS_DATE_TIME,
      
      .compile_datetime  = AI_TOOLS_COMPILE_TIME,
      
      .runtime_revision  = ai_platform_runtime_get_revision(),
      .runtime_version   = ai_platform_runtime_get_version(),

      .tool_revision     = AI_TOOLS_REVISION_ID,
      .tool_version      = {AI_TOOLS_VERSION_MAJOR, AI_TOOLS_VERSION_MINOR,
                            AI_TOOLS_VERSION_MICRO, 0x0},
      .tool_api_version  = AI_STRUCT_INIT,

      .api_version            = ai_platform_api_get_version(),
      .interface_api_version  = ai_platform_interface_api_get_version(),
      
      .n_macc            = 638041785,
      .n_inputs          = 0,
      .inputs            = NULL,
      .n_outputs         = 0,
      .outputs           = NULL,
      .map_signature     = AI_MAGIC_SIGNATURE,
      .map_weights       = AI_STRUCT_INIT,
      .map_activations   = AI_STRUCT_INIT,
      .n_nodes           = 0,
      .signature         = 0x99f074f9,
    };

    if (!ai_platform_api_get_network_report(network, &r)) return false;

    *report = r;
    return true;
  }
  return false;
}


AI_API_ENTRY
ai_error ai_network_get_error(ai_handle network)
{
  return ai_platform_network_get_error(network);
}


AI_API_ENTRY
ai_error ai_network_create(
  ai_handle* network, const ai_buffer* network_config)
{
  return ai_platform_network_create(
    network, network_config, 
    AI_CONTEXT_OBJ(&AI_NET_OBJ_INSTANCE),
    AI_TOOLS_API_VERSION_MAJOR, AI_TOOLS_API_VERSION_MINOR, AI_TOOLS_API_VERSION_MICRO);
}


AI_API_ENTRY
ai_error ai_network_create_and_init(
  ai_handle* network, const ai_handle activations[], const ai_handle weights[])
{
  ai_error err;
  ai_network_params params;

  err = ai_network_create(network, AI_NETWORK_DATA_CONFIG);
  if (err.type != AI_ERROR_NONE) {
    return err;
  }
  
  if (ai_network_data_params_get(&params) != true) {
    err = ai_network_get_error(*network);
    return err;
  }
#if defined(AI_NETWORK_DATA_ACTIVATIONS_COUNT)
  /* set the addresses of the activations buffers */
  for (ai_u16 idx=0; activations && idx<params.map_activations.size; idx++) {
    AI_BUFFER_ARRAY_ITEM_SET_ADDRESS(&params.map_activations, idx, activations[idx]);
  }
#endif
#if defined(AI_NETWORK_DATA_WEIGHTS_COUNT)
  /* set the addresses of the weight buffers */
  for (ai_u16 idx=0; weights && idx<params.map_weights.size; idx++) {
    AI_BUFFER_ARRAY_ITEM_SET_ADDRESS(&params.map_weights, idx, weights[idx]);
  }
#endif
  if (ai_network_init(*network, &params) != true) {
    err = ai_network_get_error(*network);
  }
  return err;
}


AI_API_ENTRY
ai_buffer* ai_network_inputs_get(ai_handle network, ai_u16 *n_buffer)
{
  if (network == AI_HANDLE_NULL) {
    network = (ai_handle)&AI_NET_OBJ_INSTANCE;
    AI_NETWORK_OBJ(network)->magic = AI_MAGIC_CONTEXT_TOKEN;
  }
  return ai_platform_inputs_get(network, n_buffer);
}


AI_API_ENTRY
ai_buffer* ai_network_outputs_get(ai_handle network, ai_u16 *n_buffer)
{
  if (network == AI_HANDLE_NULL) {
    network = (ai_handle)&AI_NET_OBJ_INSTANCE;
    AI_NETWORK_OBJ(network)->magic = AI_MAGIC_CONTEXT_TOKEN;
  }
  return ai_platform_outputs_get(network, n_buffer);
}


AI_API_ENTRY
ai_handle ai_network_destroy(ai_handle network)
{
  return ai_platform_network_destroy(network);
}


AI_API_ENTRY
ai_bool ai_network_init(
  ai_handle network, const ai_network_params* params)
{
  ai_network* net_ctx = AI_NETWORK_OBJ(ai_platform_network_init(network, params));
  ai_bool ok = true;

  if (!net_ctx) return false;
  ok &= network_configure_weights(net_ctx, params);
  ok &= network_configure_activations(net_ctx, params);

  ok &= ai_platform_network_post_init(network);

  return ok;
}


AI_API_ENTRY
ai_i32 ai_network_run(
  ai_handle network, const ai_buffer* input, ai_buffer* output)
{
  return ai_platform_network_process(network, input, output);
}


AI_API_ENTRY
ai_i32 ai_network_forward(ai_handle network, const ai_buffer* input)
{
  return ai_platform_network_process(network, input, NULL);
}



#undef AI_NETWORK_MODEL_SIGNATURE
#undef AI_NET_OBJ_INSTANCE
#undef AI_TOOLS_DATE_TIME
#undef AI_TOOLS_COMPILE_TIME

