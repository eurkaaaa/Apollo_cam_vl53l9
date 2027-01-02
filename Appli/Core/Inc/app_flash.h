/**
  ******************************************************************************
  * @file    app_flash.h
  * @brief   Stage 2: NOR flash image log (224 MB region on XSPI2).
  *
  * Layout (XSPI2 memory-mapped window 0x70000000..0x7FFFFFFF = 256 MB, the
  * whole MT25QU02G 2 Gbit chip; SEGGER STM32N657xx map: QSPI flash base
  * 0x70000000, max size 256 MB):
  *   0x70000000 .. 0x70100000   FSBL / boot header        (1 MB reserved, ~84 KB used)
  *   0x70100000 .. 0x71000000   LRUN application slot     (15 MB reserved, ~0.5 MB used)
  *   0x71000000 .. 0x72000000   AI weights window         (16 MB reserved, ~4.4 MB used)
  *   0x72000000 .. 0x80000000   image log ring (this module, 224 MB = 57344 sectors)
  *
  * The ring used to be 32 MB (0x72000000..0x74000000); records already on
  * flash stay valid when growing because the base and the 4 KB sector grid
  * are unchanged (sector numbers are just 0..57343 now).
  *
  * Records are self-describing, 4 KB aligned (one record = N whole sectors):
  *   sector 0 offset 0..63    app_flash_rec_hdr_t (header, programmed last)
  *   sector 0 offset 64..255  erased (0xFF)
  *   offset 256 ..            payload: det[det_count] (12 B each) + JPEG
  *   rest of sectors          padded 0xFF up to total_len
  *
  * There is no persistent index table.  A boot scan reads only the 64 B header
  * at every 4 KB boundary (jumping over valid record bodies), validates magic
  * and header CRC, and reconstructs the ring cursors.  Payload CRC is verified
  * after programming and again by the PC replay tool.
  *
  * Write order: erase target sectors -> program payload pages -> verify payload
  * CRC -> program header page last -> verify header.  A power loss before the
  * header page is programmed leaves header bytes 0xFF, so the record is ignored
  * by the scanner.  Evicted records are erased immediately, so valid headers
  * always form exactly the live ring (plus at most one erased gap).
  ******************************************************************************
  */
#ifndef APP_FLASH_H
#define APP_FLASH_H

#include <stdint.h>
#include "app_ring.h"   /* app_ring_det_t (same 12 B layout as stage 1) */

/* ---- region configuration (must stay inside 0x70000000..0x80000000 flash) -- */
#define APP_FLASH_MEM_BASE       0x72000000UL   /* CPU memory-mapped address */
#define APP_FLASH_DEV_OFFSET     0x02000000UL   /* device address = mem - 0x70000000 */
#define APP_FLASH_SIZE           (224UL * 1024UL * 1024UL)   /* 0x0E000000, to 0x80000000 */
#define APP_FLASH_SECTOR_SIZE    4096UL
#define APP_FLASH_PAGE_SIZE      256UL
#define APP_FLASH_SECTORS        (APP_FLASH_SIZE / APP_FLASH_SECTOR_SIZE) /* 57344 */
#define APP_FLASH_MEM_END        (APP_FLASH_MEM_BASE + APP_FLASH_SIZE)

/* ---- record format constants ---------------------------------------------- */
#define APP_FLASH_MAGIC          0x31465041UL   /* 'A','P','F','1' in memory */
#define APP_FLASH_VERSION        1U
#define APP_FLASH_TYPE_KEYFRAME  1U
#define APP_FLASH_FLAG_VALID     0x01U
#define APP_FLASH_MAX_DET        5U

#define APP_FLASH_HDR_SIZE       64UL
#define APP_FLASH_HDR_AREA       256UL          /* payload starts at page 1 */

/* ---- return codes ---------------------------------------------------------- */
#define APP_FLASH_OK             0
#define APP_FLASH_ERR_PARAM      (-1)
#define APP_FLASH_ERR_TOO_BIG    (-2)
#define APP_FLASH_ERR_IO         (-3)
#define APP_FLASH_ERR_VERIFY     (-4)

/* Record header: 64 bytes, header_crc32 covers bytes [0..59]. */
typedef struct __attribute__((packed)) {
  uint32_t magic;           /* APP_FLASH_MAGIC */
  uint16_t version;         /* APP_FLASH_VERSION */
  uint8_t  type;            /* APP_FLASH_TYPE_KEYFRAME */
  uint8_t  flags;           /* APP_FLASH_FLAG_VALID */
  uint32_t seq;             /* frame sequence number */
  uint32_t ts_ms;           /* capture timestamp, HAL_GetTick ms */
  uint8_t  det_count;       /* 0..APP_FLASH_MAX_DET */
  uint8_t  rsv0[3];
  uint32_t payload_len;     /* det_count*12 + JPEG bytes */
  uint32_t total_len;       /* sector_count * 4096 */
  uint32_t sector_count;    /* whole 4 KB sectors occupied by the record */
  uint16_t width;           /* FRAME_W */
  uint16_t height;          /* FRAME_H */
  uint32_t payload_crc32;   /* CRC-32 over det[det_count*12] + JPEG */
  uint32_t epoch;           /* boot generation; ordering key is (epoch, seq) */
  uint8_t  reserved[16];
  uint32_t header_crc32;    /* CRC-32 over header bytes [0..59] */
} app_flash_rec_hdr_t;

_Static_assert(sizeof(app_flash_rec_hdr_t) == 64, "flash header must be 64 B");

/* Runtime state, visible to the debugger via app_flash_ctrl(). */
typedef struct {
  uint32_t base_addr;
  uint32_t total_sectors;
  uint32_t build_epoch;      /* epoch assigned to records of this boot */
  uint32_t write_sector;     /* next sector to write (0..8191) */
  uint32_t tail_sector;      /* oldest live record start sector */
  uint32_t used_sectors;     /* reserved sectors in the live arc [tail,write),
                              * i.e. live records + erased wrap gaps */
  uint32_t count;            /* live record count */
  uint32_t total_records;    /* appended this boot (plus reconstructed) */
  uint32_t total_evicted;
  uint32_t wrapped;          /* times the write cursor wrapped to sector 0 */
  uint32_t total_dropped;
  uint32_t total_failed;
  uint32_t last_seq;
  uint32_t last_ts_ms;
  uint32_t last_sector;
  uint32_t last_total_len;
  uint32_t last_sector_count;
  uint32_t last_erase_ms;
  uint32_t last_prog_ms;
  uint32_t last_verify_ms;
  uint32_t last_total_ms;
} app_flash_ctrl_t;

/* Initialize XSPI2 indirect access, scan existing Flash log, restore
 * memory-mapped mode so the NPU can read weights.  Call once before the
 * scheduler starts (MX_FREERTOS_Init, after app_ring_init). */
int app_flash_init(void);

/* Synchronously append one keyframe record to Flash (after inference, when the
 * NPU is idle).  Restores XSPI2 memory-mapped mode before returning.
 * Returns APP_FLASH_OK or a negative APP_FLASH_ERR_xxx code. */
int app_flash_append(uint32_t seq, uint32_t ts_ms,
                     const app_ring_det_t *dets, uint32_t ndet,
                     const uint8_t *jpeg, uint32_t jpeg_len,
                     uint32_t *out_sector, uint32_t *out_total_len);

/* Live runtime state (RAM only, rebuilt by boot scan). */
const app_flash_ctrl_t *app_flash_ctrl(void);

#endif /* APP_FLASH_H */
