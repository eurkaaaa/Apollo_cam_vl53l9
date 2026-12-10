 /**
 ******************************************************************************
 * @file    crop_img.h
 * @author  GPM Application Team
 *
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2024 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
#ifndef CROP_IMG
#define CROP_IMG

#include "arm_math.h"

/**
 * @brief Source pixel format of the frame buffer passed to img_crop().
 */
typedef enum
{
  IMG_SRC_FMT_RGB565 = 0U,  /*!< 2 bytes/pixel, packed R5G6B5, low byte first */
  IMG_SRC_FMT_M8G8   = 1U,  /*!< 1 byte/pixel, monochrome Y8/G8 (grayscale)   */
} img_src_format_t;

/**
 * @brief Bilinear crop/resize from an RGB565 or M8G8 frame buffer.
 * @param src_img    Source frame buffer.
 * @param dst_img    Destination buffer (RGB888 HWC when dst_bpp=3, RGB565 when dst_bpp=2).
 * @param src_width  Source width in pixels.
 * @param src_height Source height in pixels.
 * @param src_bpp    Source bytes per pixel (2 for RGB565, 1 for M8G8).
 * @param dst_width  Destination width in pixels.
 * @param dst_height Destination height in pixels.
 * @param dst_bpp    Destination bytes per pixel (2 or 3).
 * @param src_format Source pixel format selector.
 */
void img_crop(uint8_t *src_img, uint8_t *dst_img, const uint32_t src_width, const uint32_t src_height,
              const uint32_t src_bpp, const uint16_t dst_width, const uint16_t dst_height,
              const uint16_t dst_bpp, const img_src_format_t src_format);

#endif
