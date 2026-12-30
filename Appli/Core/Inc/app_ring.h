/**
  ******************************************************************************
  * @file    app_ring.h
  * @brief   HyperRAM ring-buffer image log (stage 1: JPEG keyframe + detections).
  *
  * Memory map (HyperRAM is Normal non-cacheable, MPU region 7):
  *   0x90500000 .. 0x906AD000  3 x frame slots (SLOT_N=3, 832x704 Y8 each)
  *   0x906AD000 .. 0x906AF000  header: ctrl block + 256-entry index ring (8 KB)
  *   0x906AF000 .. 0x90800000  1,380,352 B circular data area
  *
  * Data area holds variable-size records back-to-back, wrapping around the
  * end of the data area when needed:
  *   [app_ring_rec_t 28B][app_ring_det_t * det_count][JPEG payload][0..3 pad]
  * Total length is 4-byte aligned; padding bytes are not covered by CRC.
  * A 256-entry index ring (offset/total_len/seq/ts_ms) describes the live
  * records; the oldest entry is evicted when the new record does not fit.
  *
  * All multi-byte fields are little-endian (Cortex-M55 native).  Layout is
  * mirrored byte-for-byte by Tools/replay_ring.py.
  ******************************************************************************
  */
#ifndef APP_RING_H
#define APP_RING_H

#include <stdint.h>
#include "od_pp_output_if.h"

/* --- fixed HyperRAM layout (must stay right after SLOT_N=3 frame slots) --- */
#define APP_RING_BASE_ADDR      0x906AD000UL
#define APP_RING_TOTAL_SIZE     0x00153000UL   /* 1,388,544 B, up to 0x90800000 */
#define APP_RING_HDR_SIZE       0x00002000UL   /* 8 KB: ctrl block + index ring */
#define APP_RING_DATA_ADDR      (APP_RING_BASE_ADDR + APP_RING_HDR_SIZE)
#define APP_RING_DATA_SIZE      (APP_RING_TOTAL_SIZE - APP_RING_HDR_SIZE) /* 0x151000 */

#define APP_RING_MAGIC          0x31525041UL   /* bytes 'A','P','R','1' in memory */
#define APP_RING_VERSION        1u
#define APP_RING_IDX_OFFSET     128u           /* byte offset of index array in header */
#define APP_RING_IDX_CAPACITY   256u           /* 256 * 16 B = 4 KB */
#define APP_RING_MAX_DET        5u             /* max detections stored per record */

/* record types */
#define APP_RING_TYPE_KEYFRAME  1u   /* JPEG keyframe + detection list */
#define APP_RING_TYPE_DET_ONLY  2u   /* detections only, no image (reserved) */
#define APP_RING_TYPE_H264_AU   3u   /* H.264 access unit (reserved, stage 3) */

/* record flags */
#define APP_RING_FLAG_COMMIT    0x01u

/* return codes */
#define APP_RING_OK             0
#define APP_RING_ERR_PARAM    (-1)
#define APP_RING_ERR_TOO_BIG  (-2)

/* Control block: 68 bytes. crc32 covers all preceding bytes. */
typedef struct __attribute__((packed)) {
  uint32_t magic;           /* APP_RING_MAGIC */
  uint16_t version;         /* APP_RING_VERSION */
  uint16_t hdr_size;        /* APP_RING_HDR_SIZE (0x2000) */
  uint32_t data_addr;       /* APP_RING_DATA_ADDR */
  uint32_t data_size;       /* APP_RING_DATA_SIZE */
  uint32_t idx_addr;        /* APP_RING_BASE_ADDR + APP_RING_IDX_OFFSET */
  uint32_t idx_capacity;    /* APP_RING_IDX_CAPACITY */
  uint32_t write_off;       /* next data-area offset to write (0..data_size-1) */
  uint32_t head;            /* oldest live index slot */
  uint32_t count;           /* live record count (0..idx_capacity) */
  uint32_t used;            /* bytes occupied in data area */
  uint32_t total_records;   /* monotonic count of appended records */
  uint32_t total_evicted;   /* records overwritten by wraparound */
  uint32_t total_dropped;   /* records refused (too big / invalid) */
  uint32_t wrapped;         /* times write pointer wrapped around data area */
  uint32_t last_seq;
  uint32_t last_ts_ms;
  uint32_t crc32;           /* CRC-32 over bytes [0, offsetof(crc32)) */
} app_ring_ctrl_t;

/* Record header: 28 bytes. */
typedef struct __attribute__((packed)) {
  uint32_t magic;           /* APP_RING_MAGIC */
  uint8_t  version;         /* APP_RING_VERSION */
  uint8_t  type;            /* APP_RING_TYPE_xxx */
  uint8_t  flags;           /* APP_RING_FLAG_COMMIT currently always set */
  uint8_t  det_count;       /* 0..APP_RING_MAX_DET */
  uint32_t seq;             /* frame sequence number */
  uint32_t ts_ms;           /* frame capture timestamp, HAL_GetTick() ms */
  uint32_t payload_len;     /* JPEG bytes (true length, trimmed at EOI) */
  uint16_t width;           /* FRAME_W (804) */
  uint16_t height;          /* FRAME_H (704) */
  uint32_t payload_crc32;   /* CRC-32 over det[det_count] + JPEG payload */
} app_ring_rec_t;

/* Detection item: 12 bytes. Coordinates/conf are normalized Q0.16 [0,1]. */
typedef struct __attribute__((packed)) {
  uint8_t  cls;             /* COCO class id 1..80 */
  uint8_t  flags;           /* reserved, 0 */
  uint16_t conf;            /* confidence Q0.16 */
  uint16_t cx;              /* box center x / width  */
  uint16_t cy;              /* box center y / height */
  uint16_t w;               /* box width  / width    */
  uint16_t h;               /* box height / height   */
} app_ring_det_t;

/* Index entry: 16 bytes. */
typedef struct __attribute__((packed)) {
  uint32_t offset;          /* start offset in data area */
  uint32_t total_len;       /* aligned record length in bytes */
  uint32_t seq;
  uint32_t ts_ms;
} app_ring_idx_t;

_Static_assert(sizeof(app_ring_ctrl_t) == 68, "ctrl block layout mismatch");
_Static_assert(sizeof(app_ring_rec_t) == 28, "record header layout mismatch");
_Static_assert(sizeof(app_ring_det_t) == 12, "detection item layout mismatch");
_Static_assert(sizeof(app_ring_idx_t) == 16, "index entry layout mismatch");

/* Reset/initialize the ring in HyperRAM (call once from MX_FREERTOS_Init). */
int app_ring_init(void);

/* Convert up to `n` float detections from the AI module into packed Q0.16
 * items (invalid entries skipped, coordinates clamped to [0,1]).
 * Returns the number of items written to dst (<= max_dst). */
uint32_t app_ring_pack_dets(const od_pp_outBuffer_t *src, uint32_t n,
                            app_ring_det_t *dst, uint32_t max_dst);

/* Append one JPEG keyframe record (+ optional detections).
 *   seq      : frame seq (monotonic, may be non-contiguous on dropped frames)
 *   ts_ms    : capture timestamp (HAL_GetTick at frame boundary)
 *   dets     : packed detections (may be NULL when ndet == 0)
 *   jpeg/len : JPEG stream, true length (SOI..EOI, no word padding)
 *   out_off/out_len : optional, receives record start offset and aligned length
 * Returns APP_RING_OK or a negative APP_RING_ERR_xxx code. */
int app_ring_append_jpeg(uint32_t seq, uint32_t ts_ms,
                         const app_ring_det_t *dets, uint32_t ndet,
                         const uint8_t *jpeg, uint32_t jpeg_len,
                         uint32_t *out_off, uint32_t *out_len);

/* Live control block (SRAM mirror of the HyperRAM copy). */
const app_ring_ctrl_t *app_ring_ctrl(void);

/* Write-then-read-back self-check results (debugger-visible).
 * g_ring_verify_last_bad: body-relative offset of the first bad byte in the
 * last append, or 0xFFFFFFFF when the last read-back matched. */
extern volatile uint32_t g_ring_verify_checks;
extern volatile uint32_t g_ring_verify_fails;
extern volatile uint32_t g_ring_verify_last_bad;

#endif /* APP_RING_H */
