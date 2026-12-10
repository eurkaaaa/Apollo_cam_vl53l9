 /**
 ******************************************************************************
 * @file    app_config.h
 * @author  GPM Application Team
 *
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2023 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

#ifndef APP_CONFIG
#define APP_CONFIG

#include "arm_math_types.h"

/*Defines: CMW_MIRRORFLIP_NONE; CMW_MIRRORFLIP_FLIP; CMW_MIRRORFLIP_MIRROR; CMW_MIRRORFLIP_FLIP_MIRROR;*/
#define CAMERA_FLIP CMW_MIRRORFLIP_NONE

#define ASPECT_RATIO_CROP       (1) /* Crop both pipes to nn input aspect ratio; Original aspect ratio kept */
#define ASPECT_RATIO_FIT        (2) /* Resize both pipe to NN input aspect ratio; Original aspect ratio not kept */
#define ASPECT_RATIO_FULLSCREEN (3) /* Resize camera image to NN input size and display a maximized image. See Doc/Build-Options.md#aspect-ratio-mode */
#define ASPECT_RATIO_MODE ASPECT_RATIO_CROP

#define POSTPROCESS_TYPE                POSTPROCESS_OD_ST_SSD_UF

#define AI_OD_SSD_ST_PP_NB_CLASSES      (81)     /* 80 类 + 背景 */
#define AI_OD_SSD_ST_PP_TOTAL_DETECTIONS (6820)  /* 锚框数 = 输出1 的行数 */
#define AI_OD_SSD_ST_PP_MAX_BOXES_LIMIT (10)     /* 最多保留几个框 */
#define AI_OD_SSD_ST_PP_CONF_THRESHOLD  (0.5f)   /* 调试期可降到 0.3 观察 */
#define AI_OD_SSD_ST_PP_IOU_THRESHOLD   (0.5f)

#endif
