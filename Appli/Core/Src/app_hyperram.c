/**
  ******************************************************************************
  * @file    app_hyperram.c
  * @brief   HyperRAM bring-up for the AI activation window (XSPI1 @ 0x90000000).
  *
  * Ported from Apollo_base (Components/extmem/Src/hyperram.c,
  * Components/extmem/Inc/hyperram_cfg.h, Drivers/board/Src/board_extmem.c).
  *
  * Board facts (confirmed for Apollo_2):
  *   - XSPI1, port 1, chip select nCS2 (pin PO1)
  *   - kernel clock = IC3 = PLL1/6 = 200 MHz
  *   - device: HyperBus HyperRAM, 64 Mbit / 8 MB, ID 0x0C91 / 0x0001
  *
  * Runtime model: the controller is programmed once at a slow boot prescaler,
  * the device ID and CR0 are checked, the fastest prescaler that survives a
  * read/write self-test is kept, and finally the handle is pushed to CMD_CFG so
  * that HAL_XSPI_MemoryMapped() can be called.
  ******************************************************************************
  */

#include <stdio.h>
#include <string.h>

#include "app_hyperram.h"
#include "xspi.h"
#include "app_log.h"

/* -------------------------------------------------------------------------- */
/* Device / controller constants                                              */
/* -------------------------------------------------------------------------- */
#define HR_KERNEL_HZ            200000000UL   /* XSPI1 kernel = IC3 = PLL1/3 (600/3) */
#define HR_PRESCALER_BOOT       12U           /* ~15.4 MHz for ID / CR0 access */
#define HR_CS_HIGH_TIME         2U
#define HR_FIFO_THRESHOLD       1U
#define HR_MAXTRAN              128U          /* DCR3 prefetch length          */
#define HR_MM_TIMEOUT_CK        0xFFFFU       /* LPTR: max wait before releasing CS */
#define HR_REFRESH_CK           190UL
#define HR_XFER_TIMEOUT_MS      1000U
#define HR_ALIGN_MASK           1U            /* array access is 16-bit wide   */

/* Device identification */
#define HR_ID0_EXPECT           0x0C91U       /* 64 Mb / 13 rows / Infineon    */
#define HR_ID1_EXPECT           0x0001U

/* CR0 presets */
#define HR_CR0_POR              0x8F2FU       /* IL = 7                        */
#define HR_CR0_PREV             0x8FEDU       /* IL = 3, legacy config         */
#define HR_CR0_FINAL            0x8FFDU       /* IL = 4, fixed latency, 64 B   */

/* Dummy cycles: read = 2*IL, write = 2*IL + 1 (RWDS turnaround) */
#define HR_RD_DUMMY_POR         14U
#define HR_WR_DUMMY_POR         15U
#define HR_REG_DUMMY_POR        14U
#define HR_RD_DUMMY             8U
#define HR_WR_DUMMY             9U
#define HR_REG_DUMMY            6U

/* 16-bit instruction frames (same byte on both CK edges) */
#define HR_CMD_ARRAY_READ       0xEEEEU
#define HR_CMD_ARRAY_WRITE      0xDEDEU
#define HR_CMD_WRITE_ENABLE     0x0606U
#define HR_CMD_READ_ANY_REG     0x6565U
#define HR_CMD_WRITE_ANY_REG    0x7171U
#define HR_CMD_READ_ID          0x9F9FU

/* Register addresses (big endian in register space) */
#define HR_REG_ID0              0x00000000UL
#define HR_REG_CR0              0x00000004UL

/* MPU window */
#define HR_MPU_REGION           7U            /* 0..6 unused in this project   */
#define HR_MPU_ATTR_NUMBER      MPU_ATTRIBUTES_NUMBER0
#define HR_MPU_ATTR_NC          0x44U         /* Normal, non-cacheable         */

/* -------------------------------------------------------------------------- */
/* State                                                                      */
/* -------------------------------------------------------------------------- */
static XSPI_HandleTypeDef *s_xspi;
static uint32_t            s_ck_hz;
static uint8_t             s_ready;

static void xspi_recover(void);

/* -------------------------------------------------------------------------- */
/* Indirect command primitives                                                */
/* -------------------------------------------------------------------------- */
static void cmd_prep(XSPI_RegularCmdTypeDef *cmd, uint32_t opcode)
{
    memset(cmd, 0, sizeof(*cmd));
    cmd->OperationType      = HAL_XSPI_OPTYPE_COMMON_CFG;
    cmd->Instruction        = opcode;
    cmd->InstructionMode    = HAL_XSPI_INSTRUCTION_8_LINES;
    cmd->InstructionWidth   = HAL_XSPI_INSTRUCTION_16_BITS;
    cmd->InstructionDTRMode = HAL_XSPI_INSTRUCTION_DTR_ENABLE;
    cmd->AddressMode        = HAL_XSPI_ADDRESS_NONE;
    cmd->AlternateBytesMode = HAL_XSPI_ALT_BYTES_NONE;
    cmd->DataMode           = HAL_XSPI_DATA_NONE;
    cmd->DataLength         = 0U;
    cmd->DummyCycles        = 0U;
    cmd->DQSMode            = HAL_XSPI_DQS_DISABLE;
}

static void cmd_addr(XSPI_RegularCmdTypeDef *cmd, uint32_t addr)
{
    cmd->Address        = addr;
    cmd->AddressMode    = HAL_XSPI_ADDRESS_8_LINES;
    cmd->AddressWidth   = HAL_XSPI_ADDRESS_32_BITS;
    cmd->AddressDTRMode = HAL_XSPI_ADDRESS_DTR_ENABLE;
}

static void cmd_data(XSPI_RegularCmdTypeDef *cmd, uint32_t len, uint32_t dummy)
{
    cmd->DataMode    = HAL_XSPI_DATA_8_LINES;
    cmd->DataDTRMode = HAL_XSPI_DATA_DTR_ENABLE;
    cmd->DataLength  = len;
    cmd->DummyCycles = dummy;
    cmd->DQSMode     = HAL_XSPI_DQS_ENABLE;
}

static int exec_nodata(uint32_t opcode)
{
    XSPI_RegularCmdTypeDef cmd;

    cmd_prep(&cmd, opcode);
    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    return 0;
}

static int wren(void)
{
    return exec_nodata(HR_CMD_WRITE_ENABLE);
}

static int wait_idle(void)
{
    uint32_t start = HAL_GetTick();

    while ((s_xspi->Instance->SR & XSPI_SR_BUSY) != 0U)
    {
        if ((HAL_GetTick() - start) > HR_XFER_TIMEOUT_MS)
        {
            return -1;
        }
    }
    return 0;
}

/* A HAL call that times out returns, but the hardware keeps running the
 * unfinished operation: BUSY stays stuck and every later command fails.
 * Abort the pending transfer and clear the sticky flags so the next
 * prescaler (or the next bring-up attempt) gets a clean controller. */
static void xspi_recover(void)
{
    uint32_t start = HAL_GetTick();

    SET_BIT(s_xspi->Instance->CR, XSPI_CR_ABORT);
    while ((s_xspi->Instance->SR & XSPI_SR_BUSY) != 0U)
    {
        if ((HAL_GetTick() - start) > HR_XFER_TIMEOUT_MS)
        {
            break;
        }
    }
    SET_BIT(s_xspi->Instance->FCR,
            XSPI_FCR_CTEF | XSPI_FCR_CTCF | XSPI_FCR_CSMF | XSPI_FCR_CTOF);
    s_xspi->ErrorCode = HAL_XSPI_ERROR_NONE;
    s_xspi->State     = HAL_XSPI_STATE_READY;
}

/* -------------------------------------------------------------------------- */
/* Device access                                                              */
/* -------------------------------------------------------------------------- */
static int read_id(uint16_t *id0, uint16_t *id1)
{
    XSPI_RegularCmdTypeDef cmd;
    uint8_t rx[4];

    cmd_prep(&cmd, HR_CMD_READ_ID);
    cmd_addr(&cmd, HR_REG_ID0);            /* ID0 + ID1 as one 4 B burst     */
    cmd_data(&cmd, sizeof(rx), HR_REG_DUMMY_POR);

    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    if (HAL_XSPI_Receive(s_xspi, rx, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }

    *id0 = (uint16_t)(((uint16_t)rx[0] << 8) | rx[1]);
    *id1 = (uint16_t)(((uint16_t)rx[2] << 8) | rx[3]);
    return 0;
}

static int reg_read(uint32_t addr, uint16_t *val, uint32_t dummy)
{
    XSPI_RegularCmdTypeDef cmd;
    uint8_t rx[2];

    cmd_prep(&cmd, HR_CMD_READ_ANY_REG);
    cmd_addr(&cmd, addr);
    cmd_data(&cmd, sizeof(rx), dummy);

    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    if (HAL_XSPI_Receive(s_xspi, rx, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }

    *val = (uint16_t)(((uint16_t)rx[0] << 8) | rx[1]);
    return 0;
}

static int reg_write(uint32_t addr, uint16_t val)
{
    XSPI_RegularCmdTypeDef cmd;
    uint8_t tx[2];

    tx[0] = (uint8_t)(val >> 8);
    tx[1] = (uint8_t)(val & 0xFFU);

    if (wren() != 0)
    {
        return -1;
    }

    cmd_prep(&cmd, HR_CMD_WRITE_ANY_REG);
    cmd_addr(&cmd, addr);
    cmd_data(&cmd, sizeof(tx), 0U);        /* register write has no dummy    */

    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    if (HAL_XSPI_Transmit(s_xspi, tx, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }

    /* a successful register write clears WEL: set it again for array writes */
    return wren();
}

static int array_read(uint32_t addr, uint8_t *buf, uint32_t len)
{
    XSPI_RegularCmdTypeDef cmd;

    if (((len & HR_ALIGN_MASK) != 0U) || (len == 0U))
    {
        return -1;
    }

    cmd_prep(&cmd, HR_CMD_ARRAY_READ);
    cmd_addr(&cmd, addr & ~HR_ALIGN_MASK);
    cmd_data(&cmd, len, HR_RD_DUMMY);

    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    if (HAL_XSPI_Receive(s_xspi, buf, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    return 0;
}

static int array_write(uint32_t addr, const uint8_t *buf, uint32_t len)
{
    XSPI_RegularCmdTypeDef cmd;

    if (((len & HR_ALIGN_MASK) != 0U) || (len == 0U))
    {
        return -1;
    }

    if (wren() != 0)
    {
        return -1;
    }

    cmd_prep(&cmd, HR_CMD_ARRAY_WRITE);
    cmd_addr(&cmd, addr & ~HR_ALIGN_MASK);
    cmd_data(&cmd, len, HR_WR_DUMMY);

    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    if (HAL_XSPI_Transmit(s_xspi, buf, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }
    return 0;
}

/* -------------------------------------------------------------------------- */
/* Controller configuration                                                   */
/* -------------------------------------------------------------------------- */
static int ctrl_init(uint32_t prescaler, uint32_t refresh)
{
    XSPI_InitTypeDef *init = &s_xspi->Init;

    if (s_xspi->State != HAL_XSPI_STATE_RESET)
    {
//        printf("HYPERRAM: handle not in RESET, MX_XSPI1_Init() must stay suppressed\r\n");
//        return -1;
    	s_xspi->State = HAL_XSPI_STATE_RESET;
    }

    s_xspi->Instance = XSPI1;
    s_xspi->Timeout  = HR_XFER_TIMEOUT_MS;

    /* DCR programming is done with the controller disabled */
//   HAL_XSPI_DISABLE(s_xspi);

    init->FifoThresholdByte       = HR_FIFO_THRESHOLD;
    init->MemoryMode              = HAL_XSPI_SINGLE_MEM;
    init->MemoryType              = HAL_XSPI_MEMTYPE_MICRON;
    init->MemorySize              = HAL_XSPI_SIZE_64MB;   /* 64 Mbit = 8 MB   */
    init->ChipSelectHighTimeCycle = HR_CS_HIGH_TIME;
    init->FreeRunningClock        = HAL_XSPI_FREERUNCLK_DISABLE;
    init->ClockMode               = HAL_XSPI_CLOCK_MODE_0;
    init->WrapSize                = HAL_XSPI_WRAP_NOT_SUPPORTED;
    init->ClockPrescaler          = prescaler;
    init->SampleShifting          = HAL_XSPI_SAMPLE_SHIFT_NONE;
    init->DelayHoldQuarterCycle   = HAL_XSPI_DHQC_DISABLE;
    init->ChipSelectBoundary      = HAL_XSPI_BONDARYOF_NONE;
    init->MaxTran                 = HR_MAXTRAN;
    init->Refresh                 = refresh;
    init->MemorySelect            = HAL_XSPI_CSSEL_NCS2; /* board: PO1 = nCS2  */

    return (HAL_XSPI_Init(s_xspi) == HAL_OK) ? 0 : -1;
}

/* Switch the run prescaler straight in DCR2: a second HAL_XSPI_Init() would be
 * a no-op because the handle is no longer in RESET state. */
static int set_prescaler(uint32_t prescaler)
{
    if (wait_idle() != 0)
    {
        xspi_recover();
        return -1;
    }

    MODIFY_REG(s_xspi->Instance->DCR2, XSPI_DCR2_PRESCALER,
               (prescaler << XSPI_DCR2_PRESCALER_Pos));
    s_xspi->Init.ClockPrescaler = prescaler;

    if (wait_idle() != 0)
    {
        xspi_recover();
        return -1;
    }
    return 0;
}

/* Push the handle to CMD_CFG (WRITE_CFG then READ_CFG): the only state from
 * which HAL_XSPI_MemoryMapped() is accepted. */
static int arm_mm(void)
{
    XSPI_RegularCmdTypeDef cmd;

    if (wren() != 0)
    {
        return -1;
    }

    cmd_prep(&cmd, HR_CMD_ARRAY_WRITE);
    cmd_addr(&cmd, 0U);
    cmd_data(&cmd, 8U, HR_WR_DUMMY);
    cmd.OperationType = HAL_XSPI_OPTYPE_WRITE_CFG;
    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }

    cmd_prep(&cmd, HR_CMD_ARRAY_READ);
    cmd_addr(&cmd, 0U);
    cmd_data(&cmd, 8U, HR_RD_DUMMY);
    cmd.OperationType = HAL_XSPI_OPTYPE_READ_CFG;
    if (HAL_XSPI_Command(s_xspi, &cmd, HR_XFER_TIMEOUT_MS) != HAL_OK)
    {
        xspi_recover();
        return -1;
    }

    return 0;
}

/* -------------------------------------------------------------------------- */
/* Board layer: XSPIM routing + MPU window                                    */
/* -------------------------------------------------------------------------- */
/* XSPIM->CR is shared by XSPI1 and XSPI2: plain read-modify-write only, no
 * HAL_XSPIM_Config(), which would clear the XSPI2 enable bit and the running
 * code/data would lose the NOR window. */
static int route_assert(void)
{
    uint32_t cr = XSPIM->CR;

    /* XSPI1 -> port 1, chip select forced to nCS2, Req2AckTime = 1 cycle
     * (the field stores time-1, hence cleared). */
    cr |= XSPIM_CR_CSSEL_OVR_EN | XSPIM_CR_CSSEL_OVR_O1;
    cr &= ~XSPIM_CR_REQ2ACK_TIME;
    XSPIM->CR = cr;

    return 0;
}

static int mpu_window_config(void)
{
    MPU_Attributes_InitTypeDef attributes;
    MPU_Region_InitTypeDef     region;

    attributes.Number     = HR_MPU_ATTR_NUMBER;
    attributes.Attributes = HR_MPU_ATTR_NC;
    HAL_MPU_ConfigMemoryAttributes(&attributes);

    region.Enable           = MPU_REGION_ENABLE;
    region.Number           = HR_MPU_REGION;
    region.AttributesIndex  = HR_MPU_ATTR_NUMBER;
    region.BaseAddress      = APP_HYPERRAM_BASE;
    region.LimitAddress     = APP_HYPERRAM_BASE + APP_HYPERRAM_SIZE - 1UL;
    region.AccessPermission = MPU_REGION_PRIV_RW;
    region.DisableExec      = MPU_INSTRUCTION_ACCESS_DISABLE;
    region.DisablePrivExec  = MPU_PRIV_INSTRUCTION_ACCESS_DISABLE;
    region.IsShareable      = MPU_ACCESS_NOT_SHAREABLE;
    HAL_MPU_ConfigRegion(&region);

    /* Everything else keeps the default memory map */
    HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

    /* Drop any stale line cached under the previous (default) attributes */
    SCB_CleanInvalidateDCache();

    return 0;
}

/* -------------------------------------------------------------------------- */
/* Self-test and bring-up                                                     */
/* -------------------------------------------------------------------------- */
static int selftest(uint32_t *fail_addr)
{
    static const uint8_t pattern[8] = {0xC3U, 0xC2U, 0xC1U, 0xC0U,
                                       0xC7U, 0xC6U, 0xC5U, 0xC4U};
    const uint8_t edge[2] = {0x5AU, 0xA5U};
    uint8_t  buf[8];
    uint32_t i;

    if (array_write(0x40U, pattern, sizeof(pattern)) != 0)
    {
        if (fail_addr != NULL) { *fail_addr = 0x40U; }
        return -1;
    }
    memset(buf, 0, sizeof(buf));
    if (array_read(0x40U, buf, sizeof(buf)) != 0)
    {
        if (fail_addr != NULL) { *fail_addr = 0x40U; }
        return -1;
    }
    for (i = 0U; i < sizeof(buf); i++)
    {
        if (buf[i] != pattern[i])
        {
            if (fail_addr != NULL) { *fail_addr = 0x40U + i; }
            return -1;
        }
    }

    if (array_write(APP_HYPERRAM_SIZE - 2U, edge, sizeof(edge)) != 0)
    {
        if (fail_addr != NULL) { *fail_addr = APP_HYPERRAM_SIZE - 2U; }
        return -1;
    }
    buf[0] = 0U;
    buf[1] = 0U;
    if (array_read(APP_HYPERRAM_SIZE - 2U, buf, 2U) != 0)
    {
        if (fail_addr != NULL) { *fail_addr = APP_HYPERRAM_SIZE - 2U; }
        return -1;
    }
    if ((buf[0] != edge[0]) || (buf[1] != edge[1]))
    {
        if (fail_addr != NULL) { *fail_addr = APP_HYPERRAM_SIZE - 2U; }
        return -1;
    }

    return 0;
}

static int bringup(void)
{
    /* Debug run speed sweep: start well below the 66 MHz setting so we can
     * tell whether memory-mapped write corruption is a timing-margin issue.
     *   kernel 200 MHz: prescaler 3 -> 50 MHz, prescaler 4 -> 40 MHz */
    static const uint32_t prescalers[] = {3U, 4U};
    uint16_t id0 = 0U;
    uint16_t id1 = 0U;
    uint16_t cr0 = 0U;
    uint32_t fail_addr = 0U;
    uint32_t i;

    s_xspi = &hxspi1;

    if (ctrl_init(HR_PRESCALER_BOOT, 0U) != 0)
    {
        printf("HYPERRAM: controller init failed\r\n");
        return -1;
    }

    if (read_id(&id0, &id1) != 0)
    {
        printf("HYPERRAM: ID read failed\r\n");
        return -1;
    }
    if ((id0 != HR_ID0_EXPECT) || (id1 != HR_ID1_EXPECT))
    {
        printf("HYPERRAM: ID %04X/%04X, expected %04X/%04X (check nCS2 wiring)\r\n",
               id0, id1, HR_ID0_EXPECT, HR_ID1_EXPECT);
        return -1;
    }

    if (reg_read(HR_REG_CR0, &cr0, HR_REG_DUMMY_POR) != 0)
    {
        printf("HYPERRAM: CR0 read failed\r\n");
        return -1;
    }
    if ((cr0 == (uint16_t)HR_CR0_POR) || (cr0 == (uint16_t)HR_CR0_PREV))
    {
        if (reg_write(HR_REG_CR0, (uint16_t)HR_CR0_FINAL) != 0)
        {
            printf("HYPERRAM: CR0 write failed\r\n");
            return -1;
        }
        if ((reg_read(HR_REG_CR0, &cr0, HR_REG_DUMMY) != 0) ||
            (cr0 != (uint16_t)HR_CR0_FINAL))
        {
            printf("HYPERRAM: CR0 readback %04X, expected %04X\r\n",
                   cr0, HR_CR0_FINAL);
            return -1;
        }
    }
    else if (cr0 != (uint16_t)HR_CR0_FINAL)
    {
        printf("HYPERRAM: CR0 %04X unexpected\r\n", cr0);
        return -1;
    }

    /* Run speed: keep the fastest prescaler that survives the self-test */
    for (i = 0U; i < (sizeof(prescalers) / sizeof(prescalers[0])); i++)
    {
        if (set_prescaler(prescalers[i]) != 0)
        {
            continue;
        }
        /* Refresh only matters for the run configuration */
        MODIFY_REG(s_xspi->Instance->DCR4, XSPI_DCR4_REFRESH, HR_REFRESH_CK);
        s_xspi->Init.Refresh = HR_REFRESH_CK;

        if (selftest(&fail_addr) == 0)
        {
            s_ck_hz = HR_KERNEL_HZ / (prescalers[i] + 1U);
            break;
        }
        printf("HYPERRAM: self-test failed at %lu MHz (addr 0x%08lX)\r\n",
               (unsigned long)(HR_KERNEL_HZ / ((prescalers[i] + 1U) * 1000000UL)),
               (unsigned long)fail_addr);
    }

    if (i >= (sizeof(prescalers) / sizeof(prescalers[0])))
    {
        printf("HYPERRAM: no working clock setting\r\n");
        return -1;
    }

    if (arm_mm() != 0)
    {
        printf("HYPERRAM: memory-mapped arm failed\r\n");
        return -1;
    }

    printf("HYPERRAM: ready, 8 MB @0x%08lX, CK=%lu MHz\r\n",
           (unsigned long)APP_HYPERRAM_BASE,
           (unsigned long)(s_ck_hz / 1000000UL));
    return 0;
}

/* -------------------------------------------------------------------------- */
/* Public API                                                                 */
/* -------------------------------------------------------------------------- */
int app_hyperram_init(void)
{
    XSPI_MemoryMappedTypeDef mm;

    if (s_ready != 0U)
    {
        return APP_HYPERRAM_OK;
    }

    if (route_assert() != 0)
    {
        return APP_HYPERRAM_ERR_ROUTE;
    }

    if (bringup() != 0)
    {
        return APP_HYPERRAM_ERR_DEVICE;
    }

    if (mpu_window_config() != 0)
    {
        return APP_HYPERRAM_ERR_MPU;
    }

    memset(&mm, 0, sizeof(mm));
    mm.TimeOutActivation  = HAL_XSPI_TIMEOUT_COUNTER_ENABLE;
    mm.TimeoutPeriodClock = HR_MM_TIMEOUT_CK;
    mm.NoPrefetchData     = HAL_XSPI_AUTOMATIC_PREFETCH_ENABLE;
    mm.NoPrefetchAXI      = HAL_XSPI_AXI_PREFETCH_ENABLE;

    if (HAL_XSPI_MemoryMapped(s_xspi, &mm) != HAL_OK)
    {
        printf("HYPERRAM: memory-mapped entry failed (state %d)\r\n",
               (int)s_xspi->State);
        return APP_HYPERRAM_ERR_MM;
    }

    s_ready = 1U;
    return APP_HYPERRAM_OK;
}

uint32_t app_hyperram_clock_hz(void)
{
    return s_ck_hz;
}
