 /**
 ******************************************************************************
 * @file    crop_img.c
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
#include "crop_img.h"
#include <assert.h>

/**
 * @brief Bilinear rescale from an RGB565 or M8G8 source to an RGB565 or RGB888 image.
 *
 * Supported source formats (selected by src_format):
 *   IMG_SRC_FMT_RGB565 : RGB565, 2 bytes per pixel, low byte first
 *                        (DCMIPP frame buffer).
 *   IMG_SRC_FMT_M8G8   : M8G8 / MONO Y8-G8, 1 byte per pixel grayscale
 *                        (DCMIPP frame buffer). The gray sample is decoded
 *                        into R=G=B so the 3-channel model input is filled.
 *
 * Destination:
 *   dst_bpp=2 : RGB565 packed output (display path, unchanged behaviour).
 *   dst_bpp=3 : RGB888 output, HWC interleaved, one uint8 per channel
 *               (ready to be written straight into the X-CUBE-AI input
 *               buffer, e.g. data_ins[0] of a 256x256x3 uint8 model).
 *
 * For RGB565 the 5/6-bit to 8-bit channel expansion uses (v << 3) | (v >> 2)
 * style bit replication instead of a division: worst case error is 1 LSB.
 */
void img_crop(uint8_t *src_img, uint8_t *dst_img, const uint32_t src_width, const uint32_t src_height,
              const uint32_t src_bpp, const uint16_t dst_width, const uint16_t dst_height,
              const uint16_t dst_bpp, const img_src_format_t src_format)
{
  assert(src_img != NULL);
  assert(dst_img != NULL);
  assert((src_format == IMG_SRC_FMT_RGB565) || (src_format == IMG_SRC_FMT_M8G8));
  assert(((src_format == IMG_SRC_FMT_RGB565) && (src_bpp == 2U)) ||
         ((src_format == IMG_SRC_FMT_M8G8)   && (src_bpp == 1U)));
  assert((dst_bpp == 2U) || (dst_bpp == 3U));
  assert((src_width != 0U) && (src_height != 0U));
  assert((dst_width != 0U) && (dst_height != 0U));

  /* The DCMIPP DMA writes each line at a hardware-enforced pitch: CMW_CAMERA_SetPipe()
   * rounds (output_width * output_bpp) UP to a multiple of 32
   * (cmw_camera.c: PixelPipePitch = (n + 31) & ~31, "Hardware constraint").
   * Reading rows with src_width * src_bpp instead of that real pitch shifts
   * every successive line and produces a diagonal "torn" image. Derive the
   * SAME 32-byte-aligned pitch here so row y is sampled from
   * src_img + y * real_pitch, exactly where the DMA placed it. */
  const uint32_t src_stride = ((src_width * src_bpp + 31U) & ~31U);
  const uint32_t dst_stride = (uint32_t)dst_width * dst_bpp;

  /* Fixed-point (Q16.16) source step per destination pixel. */
  const uint32_t x_step = (src_width << 16) / dst_width;
  const uint32_t y_step = (src_height << 16) / dst_height;

  for (uint32_t y = 0U; y < dst_height; ++y)
  {
    /* Map pixel centers with Q16 coordinates and clamp at image edges. */
    int32_t sy = (int32_t)(y * y_step + y_step / 2U) - 32768;
    if (sy < 0) sy = 0;
    if ((uint32_t)sy > ((src_height - 1U) << 16)) sy = (int32_t)((src_height - 1U) << 16);

    const uint32_t y0 = (uint32_t)sy >> 16;
    const uint32_t y1 = (y0 + 1U < src_height) ? y0 + 1U : y0;
    const uint32_t fy = ((uint32_t)sy >> 8) & 255U;
    const uint32_t wy0 = 256U - fy;
    const uint8_t *row0 = src_img + (size_t)y0 * src_stride;
    const uint8_t *row1 = src_img + (size_t)y1 * src_stride;
    uint8_t *pOut = dst_img + (size_t)y * dst_stride;

    for (uint32_t x = 0U; x < dst_width; ++x)
    {
      int32_t sx = (int32_t)(x * x_step + x_step / 2U) - 32768;
      if (sx < 0) sx = 0;
      if ((uint32_t)sx > ((src_width - 1U) << 16))
        sx = (int32_t)((src_width - 1U) << 16);

      const uint32_t x0 = (uint32_t)sx >> 16;
      const uint32_t x1 = (x0 + 1U < src_width) ? x0 + 1U : x0;
      const uint32_t fx = ((uint32_t)sx >> 8) & 255U;
      const uint32_t wx0 = 256U - fx;

      if (src_format == IMG_SRC_FMT_M8G8)
      {
        /* M8G8: one gray byte per pixel. Bilinear on the single gray plane. */
        const uint32_t g00 = row0[x0];
        const uint32_t g01 = row0[x1];
        const uint32_t g10 = row1[x0];
        const uint32_t g11 = row1[x1];
        const uint32_t g = (((g00 * wx0 + g01 * fx) * wy0 +
                             (g10 * wx0 + g11 * fx) * fy + 32768U) >> 16);

        if (dst_bpp == 3U)
        {
          /* RGB888, HWC interleaved: replicate gray to R/G/B. */
          pOut[3U * x]      = (uint8_t)g;
          pOut[3U * x + 1U] = (uint8_t)g;
          pOut[3U * x + 2U] = (uint8_t)g;
        }
        else
        {
          const uint16_t pixel = (uint16_t)(((g >> 3) << 11) | ((g >> 2) << 5) | (g >> 3));
          pOut[2U * x]      = (uint8_t)pixel;
          pOut[2U * x + 1U] = (uint8_t)(pixel >> 8);
        }
      }
      else
      {
        /* RGB565: 2 bytes per pixel, low byte first. */
        const uint32_t a00 = 2U * x0;
        const uint32_t a01 = 2U * x1;

        const uint32_t p00 = row0[a00]     | ((uint32_t)row0[a00 + 1U] << 8);
        const uint32_t p01 = row0[a01]     | ((uint32_t)row0[a01 + 1U] << 8);
        const uint32_t p10 = row1[a00]     | ((uint32_t)row1[a00 + 1U] << 8);
        const uint32_t p11 = row1[a01]     | ((uint32_t)row1[a01 + 1U] << 8);

        /* Bilinear on the R5/G6/B5 planes separately (max term ~16.5M, fits u32). */
        const uint32_t r = (((p00 >> 11)         * wx0 + (p01 >> 11)         * fx) * wy0 +
                            ((p10 >> 11)         * wx0 + (p11 >> 11)         * fx) * fy + 32768U) >> 16;
        const uint32_t g = ((((p00 >> 5) & 63U)  * wx0 + ((p01 >> 5) & 63U)  * fx) * wy0 +
                            (((p10 >> 5) & 63U)  * wx0 + ((p11 >> 5) & 63U)  * fx) * fy + 32768U) >> 16;
        const uint32_t b = (((p00 & 31U)         * wx0 + (p01 & 31U)         * fx) * wy0 +
                            ((p10 & 31U)         * wx0 + (p11 & 31U)         * fx) * fy + 32768U) >> 16;

        if (dst_bpp == 3U)
        {
          /* RGB888, HWC interleaved: direct model input layout. */
          pOut[3U * x]      = (uint8_t)((r << 3) | (r >> 2));   /* R5 -> R8 */
          pOut[3U * x + 1U] = (uint8_t)((g << 2) | (g >> 4));   /* G6 -> G8 */
          pOut[3U * x + 2U] = (uint8_t)((b << 3) | (b >> 2));   /* B5 -> B8 */
        }
        else
        {
          const uint16_t pixel = (uint16_t)((r << 11) | (g << 5) | b);
          pOut[2U * x]      = (uint8_t)pixel;
          pOut[2U * x + 1U] = (uint8_t)(pixel >> 8);
        }
      }
    }
  }
}
