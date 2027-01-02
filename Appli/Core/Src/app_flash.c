/**
  ******************************************************************************
  * @file    app_flash.c
  * @brief   Stage 2: NOR flash image log on XSPI2 (224 MB @ 0x72000000). See app_flash.h.
  *
  * XSPI2 is shared with the NPU weight XIP window (0x71000000).  This module
  * therefore runs strictly between inference calls:
  *   1. snapshot the memory-mapped READ/WRITE command registers installed by
  *      the FSBL (SFDP driver), exit memory-mapped mode, clear FMODE;
  *   2. issue indirect WREN / READ / PAGE PROGRAM / 4K ERASE commands
  *      (1-1-1, 4-byte addressing, 50 MHz controller clock left untouched);
  *   3. restore the exact snapshotted READ_CFG/WRITE_CFG registers and call
  *      HAL_XSPI_MemoryMapped() with the same zero-init config the FSBL used,
  *      so weight reads at 0x71000000 keep working bit-for-bit.
  *
  * Records are self-describing and 4 KB aligned; there is no persistent index.
  * The RAM copy (s_ctrl) is rebuilt by a boot scan of 64 B headers.
  * Ordering across reboots uses the pair (epoch, seq): epoch is bumped on every
  * boot from the maximum epoch found on flash, so records from a previous boot
  * (whose capture seq restarts at 1) still sort before the current boot's.
  ******************************************************************************
  */

#include "app_flash.h"
#include "xspi.h"
#include "main.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* -------------------------------------------------------------------------- */
/* NOR command set (Micron MT25QL512ABB, 1-1-1, 4-byte address mode)          */
/* -------------------------------------------------------------------------- */
#define FLASH_CMD_WREN          0x06U   /* write enable                        */
#define FLASH_CMD_RDSR          0x05U   /* read status register (WIP = bit 0)  */
#define FLASH_CMD_RDID          0x9FU   /* read JEDEC ID                       */
#define FLASH_CMD_ENTER4B       0xB7U   /* enter 4-byte address mode (idempotent) */
#define FLASH_CMD_READ4B        0x0CU   /* fast read, 4-byte address, 8 dummy   */
#define FLASH_CMD_PP4B          0x12U   /* page program, 4-byte address        */
#define FLASH_CMD_ERASE4K4B     0x21U   /* 4 KB subsector erase, 4-byte address */

#define FLASH_READ_DUMMY        8U
#define FLASH_READ_CHUNK        256U
#define FLASH_OP_TIMEOUT_MS     100U    /* single indirect command            */
#define FLASH_READY_TIMEOUT_MS  2000U   /* WIP polling (4K erase max ~400 ms) */
#define FLASH_DEV_ADDR(sector)  (APP_FLASH_DEV_OFFSET + (sector) * APP_FLASH_SECTOR_SIZE)

/* Read back the whole payload and compare its CRC before committing the
 * header.  This costs a full re-read of the record (~70 ms per frame) and is
 * not required for consistency: the header page is programmed last, so a
 * torn/failed record (0xFF magic or bad CRC) is simply ignored by the boot
 * scan and by the PC replay tool.  Header read-back (64 B) stays enabled.
 * Set to 1 to re-enable the payload read-back when debugging the driver. */
#ifndef APP_FLASH_VERIFY_PAYLOAD
#define APP_FLASH_VERIFY_PAYLOAD  0
#endif

/* -------------------------------------------------------------------------- */
/* State                                                                      */
/* -------------------------------------------------------------------------- */
static app_flash_ctrl_t s_ctrl;
static uint8_t          s_ready;
static uint8_t          s_have_snap;
static uint32_t         s_crc_tab[16];

/* Memory-mapped configuration registers as left by the FSBL SFDP driver. */
typedef struct {
  uint32_t cr;
  uint32_t ccr, tcr, ir, abr;
  uint32_t wccr, wtcr, wir, wabr;
} flash_mm_snap_t;

static flash_mm_snap_t s_snap;

/* -------------------------------------------------------------------------- */
/* CRC-32 (poly 0xEDB88320, same value as zlib.crc32 / app_ring)              */
/* -------------------------------------------------------------------------- */
static void flash_crc_init(void)
{
  for (uint32_t i = 0U; i < 16U; i++) {
    uint32_t c = i;
    for (uint32_t k = 0U; k < 4U; k++) {
      c = ((c & 1U) != 0U) ? (0xEDB88320UL ^ (c >> 1)) : (c >> 1);
    }
    s_crc_tab[i] = c;
  }
}

static uint32_t flash_crc_add(uint32_t crc, const void *data, uint32_t len)
{
  const uint8_t *p = (const uint8_t *)data;

  for (uint32_t i = 0U; i < len; i++) {
    crc ^= (uint32_t)p[i];
    crc = (crc >> 4) ^ s_crc_tab[crc & 0x0FU];
    crc = (crc >> 4) ^ s_crc_tab[crc & 0x0FU];
  }
  return crc;
}

static uint32_t flash_crc32(const void *data, uint32_t len)
{
  return ~flash_crc_add(0xFFFFFFFFUL, data, len);
}

/* Read one word through the XSPI2 memory-mapped window.  Only valid once
 * flash_restore_mm() has put the controller back into memory-mapped mode. */
static uint32_t flash_mm_read32(uint32_t addr)
{
  return *(volatile const uint32_t *)addr;
}

/* -------------------------------------------------------------------------- */
/* Controller mode switching                                                  */
/* -------------------------------------------------------------------------- */
static void flash_handle_setup(void)
{
  /* hxspi2 is zeroed in .bss because MX_XSPI2_Init() is suppressed in the
   * Appli; the FSBL configured the hardware and left it memory-mapped.  Fill
   * only the fields the HAL needs so its state machine accepts our commands. */
  hxspi2.Instance      = XSPI2;
  hxspi2.State         = HAL_XSPI_STATE_BUSY_MEM_MAPPED;
  hxspi2.ErrorCode     = HAL_XSPI_ERROR_NONE;
  hxspi2.Timeout       = FLASH_OP_TIMEOUT_MS;
  hxspi2.Init.MemoryMode  = HAL_XSPI_SINGLE_MEM;
  hxspi2.Init.MemoryType  = HAL_XSPI_MEMTYPE_MICRON;
  hxspi2.Init.MemorySize  = HAL_XSPI_SIZE_2GB;
  hxspi2.Init.ClockPrescaler = 0U;
  hxspi2.Init.SampleShifting = HAL_XSPI_SAMPLE_SHIFT_NONE;
}

static void flash_snapshot_mm(void)
{
  if (s_have_snap != 0U) {
    return;
  }
  s_snap.cr   = XSPI2->CR;
  s_snap.ccr  = XSPI2->CCR;
  s_snap.tcr  = XSPI2->TCR;
  s_snap.ir   = XSPI2->IR;
  s_snap.abr  = XSPI2->ABR;
  s_snap.wccr = XSPI2->WCCR;
  s_snap.wtcr = XSPI2->WTCR;
  s_snap.wir  = XSPI2->WIR;
  s_snap.wabr = XSPI2->WABR;
  s_have_snap = 1U;
}

static void flash_wait_busy_clear(uint32_t timeout_ms)
{
  uint32_t start = HAL_GetTick();

  while ((XSPI2->SR & XSPI_SR_BUSY) != 0U) {
    if ((HAL_GetTick() - start) > timeout_ms) {
      break;
    }
  }
}

/* Cancel a stuck indirect transfer and return the handle to READY. */
static void flash_recover(void)
{
  SET_BIT(XSPI2->CR, XSPI_CR_ABORT);
  flash_wait_busy_clear(FLASH_OP_TIMEOUT_MS);
  SET_BIT(XSPI2->FCR,
          XSPI_FCR_CTEF | XSPI_FCR_CTCF | XSPI_FCR_CSMF | XSPI_FCR_CTOF);
  CLEAR_BIT(XSPI2->CR, XSPI_CR_FMODE);
  hxspi2.ErrorCode = HAL_XSPI_ERROR_NONE;
  hxspi2.State     = HAL_XSPI_STATE_READY;
}

/* Leave memory-mapped mode so indirect commands can be issued. */
static int flash_begin(void)
{
  hxspi2.Instance  = XSPI2;
  hxspi2.Timeout   = FLASH_OP_TIMEOUT_MS;
  hxspi2.ErrorCode = HAL_XSPI_ERROR_NONE;

  if ((XSPI2->CR & XSPI_CR_FMODE) != 0U) {
    if ((XSPI2->SR & XSPI_SR_BUSY) != 0U) {
      SET_BIT(XSPI2->CR, XSPI_CR_ABORT);
      flash_wait_busy_clear(FLASH_OP_TIMEOUT_MS);
    }
    CLEAR_BIT(XSPI2->CR, XSPI_CR_FMODE);
    SET_BIT(XSPI2->FCR,
            XSPI_FCR_CTEF | XSPI_FCR_CTCF | XSPI_FCR_CSMF | XSPI_FCR_CTOF);
  }
  hxspi2.State = HAL_XSPI_STATE_READY;
  return 0;
}

/* Restore the FSBL memory-mapped configuration (weight XIP window lives on). */
static int flash_restore_mm(void)
{
  XSPI_MemoryMappedTypeDef mm;

  if (s_have_snap == 0U) {
    return -1;
  }

  flash_wait_busy_clear(FLASH_OP_TIMEOUT_MS);
  CLEAR_BIT(XSPI2->CR, XSPI_CR_FMODE);
  __DSB();

  XSPI2->CCR  = s_snap.ccr;
  XSPI2->TCR  = s_snap.tcr;
  XSPI2->IR   = s_snap.ir;
  XSPI2->ABR  = s_snap.abr;
  XSPI2->WCCR = s_snap.wccr;
  XSPI2->WTCR = s_snap.wtcr;
  XSPI2->WIR  = s_snap.wir;
  XSPI2->WABR = s_snap.wabr;
  XSPI2->CR   = (s_snap.cr & ~(XSPI_CR_FMODE | XSPI_CR_TCEN));
  SET_BIT(XSPI2->FCR,
          XSPI_FCR_CTEF | XSPI_FCR_CTCF | XSPI_FCR_CSMF | XSPI_FCR_CTOF);

  hxspi2.Instance  = XSPI2;
  hxspi2.Timeout   = FLASH_OP_TIMEOUT_MS;
  hxspi2.ErrorCode = HAL_XSPI_ERROR_NONE;
  hxspi2.State     = HAL_XSPI_STATE_CMD_CFG;

  /* Same configuration the FSBL SAL_XSPI_EnableMapMode() used. */
  memset(&mm, 0, sizeof(mm));
  mm.TimeOutActivation  = HAL_XSPI_TIMEOUT_COUNTER_DISABLE;
  mm.TimeoutPeriodClock = 0x50U;
  mm.NoPrefetchData     = HAL_XSPI_AUTOMATIC_PREFETCH_ENABLE;
  mm.NoPrefetchAXI      = HAL_XSPI_AXI_PREFETCH_ENABLE;

  if (HAL_XSPI_MemoryMapped(&hxspi2, &mm) != HAL_OK) {
    printf("[FLASH] restore MM failed state=%d err=0x%08lX\r\n",
           (int)hxspi2.State, (unsigned long)hxspi2.ErrorCode);
    hxspi2.State = HAL_XSPI_STATE_READY;
    return -1;
  }
  /* HAL only sets FMODE; verify the controller really came back to
   * memory-mapped mode before anyone touches the weight XIP window. */
  if ((READ_BIT(XSPI2->CR, XSPI_CR_FMODE)) != XSPI_CR_FMODE) {
    printf("[FLASH] restore MM: FMODE not set, CR=0x%08lX\r\n",
           (unsigned long)XSPI2->CR);
    return -1;
  }
  __DSB();
  __ISB();
  return 0;
}

/* -------------------------------------------------------------------------- */
/* Indirect command primitives (1-1-1, 4-byte address)                        */
/* -------------------------------------------------------------------------- */
static void flash_cmd_base(XSPI_RegularCmdTypeDef *c)
{
  memset(c, 0, sizeof(*c));
  c->OperationType      = HAL_XSPI_OPTYPE_COMMON_CFG;
  c->IOSelect           = HAL_XSPI_SELECT_IO_7_0;
  c->InstructionMode    = HAL_XSPI_INSTRUCTION_1_LINE;
  c->InstructionWidth   = HAL_XSPI_INSTRUCTION_8_BITS;
  c->InstructionDTRMode = HAL_XSPI_INSTRUCTION_DTR_DISABLE;
  c->Instruction        = 0U;
  c->AddressMode        = HAL_XSPI_ADDRESS_NONE;
  c->AddressWidth       = HAL_XSPI_ADDRESS_32_BITS;
  c->AddressDTRMode     = HAL_XSPI_ADDRESS_DTR_DISABLE;
  c->AlternateBytesMode = HAL_XSPI_ALT_BYTES_NONE;
  c->DataMode           = HAL_XSPI_DATA_NONE;
  c->DataLength         = 0U;
  c->DataDTRMode        = HAL_XSPI_DATA_DTR_DISABLE;
  c->DummyCycles        = 0U;
  c->DQSMode            = HAL_XSPI_DQS_DISABLE;
}

static int flash_cmd_nodata(uint32_t opcode)
{
  XSPI_RegularCmdTypeDef c;

  flash_cmd_base(&c);
  c.Instruction = opcode;
  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return 0;
}

static int flash_wren(void)
{
  return flash_cmd_nodata(FLASH_CMD_WREN);
}

static int flash_wait_ready(void)
{
  XSPI_RegularCmdTypeDef c;
  XSPI_AutoPollingTypeDef p;

  flash_cmd_base(&c);
  c.Instruction = FLASH_CMD_RDSR;
  c.DataMode    = HAL_XSPI_DATA_1_LINE;
  c.DataLength  = 1U;
  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }

  memset(&p, 0, sizeof(p));
  p.MatchValue    = 0U;
  p.MatchMask     = 0x01U;   /* WIP must read 0 */
  p.MatchMode     = HAL_XSPI_MATCH_MODE_AND;
  p.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;
  p.IntervalTime  = 0x10U;
  if (HAL_XSPI_AutoPolling(&hxspi2, &p, FLASH_READY_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return 0;
}

static int flash_read_chunk(uint32_t dev_addr, uint8_t *buf, uint32_t len)
{
  XSPI_RegularCmdTypeDef c;

  flash_cmd_base(&c);
  c.Instruction   = FLASH_CMD_READ4B;
  c.AddressMode   = HAL_XSPI_ADDRESS_1_LINE;
  c.Address       = dev_addr;
  c.DataMode      = HAL_XSPI_DATA_1_LINE;
  c.DataLength    = len;
  c.DummyCycles   = FLASH_READ_DUMMY;

  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  if (HAL_XSPI_Receive(&hxspi2, buf, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return 0;
}

static int flash_read_dev(uint32_t dev_addr, uint8_t *buf, uint32_t len)
{
  while (len > 0U) {
    uint32_t n = (len > FLASH_READ_CHUNK) ? FLASH_READ_CHUNK : len;

    if (flash_read_chunk(dev_addr, buf, n) != 0) {
      return -1;
    }
    dev_addr += n;
    buf += n;
    len -= n;
  }
  return 0;
}

static int flash_read_id(uint8_t id[4])
{
  XSPI_RegularCmdTypeDef c;

  flash_cmd_base(&c);
  c.Instruction = FLASH_CMD_RDID;
  c.DataMode    = HAL_XSPI_DATA_1_LINE;
  c.DataLength  = 4U;
  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  if (HAL_XSPI_Receive(&hxspi2, id, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return 0;
}

static int flash_erase_4k_dev(uint32_t dev_addr)
{
  XSPI_RegularCmdTypeDef c;

  if (flash_wren() != 0) {
    return -1;
  }
  flash_cmd_base(&c);
  c.Instruction = FLASH_CMD_ERASE4K4B;
  c.AddressMode = HAL_XSPI_ADDRESS_1_LINE;
  c.Address     = dev_addr;
  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return flash_wait_ready();
}

static int flash_erase_sectors(uint32_t first_sector, uint32_t sc)
{
  for (uint32_t i = 0U; i < sc; i++) {
    uint32_t sector = first_sector + i;
    if (sector >= APP_FLASH_SECTORS) {
      return -1;
    }
    if (flash_erase_4k_dev(FLASH_DEV_ADDR(sector)) != 0) {
      return -1;
    }
  }
  return 0;
}

/* Program len bytes (<= 256, must not cross a 256 B page boundary). */
static int flash_program_dev(uint32_t dev_addr, const uint8_t *buf, uint32_t len)
{
  XSPI_RegularCmdTypeDef c;

  if ((len == 0U) || (len > APP_FLASH_PAGE_SIZE)) {
    return -1;
  }
  if (((dev_addr & (APP_FLASH_PAGE_SIZE - 1UL)) + len) > APP_FLASH_PAGE_SIZE) {
    return -1;
  }
  if (flash_wren() != 0) {
    return -1;
  }
  flash_cmd_base(&c);
  c.Instruction = FLASH_CMD_PP4B;
  c.AddressMode = HAL_XSPI_ADDRESS_1_LINE;
  c.Address     = dev_addr;
  c.DataMode    = HAL_XSPI_DATA_1_LINE;
  c.DataLength  = len;
  if (HAL_XSPI_Command(&hxspi2, &c, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  if (HAL_XSPI_Transmit(&hxspi2, buf, FLASH_OP_TIMEOUT_MS) != HAL_OK) {
    flash_recover();
    return -1;
  }
  return flash_wait_ready();
}

/* -------------------------------------------------------------------------- */
/* Record helpers                                                             */
/* -------------------------------------------------------------------------- */
static int flash_hdr_valid(const app_flash_rec_hdr_t *h)
{
  uint32_t crc;

  if (h->magic != APP_FLASH_MAGIC) {
    return 0;
  }
  if (h->version != (uint16_t)APP_FLASH_VERSION) {
    return 0;
  }
  if (h->type != (uint8_t)APP_FLASH_TYPE_KEYFRAME) {
    return 0;
  }
  if ((h->flags & APP_FLASH_FLAG_VALID) == 0U) {
    return 0;
  }
  if (h->det_count > APP_FLASH_MAX_DET) {
    return 0;
  }
  if ((h->sector_count == 0U) || (h->sector_count > APP_FLASH_SECTORS)) {
    return 0;
  }
  if (h->total_len != (h->sector_count * APP_FLASH_SECTOR_SIZE)) {
    return 0;
  }
  if (h->payload_len < ((uint32_t)h->det_count * sizeof(app_ring_det_t) + 4U)) {
    return 0;
  }
  if (h->payload_len > (h->total_len - APP_FLASH_HDR_AREA)) {
    return 0;
  }
  crc = flash_crc32(h, (uint32_t)offsetof(app_flash_rec_hdr_t, header_crc32));
  if (crc != h->header_crc32) {
    return 0;
  }
  return 1;
}

static int flash_key_lt(uint32_t e1, uint32_t s1, uint32_t e2, uint32_t s2)
{
  if (e1 != e2) {
    return (e1 < e2) ? 1 : 0;
  }
  return (s1 < s2) ? 1 : 0;
}

/* Evict the oldest record (or skip one erased gap sector). */
static int flash_evict_one(uint32_t *evicted)
{
  uint8_t hb[APP_FLASH_HDR_SIZE];
  app_flash_rec_hdr_t h;
  uint32_t tail = s_ctrl.tail_sector;

  if (flash_read_dev(FLASH_DEV_ADDR(tail), hb, sizeof(hb)) != 0) {
    return -1;
  }
  memcpy(&h, hb, sizeof(h));

  if (flash_hdr_valid(&h) && ((tail + h.sector_count) <= APP_FLASH_SECTORS)) {
    if (flash_erase_sectors(tail, h.sector_count) != 0) {
      return -1;
    }
    s_ctrl.tail_sector = (tail + h.sector_count) % APP_FLASH_SECTORS;
    s_ctrl.used_sectors -= h.sector_count;
    if (s_ctrl.count > 0U) {
      s_ctrl.count--;
    }
    s_ctrl.total_evicted++;
    if (evicted != NULL) {
      (*evicted)++;
    }
  } else {
    /* Sector inside the live arc without a valid header = erased wrap gap. */
    s_ctrl.tail_sector = (tail + 1U) % APP_FLASH_SECTORS;
    if (s_ctrl.used_sectors > 0U) {
      s_ctrl.used_sectors--;
    }
  }
  return 0;
}

/* -------------------------------------------------------------------------- */
/* Public API                                                                 */
/* -------------------------------------------------------------------------- */
const app_flash_ctrl_t *app_flash_ctrl(void)
{
  return &s_ctrl;
}

int app_flash_init(void)
{
  uint8_t id[4] = {0, 0, 0, 0};
  uint32_t count = 0U;
  uint32_t bad_magic = 0U;
  uint32_t oldest_epoch = 0U, oldest_seq = 0U, oldest_sector = 0U;
  uint32_t newest_epoch = 0U, newest_seq = 0U, newest_end = 0U;
  uint32_t last_ts = 0U, last_sec = 0U, last_sc = 0U, last_len = 0U;
  uint32_t max_epoch = 0U;
  int have = 0;
  int rc = APP_FLASH_OK;
  uint32_t t0, t1;

  if (s_ready != 0U) {
    return APP_FLASH_OK;
  }

  flash_crc_init();
  memset(&s_ctrl, 0, sizeof(s_ctrl));
  s_ctrl.base_addr     = APP_FLASH_MEM_BASE;
  s_ctrl.total_sectors = APP_FLASH_SECTORS;

  t0 = HAL_GetTick();
  flash_handle_setup();
  flash_snapshot_mm();
  flash_begin();

  /* Make sure the device answers in 4-byte address mode (the FSBL already
   * entered it for the weight XIP window; B7 is harmless if repeated). */
  if (flash_cmd_nodata(FLASH_CMD_ENTER4B) != 0) {
    printf("[FLASH] enter 4-byte mode cmd failed\r\n");
    rc = APP_FLASH_ERR_IO;
    goto restore;
  }
  if (flash_read_id(id) != 0) {
    printf("[FLASH] read ID failed\r\n");
    rc = APP_FLASH_ERR_IO;
    goto restore;
  }
  printf("[FLASH] NOR ID %02X %02X %02X (manuf 0x%02X)\r\n",
         (unsigned)id[0], (unsigned)id[1], (unsigned)id[2], (unsigned)id[0]);
  if (id[0] != 0x20U) {
    printf("[FLASH] unexpected manufacturer ID 0x%02X (want 0x20)\r\n",
           (unsigned)id[0]);
    rc = APP_FLASH_ERR_IO;
    goto restore;
  }

  /* Boot scan: 4 KB stride, only read the 4 B magic first; a valid record is
   * jumped over in one step. */
  for (uint32_t s = 0U; s < APP_FLASH_SECTORS; ) {
    uint32_t magic = 0xFFFFFFFFUL;

    if (flash_read_dev(FLASH_DEV_ADDR(s), (uint8_t *)&magic, 4U) != 0) {
      rc = APP_FLASH_ERR_IO;
      goto restore;
    }
    if (magic == APP_FLASH_MAGIC) {
      app_flash_rec_hdr_t h;

      if (flash_read_dev(FLASH_DEV_ADDR(s), (uint8_t *)&h, sizeof(h)) != 0) {
        rc = APP_FLASH_ERR_IO;
        goto restore;
      }
      if (flash_hdr_valid(&h) && ((s + h.sector_count) <= APP_FLASH_SECTORS)) {
        count++;
        if (h.epoch > max_epoch) {
          max_epoch = h.epoch;
        }
        if (!have ||
            flash_key_lt(h.epoch, h.seq, oldest_epoch, oldest_seq)) {
          oldest_epoch  = h.epoch;
          oldest_seq    = h.seq;
          oldest_sector = s;
        }
        if (!have ||
            !flash_key_lt(h.epoch, h.seq, newest_epoch, newest_seq)) {
          newest_epoch = h.epoch;
          newest_seq   = h.seq;
          newest_end   = s + h.sector_count;
          last_ts      = h.ts_ms;
          last_sec     = s;
          last_sc      = h.sector_count;
          last_len     = h.total_len;
        }
        have = 1;
        s += h.sector_count;
        continue;
      }
      bad_magic++;
    }
    s++;
  }

  s_ctrl.build_epoch = max_epoch + 1U;
  if (have) {
    uint32_t resv;

    s_ctrl.count        = count;
    s_ctrl.tail_sector  = oldest_sector;
    s_ctrl.write_sector = newest_end % APP_FLASH_SECTORS;
    if (s_ctrl.write_sector == s_ctrl.tail_sector) {
      resv = APP_FLASH_SECTORS;   /* arc is exactly a full ring */
    } else if (s_ctrl.write_sector > s_ctrl.tail_sector) {
      resv = s_ctrl.write_sector - s_ctrl.tail_sector;
    } else {
      resv = APP_FLASH_SECTORS - s_ctrl.tail_sector + s_ctrl.write_sector;
    }
    s_ctrl.used_sectors     = resv;
    s_ctrl.total_records    = count;
    s_ctrl.last_seq         = newest_seq;
    s_ctrl.last_ts_ms       = last_ts;
    s_ctrl.last_sector      = last_sec;
    s_ctrl.last_sector_count = last_sc;
    s_ctrl.last_total_len   = last_len;
  } else {
    s_ctrl.count         = 0U;
    s_ctrl.tail_sector   = 0U;
    s_ctrl.write_sector  = 0U;
    s_ctrl.used_sectors  = 0U;
  }
  t1 = HAL_GetTick();
  s_ctrl.last_total_ms = t1 - t0;
  s_ready = 1U;

restore:
  if (flash_restore_mm() != 0) {
    if (rc == APP_FLASH_OK) {
      rc = APP_FLASH_ERR_IO;
    }
  }
  if (rc != APP_FLASH_OK) {
    s_ready = 0U;
  }
  if (rc == APP_FLASH_OK) {
    /* End-to-end check of the restored memory-mapped window.  The FSBL and
     * the LRUN App images both start with the STM32 header magic "STM2"
     * (little-endian 0x324D5453); the weights image at 0x71000000 starts
     * with 0xED04E3F2.  All-FF here means the window is unreadable, which is
     * NOT proof that the flash content was erased. */
    uint32_t w_boot = flash_mm_read32(0x70000000UL);
    uint32_t w_app  = flash_mm_read32(0x70100000UL);
    uint32_t w_wgt  = flash_mm_read32(0x71000000UL);

    printf("[FLASH] init ok: base=0x%08lX recs=%lu used=%lu/%lu "
           "tail=%lu write=%lu epoch=%lu bad=%lu last_seq=%lu scan=%lums\r\n",
           (unsigned long)APP_FLASH_MEM_BASE, (unsigned long)s_ctrl.count,
           (unsigned long)s_ctrl.used_sectors, (unsigned long)APP_FLASH_SECTORS,
           (unsigned long)s_ctrl.tail_sector, (unsigned long)s_ctrl.write_sector,
           (unsigned long)s_ctrl.build_epoch, (unsigned long)bad_magic,
           (unsigned long)s_ctrl.last_seq, (unsigned long)(t1 - t0));
    printf("[FLASH] mm chk: fsbl@0x70000000=%08lX app@0x70100000=%08lX "
           "wgt@0x71000000=%08lX (want 324D5453 324D5453 ED04E3F2)\r\n",
           (unsigned long)w_boot, (unsigned long)w_app, (unsigned long)w_wgt);
  } else {
    printf("[FLASH] init FAIL rc=%d\r\n", rc);
  }
  return rc;
}

int app_flash_append(uint32_t seq, uint32_t ts_ms,
                     const app_ring_det_t *dets, uint32_t ndet,
                     const uint8_t *jpeg, uint32_t jpeg_len,
                     uint32_t *out_sector, uint32_t *out_total_len)
{
  const uint8_t *det_b = (const uint8_t *)dets;
  uint32_t det_bytes, payload_len, total_raw, sc;
  uint32_t pcrc;
  uint32_t evicted = 0U;
  uint32_t rec_sector = 0U;
  uint32_t wrap_gap = 0U;
  uint32_t t0, t1 = 0U, t2 = 0U, t3 = 0U, t4 = 0U, t5 = 0U;
  uint32_t erase_ms = 0U;
  int fits = 0;
  int rc = APP_FLASH_OK;
  app_flash_rec_hdr_t hdr;
  uint8_t page[APP_FLASH_PAGE_SIZE];
  uint8_t hb[APP_FLASH_HDR_SIZE];

  if (s_ready == 0U) {
    return APP_FLASH_ERR_PARAM;
  }
  if ((jpeg == NULL) || (jpeg_len < 4U)) {
    return APP_FLASH_ERR_PARAM;
  }
  if (ndet > APP_FLASH_MAX_DET) {
    ndet = APP_FLASH_MAX_DET;
  }
  if ((ndet > 0U) && (dets == NULL)) {
    return APP_FLASH_ERR_PARAM;
  }

  det_bytes   = ndet * (uint32_t)sizeof(app_ring_det_t);
  payload_len = det_bytes + jpeg_len;
  total_raw   = APP_FLASH_HDR_AREA + payload_len;
  sc          = (total_raw + APP_FLASH_SECTOR_SIZE - 1UL) / APP_FLASH_SECTOR_SIZE;
  if ((sc == 0U) || (sc > APP_FLASH_SECTORS)) {
    s_ctrl.total_dropped++;
    return APP_FLASH_ERR_TOO_BIG;
  }

  /* Payload CRC over det[] + JPEG (same byte layout as programmed). */
  pcrc = 0xFFFFFFFFUL;
  if (det_bytes > 0U) {
    pcrc = flash_crc_add(pcrc, det_b, det_bytes);
  }
  pcrc = flash_crc_add(pcrc, jpeg, jpeg_len);
  pcrc = ~pcrc;

  memset(&hdr, 0, sizeof(hdr));
  hdr.magic         = APP_FLASH_MAGIC;
  hdr.version       = (uint16_t)APP_FLASH_VERSION;
  hdr.type          = (uint8_t)APP_FLASH_TYPE_KEYFRAME;
  hdr.flags         = (uint8_t)APP_FLASH_FLAG_VALID;
  hdr.seq           = seq;
  hdr.ts_ms         = ts_ms;
  hdr.det_count     = (uint8_t)ndet;
  hdr.payload_len   = payload_len;
  hdr.total_len     = sc * APP_FLASH_SECTOR_SIZE;
  hdr.sector_count  = sc;
  hdr.width         = (uint16_t)FRAME_W;
  hdr.height        = (uint16_t)FRAME_H;
  hdr.payload_crc32 = pcrc;
  hdr.epoch         = s_ctrl.build_epoch;
  hdr.header_crc32  = flash_crc32(&hdr,
                                  (uint32_t)offsetof(app_flash_rec_hdr_t,
                                                     header_crc32));

  t0 = HAL_GetTick();
  flash_begin();

  /* ---- 1. allocate space: evict oldest records until the record fits ----
   * Live records occupy the clockwise arc [tail, write) of length
   * used_sectors (including erased wrap gaps); free space is the complement. */
  for (;;) {
    uint32_t w = s_ctrl.write_sector;
    uint32_t t = s_ctrl.tail_sector;

    if (s_ctrl.used_sectors == 0U) {
      s_ctrl.write_sector = 0U;
      s_ctrl.tail_sector  = 0U;
      w = 0U;
      t = 0U;
    }
    fits = 0;
    wrap_gap = 0U;
    if ((sc <= APP_FLASH_SECTORS) &&
        (s_ctrl.used_sectors + sc <= APP_FLASH_SECTORS)) {
      if ((w + sc) <= APP_FLASH_SECTORS) {
        if ((t <= w) || ((w + sc) <= t)) {
          fits = 1;
        }
      } else {
        if ((t < w) && (sc <= t)) {
          fits = 1;
          wrap_gap = APP_FLASH_SECTORS - w;
        }
      }
    }
    if (fits != 0) {
      break;
    }
    if (s_ctrl.used_sectors == 0U) {
      break;
    }
    if (flash_evict_one(&evicted) != 0) {
      rc = APP_FLASH_ERR_IO;
      goto out;
    }
  }
  if (fits == 0) {
    s_ctrl.total_dropped++;
    rc = APP_FLASH_ERR_TOO_BIG;
    goto out;
  }
  if (wrap_gap != 0U) {
    s_ctrl.used_sectors += wrap_gap;
    s_ctrl.write_sector  = 0U;
    s_ctrl.wrapped++;
  }
  rec_sector = s_ctrl.write_sector;

  /* ---- 2. erase the target sectors (always: free sectors may hold remnants
   *         of a failed/torn record and are not guaranteed erased) ---- */
  if (flash_erase_sectors(rec_sector, sc) != 0) {
    rc = APP_FLASH_ERR_IO;
    goto out;
  }
  t1 = HAL_GetTick();
  erase_ms = t1 - t0;

  /* ---- 3. program payload pages starting at page 1 (offset 256) ---- */
  {
    uint32_t dev_base = FLASH_DEV_ADDR(rec_sector) + APP_FLASH_HDR_AREA;

    for (uint32_t off = 0U; off < payload_len; off += APP_FLASH_PAGE_SIZE) {
      uint32_t n = payload_len - off;
      if (n > APP_FLASH_PAGE_SIZE) {
        n = APP_FLASH_PAGE_SIZE;
      }
      for (uint32_t k = 0U; k < n; k++) {
        uint32_t idx = off + k;
        page[k] = (idx < det_bytes) ? det_b[idx] : jpeg[idx - det_bytes];
      }
      if (flash_program_dev(dev_base + off, page, n) != 0) {
        rc = APP_FLASH_ERR_IO;
        goto out;
      }
    }
  }
  t2 = HAL_GetTick();

  /* ---- 4. optional read-back of the payload + CRC compare ---- */
#if APP_FLASH_VERIFY_PAYLOAD
  {
    uint32_t crc = 0xFFFFFFFFUL;
    uint32_t dev = FLASH_DEV_ADDR(rec_sector) + APP_FLASH_HDR_AREA;
    uint32_t left = payload_len;

    while (left > 0U) {
      uint32_t n = (left > FLASH_READ_CHUNK) ? FLASH_READ_CHUNK : left;
      if (flash_read_dev(dev, page, n) != 0) {
        rc = APP_FLASH_ERR_IO;
        goto out;
      }
      crc = flash_crc_add(crc, page, n);
      dev += n;
      left -= n;
    }
    if (~crc != pcrc) {
      printf("[FLASH] payload verify FAIL seq=%lu sec=%lu crc=0x%08lX want=0x%08lX\r\n",
             (unsigned long)seq, (unsigned long)rec_sector,
             (unsigned long)(~crc), (unsigned long)pcrc);
      rc = APP_FLASH_ERR_VERIFY;
      goto out;
    }
  }
#endif
  t3 = HAL_GetTick();

  /* ---- 5. program the 64 B header page last (commit point) ---- */
  if (flash_program_dev(FLASH_DEV_ADDR(rec_sector), (const uint8_t *)&hdr,
                        (uint32_t)sizeof(hdr)) != 0) {
    rc = APP_FLASH_ERR_IO;
    goto out;
  }
  t4 = HAL_GetTick();

  /* ---- 6. read back and compare the header ---- */
  if (flash_read_dev(FLASH_DEV_ADDR(rec_sector), hb, sizeof(hb)) != 0) {
    rc = APP_FLASH_ERR_IO;
    goto out;
  }
  if ((memcmp(hb, &hdr, sizeof(hdr)) != 0) || !flash_hdr_valid(&hdr)) {
    printf("[FLASH] header verify FAIL seq=%lu sec=%lu\r\n",
           (unsigned long)seq, (unsigned long)rec_sector);
    rc = APP_FLASH_ERR_VERIFY;
    goto out;
  }
  t5 = HAL_GetTick();

  /* ---- 7. commit accounting ---- */
  s_ctrl.write_sector      = (rec_sector + sc) % APP_FLASH_SECTORS;
  s_ctrl.used_sectors     += sc;
  s_ctrl.count++;
  s_ctrl.total_records++;
  s_ctrl.last_seq          = seq;
  s_ctrl.last_ts_ms        = ts_ms;
  s_ctrl.last_sector       = rec_sector;
  s_ctrl.last_sector_count = sc;
  s_ctrl.last_total_len    = sc * APP_FLASH_SECTOR_SIZE;
  s_ctrl.last_erase_ms     = erase_ms;
  s_ctrl.last_prog_ms      = (t2 - t1) + (t4 - t3);
  s_ctrl.last_verify_ms    = (t3 - t2) + (t5 - t4);
  s_ctrl.last_total_ms     = t5 - t0;
  if (out_sector != NULL) {
    *out_sector = rec_sector;
  }
  if (out_total_len != NULL) {
    *out_total_len = sc * APP_FLASH_SECTOR_SIZE;
  }

out:
  if (rc != APP_FLASH_OK) {
    s_ctrl.total_failed++;
    s_ctrl.last_erase_ms  = 0U;
    s_ctrl.last_prog_ms   = 0U;
    s_ctrl.last_verify_ms = 0U;
    s_ctrl.last_total_ms  = HAL_GetTick() - t0;
  }
  (void)flash_restore_mm();
  return rc;
}
