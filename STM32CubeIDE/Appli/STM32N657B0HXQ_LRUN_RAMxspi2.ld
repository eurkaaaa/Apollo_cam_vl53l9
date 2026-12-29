/*
******************************************************************************
**
** @file        : STM32N6XX_LRUN.ld
**
** @author      : GPM Application Team
**
** @brief       : Linker script for STM32N6XX Device from STM32N6 series
**                      2048 KBytes RAM
**
**                Set heap size, stack size and stack location according
**                to application requirements.
**
**                Set memory bank area and size if external memory is used
**
**  Target      : STMicroelectronics STM32
**
**  Distribution: The file is distributed as is, without any warranty
**                of any kind.
**
******************************************************************************
** @attention
**
** Copyright (c) 2025 STMicroelectronics.
** All rights reserved.
**
** This software is licensed under terms that can be found in the LICENSE file
** in the root directory of this software component.
** If no LICENSE file comes with this software, it is provided AS-IS.
**
******************************************************************************
*/

/* Entry Point */
ENTRY(Reset_Handler)

/* Highest address of the user mode stack */
_estack = ORIGIN(RAM) + LENGTH(RAM); /* end of "RAM" Ram type memory */
_sstack = _estack - _Min_Stack_Size;

_Min_Heap_Size = 0x800;  /* required amount of heap */
/* Stack must cover the deepest X-CUBE-AI software-operator call chain:
 *   MX_X_CUBE_AI_Process  ~1200 B (DWT timing locals + printf)
 *   LL_ATON_RT_RunEpochBlock 24 B
 *   LL_ATON_End_EpochBlock_59 432 B (Resize_integer_sw_info on stack)
 *   ll_sw_forward_resize_integer 488 B (+ nested EmbedNets resize)
 *   plus printf/newlib, NPU ISR nesting, and FreeRTOS MSP usage.
 * The old 0x800 (2 KB) tripped Cortex-M55 MSPLIM at _sstack=0x341FF800
 * -> HardFault inside the SW resize operator with a corrupted backtrace.
 * 16 KB puts MSPLIM at 0x341FC000, still well above the NPU cpuRAM2
 * activation pool top (0x34190000), so no conflict. */
_Min_Stack_Size = 0x4000; /* 16 KB - was 0x800 (2 KB) */

/* Memories definition
 *
 * XSPI2 NOR (0x70000000, 64 MB = MT25QL512ABB) 的占用图：
 *
 *   0x70000000 .. 0x700FFFFF  引导区（LRUN 应用槽之前保留的 1 MB）
 *   0x70100000 .. 0x70FFFFFF  LRUN 应用镜像槽（FSBL 从这里拷贝，
 *                             见 FSBL/Core/Inc/stm32_extmem_conf.h 中
 *                             EXTMEM_LRUN_SOURCE_ADDRESS = 0x00100000）
 *   0x71000000 .. 0x71323938  .ai_weights（AI 参数，memory-mapped 读取）
 *
 * 把 EXTRAM 从 0x70000000 后移到 0x71000000 就是为了让它和应用镜像槽
 * 彻底分开：原来 .ai_weights 占 0x70000000..0x70323938，正好压住
 * 0x70100000 起的应用槽，独立启动（不接调试器）时 FSBL 会把权重当代码拷走。
 *
 * EXTRAM 的长度必须是 NOR 的剩余空间：0x74000000 - 0x71000000 = 48 MB。
 */
MEMORY
{
  ROM    (xrw)    : ORIGIN = 0x34000400,   LENGTH = 511K
  RAM    (xrw)    : ORIGIN = 0x34080000,   LENGTH = 1536K
  EXTRAM (rw)     : ORIGIN = 0x71000000,   LENGTH = 0x03000000
  HYPERRAM (xrw)  : ORIGIN = 0x90000000,   LENGTH = 0x04000000
}

/* Sections */
SECTIONS
{
  /* The startup code into "ROM" Rom type memory */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector)) /* Startup code */
    . = ALIGN(4);
  } >ROM

  /* The program code and other data into "ROM" Rom type memory */
  .text :
  {
    . = ALIGN(4);
    *(.text)           /* .text sections (code) */
    *(.text*)          /* .text* sections (code) */
    *(.glue_7)         /* glue arm to thumb code */
    *(.glue_7t)        /* glue thumb to arm code */
    *(.eh_frame)
    *(.RamFunc)        /* .RamFunc sections */
    *(.RamFunc*)       /* .RamFunc* sections */

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;        /* define a global symbols at end of code */
  } >ROM

  /* Constant data into "ROM" Rom type memory */
  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)         /* .rodata sections (constants, strings, etc.) */
    *(.rodata*)        /* .rodata* sections (constants, strings, etc.) */
    . = ALIGN(4);
  } >ROM

  .ARM.extab   : {
    . = ALIGN(4);
    *(.ARM.extab* .gnu.linkonce.armextab.*)
    . = ALIGN(4);
  } >ROM

  .ARM : {
    . = ALIGN(4);
    __exidx_start = .;
    *(.ARM.exidx*)
    __exidx_end = .;
    . = ALIGN(4);
  } >ROM

  .preinit_array     :
  {
    . = ALIGN(4);
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
    . = ALIGN(4);
  } >ROM

  .init_array :
  {
    . = ALIGN(4);
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)))
    KEEP (*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
    . = ALIGN(4);
  } >ROM

  .fini_array :
  {
    . = ALIGN(4);
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT(.fini_array.*)))
    KEEP (*(.fini_array*))
    PROVIDE_HIDDEN (__fini_array_end = .);
    . = ALIGN(4);
  } >ROM

  /* Used by the startup to initialize data */
  _sidata = LOADADDR(.data);

  /* Initialized data sections into "RAM" Ram type memory */
	.ai_weights :
	{
	    . = ALIGN(32);
	    __ai_weights_start__ = .;
	    KEEP(*(.ai_weights))
	    __ai_weights_end__ = .;
	} > EXTRAM  
 	
 	.ai_activations :
 	{
 	    . = ALIGN(32);
 	    __ai_activations_start__ = .;
 	    KEEP(*(.ai_activations))
 	    __ai_activations_end__ = .; 		
 	} > RAM
  
   .dcmipp_framebuffer (NOLOAD) :
  {
  . = ALIGN(32);
  __dcmipp_fb_start__ = .;
  KEEP(*(.dcmipp_framebuffer))
  KEEP(*(.dcmipp_framebuffer*))
  . = ALIGN(32);
  __dcmipp_fb_end__ = .;
  } > RAM

  .data :
  {
    . = ALIGN(4);
    _sdata = .;        /* create a global symbol at data start */
    *(.data)           /* .data sections */
    *(.data*)          /* .data* sections */

    . = ALIGN(4);
    _edata = .;        /* define a global symbol at data end */

  } >RAM AT> ROM

  .noncacheable :
  {
    . = ALIGN(8);
    __snoncacheable = .;/* create symbol for start of section */
    KEEP(*(.noncacheable))
    . = ALIGN(8);
    __enoncacheable = .;  /* create symbol for end of section */
  } > RAM

  .gnu.sgstubs :
  {
    _sNSCVeneer = .;
    . = ALIGN(4);
    *(.gnu.sgstubs*)   /* Secure Gateway stubs */
    . = ALIGN(4);
  } >ROM
  _eNSCVeneer = .;

  /* Uninitialized data section into "RAM" Ram type memory */
  . = ALIGN(4);
  .bss :
  {
    /* This is used by the startup in order to initialize the .bss section */
    _sbss = .;         /* define a global symbol at bss start */
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;         /* define a global symbol at bss end */
    __bss_end__ = _ebss;
  } >RAM

  /* User_heap_stack section, used to check that there is enough "RAM" Ram  type memory left */
  ._user_heap_stack :
  {
    . = ALIGN(8);
    PROVIDE ( end = . );
    PROVIDE ( _end = . );
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(8);
    __ram_app_end = .;
  } >RAM

  /* Guard: App RAM (.data/.bss/heap/stack, incl. the JPEG SRAM output buffer)
   * must stay below the NPU cpuRAM2 activation pool at 0x34100000. The 1536K
   * RAM region itself extends to 0x34200000, so without this assert the linker
   * would happily place app data on top of NPU activations (0x34100000-0x34190000). */
  ASSERT(__ram_app_end <= 0x34100000, "App RAM overflows into NPU cpuRAM2 pool at 0x34100000")

  /* Remove information from the compiler libraries */
  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}
