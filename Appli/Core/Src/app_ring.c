/**
  ******************************************************************************
  * @file    app_ring.c
  * @brief   HyperRAM ring-buffer image log (stage 1). See app_ring.h.
  *
  * The ring lives in HyperRAM, which is mapped Normal non-cacheable by
  * app_hyperram_init() (MPU region 7), so every CPU store reaches the device
  * directly and no cache maintenance is required.  Only ProcessTask appends
  * (single writer); reads from the debugger/PC happen after a dump.
  *
  * Commit ordering (debugger can pause at any instruction):
  *   1. evicted entries are removed from the control block and committed;
  *   2. detection array, JPEG payload, then the record header are written;
  *   3. the index entry is written;
  *   4. control block fields are updated and committed last (CRC written last).
  * A torn record is therefore never referenced by a valid control block, and
  * the per-record payload CRC lets the PC parser reject any partial data.
  ******************************************************************************
  */

#include "app_ring.h"
#include "main.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* Private variables ---------------------------------------------------------*/
/* Working mirror of the control block (internal SRAM, fast to update). */
static app_ring_ctrl_t s_ctrl;
static uint8_t         s_ready;

/* Nibble CRC-32 table (poly 0xEDB88320 reflected), 64 B in .bss. */
static uint32_t        s_crc_tab[16];

#define RING_IDX_ADDR  (APP_RING_BASE_ADDR + APP_RING_IDX_OFFSET)

/* Read-back self-check counters (debugger-visible).  On every append the
 * bytes just written to HyperRAM are read back through the CPU and CRC'd
 * again; a mismatch points at a write-path problem (XSPI timing / cache). */
volatile uint32_t g_ring_verify_checks;
volatile uint32_t g_ring_verify_fails;
volatile uint32_t g_ring_verify_last_bad = 0xFFFFFFFFUL;

/* Private functions ---------------------------------------------------------*/
static void crc_table_init(void)
{
  for (uint32_t i = 0u; i < 16u; i++) {
    uint32_t c = i;
    for (uint32_t k = 0u; k < 4u; k++) {
      c = (c & 1u) ? (0xEDB88320UL ^ (c >> 1)) : (c >> 1);
    }
    s_crc_tab[i] = c;
  }
}

static uint32_t crc32_begin(void)
{
  return 0xFFFFFFFFUL;
}

static uint32_t crc32_add(uint32_t crc, const void *data, uint32_t len)
{
  const uint8_t *p = (const uint8_t *)data;

  for (uint32_t i = 0u; i < len; i++) {
    crc ^= (uint32_t)p[i];
    crc = (crc >> 4) ^ s_crc_tab[crc & 0x0Fu];
    crc = (crc >> 4) ^ s_crc_tab[crc & 0x0Fu];
  }
  return crc;
}

static uint32_t crc32_end(uint32_t crc)
{
  return ~crc;
}

/* Write len bytes into the circular data area starting at offset off. */
static void ring_copy_in(uint32_t off, const void *src, uint32_t len)
{
  uint8_t *base = (uint8_t *)(uintptr_t)APP_RING_DATA_ADDR;
  uint32_t first = APP_RING_DATA_SIZE - off;

  if (len <= first) {
    memcpy(base + off, src, len);
  } else {
    memcpy(base + off, src, first);
    memcpy(base, (const uint8_t *)src + first, len - first);
  }
}

/* Read-back self-check: recompute the CRC of the bytes actually stored in
 * HyperRAM (handles records that wrap around the end of the data area). */
static uint32_t ring_readback_crc(uint32_t off, uint32_t len)
{
  uint8_t  buf[64];
  uint32_t crc = crc32_begin();
  uint32_t pos = off;

  while (len > 0u) {
    uint32_t room = APP_RING_DATA_SIZE - pos;
    uint32_t n = (len < room) ? len : room;

    if (n > (uint32_t)sizeof(buf)) {
      n = (uint32_t)sizeof(buf);
    }
    memcpy(buf, (const void *)(uintptr_t)(APP_RING_DATA_ADDR + pos), n);
    crc = crc32_add(crc, buf, n);
    pos += n;
    if (pos >= APP_RING_DATA_SIZE) {
      pos -= APP_RING_DATA_SIZE;
    }
    len -= n;
  }
  return crc32_end(crc);
}

/* Locate the first byte that differs between the source buffers and what was
 * read back from HyperRAM.  Returns the body-relative index, or 0xFFFFFFFF. */
static uint32_t ring_find_first_bad(uint32_t off,
                                    const uint8_t *dets, uint32_t det_bytes,
                                    const uint8_t *jpeg, uint32_t jpeg_len,
                                    uint8_t *want, uint8_t *got)
{
  uint8_t  buf[64];
  uint32_t total = det_bytes + jpeg_len;
  uint32_t pos = off;
  uint32_t done = 0u;

  while (done < total) {
    uint32_t room = APP_RING_DATA_SIZE - pos;
    uint32_t n = ((total - done) < room) ? (total - done) : room;

    if (n > (uint32_t)sizeof(buf)) {
      n = (uint32_t)sizeof(buf);
    }
    memcpy(buf, (const void *)(uintptr_t)(APP_RING_DATA_ADDR + pos), n);
    for (uint32_t i = 0u; i < n; i++) {
      uint32_t idx = done + i;
      uint8_t  exp = (idx < det_bytes) ? dets[idx] : jpeg[idx - det_bytes];

      if (buf[i] != exp) {
        *want = exp;
        *got  = buf[i];
        return idx;
      }
    }
    pos += n;
    if (pos >= APP_RING_DATA_SIZE) {
      pos -= APP_RING_DATA_SIZE;
    }
    done += n;
  }
  return 0xFFFFFFFFUL;
}

/* Check that the just-appended record body (dets + JPEG) can be read back
 * from HyperRAM and matches the CRC computed from the source buffers. */
static void ring_verify_last(uint32_t seq, uint32_t rec_off,
                             const app_ring_det_t *dets, uint32_t det_bytes,
                             const uint8_t *jpeg, uint32_t jpeg_len,
                             uint32_t expect_crc)
{
  uint32_t body_off = rec_off + (uint32_t)sizeof(app_ring_rec_t);
  uint32_t total = det_bytes + jpeg_len;
  uint32_t got_crc;

  if (body_off >= APP_RING_DATA_SIZE) {
    body_off -= APP_RING_DATA_SIZE;
  }
  g_ring_verify_checks++;
  __DSB();
  got_crc = ring_readback_crc(body_off, total);
  if (got_crc == expect_crc) {
    g_ring_verify_last_bad = 0xFFFFFFFFUL;
    return;
  }

  g_ring_verify_fails++;
  uint8_t want = 0u, got = 0u;
  uint32_t bad = ring_find_first_bad(body_off,
                                     (const uint8_t *)dets, det_bytes,
                                     jpeg, jpeg_len, &want, &got);
  g_ring_verify_last_bad = bad;
  if (bad != 0xFFFFFFFFUL) {
    const char *region = (bad < det_bytes) ? "det" : "jpeg";
    uint32_t roff = (bad < det_bytes) ? bad : (bad - det_bytes);

    printf("[RING] verify FAIL seq=%lu rec_off=%lu body_off=%lu "
           "crc=0x%08lX want=0x%08lX first_bad=%lu %s+%lu "
           "want=0x%02X got=0x%02X fails=%lu/%lu\r\n",
           (unsigned long)seq, (unsigned long)rec_off,
           (unsigned long)body_off, (unsigned long)got_crc,
           (unsigned long)expect_crc, (unsigned long)bad, region,
           (unsigned long)roff, (unsigned)want, (unsigned)got,
           (unsigned long)g_ring_verify_fails,
           (unsigned long)g_ring_verify_checks);
  } else {
    printf("[RING] verify FAIL seq=%lu crc=0x%08lX want=0x%08lX "
           "(bytes match on rescan) fails=%lu/%lu\r\n",
           (unsigned long)seq, (unsigned long)got_crc,
           (unsigned long)expect_crc,
           (unsigned long)g_ring_verify_fails,
           (unsigned long)g_ring_verify_checks);
  }
}


/* Publish the control block to HyperRAM; CRC is written last as commit word. */
static void ctrl_commit(void)
{
  uint32_t crc = crc32_end(crc32_add(crc32_begin(), &s_ctrl,
                                     (uint32_t)offsetof(app_ring_ctrl_t, crc32)));
  s_ctrl.crc32 = crc;

  __DSB();
  memcpy((void *)(uintptr_t)APP_RING_BASE_ADDR, &s_ctrl,
         offsetof(app_ring_ctrl_t, crc32));
  __DSB();
  *(volatile uint32_t *)(uintptr_t)(APP_RING_BASE_ADDR +
                                    offsetof(app_ring_ctrl_t, crc32)) = crc;
  __DSB();
}

/* Clamp a normalized float [0,1] into unsigned Q0.16 (0..65535). */
static uint16_t app_ring_q16(float v)
{
  uint32_t q;

  if (!(v > 0.0f)) {
    return 0u;
  }
  if (v >= 1.0f) {
    return 65535u;
  }
  q = (uint32_t)((v * 65535.0f) + 0.5f);
  return (q > 65535u) ? 65535u : (uint16_t)q;
}

/* Public API ----------------------------------------------------------------*/

const app_ring_ctrl_t *app_ring_ctrl(void)
{
  return &s_ctrl;
}

uint32_t app_ring_pack_dets(const od_pp_outBuffer_t *src, uint32_t n,
                            app_ring_det_t *dst, uint32_t max_dst)
{
  uint32_t k = 0u;

  if ((src == NULL) || (dst == NULL)) {
    return 0u;
  }
  if (n > max_dst) {
    n = max_dst;
  }

  for (uint32_t i = 0u; i < n; i++) {
    const od_pp_outBuffer_t *d = &src[i];
    int32_t ci = d->class_index;

    if (!(d->conf > 0.0f) || !(d->conf <= 1.0f)) {
      continue;
    }
    if (!(d->width > 0.0f) || !(d->height > 0.0f)) {
      continue;
    }
    if ((ci < 1) || (ci > 255)) {
      continue;
    }
    dst[k].cls   = (uint8_t)ci;
    dst[k].flags = 0u;
    dst[k].conf  = app_ring_q16(d->conf);
    dst[k].cx    = app_ring_q16(d->x_center);
    dst[k].cy    = app_ring_q16(d->y_center);
    dst[k].w     = app_ring_q16(d->width);
    dst[k].h     = app_ring_q16(d->height);
    k++;
  }
  return k;
}

int app_ring_init(void)
{
  crc_table_init();
  memset((void *)(uintptr_t)APP_RING_BASE_ADDR, 0, (size_t)APP_RING_HDR_SIZE);
  memset(&s_ctrl, 0, sizeof(s_ctrl));

  s_ctrl.magic        = APP_RING_MAGIC;
  s_ctrl.version      = (uint16_t)APP_RING_VERSION;
  s_ctrl.hdr_size     = (uint16_t)APP_RING_HDR_SIZE;
  s_ctrl.data_addr    = APP_RING_DATA_ADDR;
  s_ctrl.data_size    = APP_RING_DATA_SIZE;
  s_ctrl.idx_addr     = RING_IDX_ADDR;
  s_ctrl.idx_capacity = APP_RING_IDX_CAPACITY;
  s_ctrl.write_off    = 0u;
  s_ctrl.head         = 0u;
  s_ctrl.count        = 0u;
  s_ctrl.used         = 0u;

  ctrl_commit();
  s_ready = 1u;
  return APP_RING_OK;
}

int app_ring_append_jpeg(uint32_t seq, uint32_t ts_ms,
                         const app_ring_det_t *dets, uint32_t ndet,
                         const uint8_t *jpeg, uint32_t jpeg_len,
                         uint32_t *out_off, uint32_t *out_len)
{
  uint32_t det_bytes, need, off, evicted = 0u;

  if (s_ready == 0u) {
    (void)app_ring_init();
  }
  if ((jpeg == NULL) || (jpeg_len < 4u)) {
    return APP_RING_ERR_PARAM;
  }
  if (ndet > APP_RING_MAX_DET) {
    ndet = APP_RING_MAX_DET;
  }
  if ((ndet > 0u) && (dets == NULL)) {
    return APP_RING_ERR_PARAM;
  }

  det_bytes = ndet * (uint32_t)sizeof(app_ring_det_t);
  need = (uint32_t)sizeof(app_ring_rec_t) + det_bytes + jpeg_len;
  need = (need + 3u) & ~3u;   /* 4-byte aligned record */

  if (need > APP_RING_DATA_SIZE) {
    s_ctrl.total_dropped++;
    ctrl_commit();
    return APP_RING_ERR_TOO_BIG;
  }

  /* Evict oldest records until the new one fits (index ring or data space). */
  while ((s_ctrl.used + need > APP_RING_DATA_SIZE) ||
         (s_ctrl.count >= APP_RING_IDX_CAPACITY)) {
    app_ring_idx_t old;

    if (s_ctrl.count == 0u) {
      break;
    }
    memcpy(&old, &((const app_ring_idx_t *)(uintptr_t)RING_IDX_ADDR)[s_ctrl.head],
           sizeof(old));
    s_ctrl.used -= old.total_len;
    s_ctrl.head = (s_ctrl.head + 1u) % APP_RING_IDX_CAPACITY;
    s_ctrl.count--;
    s_ctrl.total_evicted++;
    evicted++;
  }
  if (s_ctrl.used + need > APP_RING_DATA_SIZE) {
    s_ctrl.total_dropped++;
    ctrl_commit();
    return APP_RING_ERR_TOO_BIG;
  }
  if (evicted > 0u) {
    /* Remove evicted records from the visible ring before overwriting them. */
    ctrl_commit();
  }

  off = s_ctrl.write_off;

  /* Per-record CRC covers detection array + JPEG payload. */
  uint32_t pcrc = crc32_begin();
  if (det_bytes > 0u) {
    pcrc = crc32_add(pcrc, dets, det_bytes);
  }
  pcrc = crc32_add(pcrc, jpeg, jpeg_len);
  pcrc = crc32_end(pcrc);

  if (det_bytes > 0u) {
    ring_copy_in(off + (uint32_t)sizeof(app_ring_rec_t), dets, det_bytes);
  }
  ring_copy_in(off + (uint32_t)sizeof(app_ring_rec_t) + det_bytes, jpeg, jpeg_len);

  app_ring_rec_t rec;
  memset(&rec, 0, sizeof(rec));
  rec.magic         = APP_RING_MAGIC;
  rec.version       = (uint8_t)APP_RING_VERSION;
  rec.type          = APP_RING_TYPE_KEYFRAME;
  rec.flags         = APP_RING_FLAG_COMMIT;
  rec.det_count     = (uint8_t)ndet;
  rec.seq           = seq;
  rec.ts_ms         = ts_ms;
  rec.payload_len   = jpeg_len;
  rec.width         = (uint16_t)FRAME_W;
  rec.height        = (uint16_t)FRAME_H;
  rec.payload_crc32 = pcrc;
  __DSB();
  ring_copy_in(off, &rec, (uint32_t)sizeof(rec));

  /* Append index entry. */
  uint32_t ipos = (s_ctrl.head + s_ctrl.count) % APP_RING_IDX_CAPACITY;
  app_ring_idx_t ie;
  ie.offset    = off;
  ie.total_len = need;
  ie.seq       = seq;
  ie.ts_ms     = ts_ms;
  memcpy(&((app_ring_idx_t *)(uintptr_t)RING_IDX_ADDR)[ipos], &ie, sizeof(ie));

  /* Commit new record to the control block. */
  s_ctrl.count++;
  s_ctrl.used += need;
  uint32_t next = off + need;
  if (next >= APP_RING_DATA_SIZE) {
    next -= APP_RING_DATA_SIZE;
    s_ctrl.wrapped++;
  }
  s_ctrl.write_off    = next;
  s_ctrl.total_records++;
  s_ctrl.last_seq     = seq;
  s_ctrl.last_ts_ms   = ts_ms;
  __DSB();
  ctrl_commit();

  /* Read-back check: catches HyperRAM write-path corruption immediately. */
  ring_verify_last(seq, off, dets, det_bytes, jpeg, jpeg_len, pcrc);

  if (out_off != NULL) {
    *out_off = off;
  }
  if (out_len != NULL) {
    *out_len = need;
  }
  return APP_RING_OK;
}
