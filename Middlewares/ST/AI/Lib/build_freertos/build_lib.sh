#!/bin/bash
# 重新编译 ll_aton 库（FreeRTOS OSAL 版）
# 编译参数来源：build_local 下 .o 的 DWARF (DW_AT_producer) + .cproject 宏定义
# 唯一改动：LL_ATON_OSAL 从 BARE_METAL 改为 FREERTOS

set -e

GCC=/e/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-gcc
AR=/e/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-ar

ROOT="$(cd "$(dirname "$0")/../../../../.." && pwd)"
OUT="$ROOT/Middlewares/ST/AI/Lib/build_freertos"
SRC="$ROOT/Middlewares/ST/AI/Npu"

mkdir -p "$OUT"

# CPU/架构参数（来自 DW_AT_producer）
CPU_FLAGS="-mcpu=cortex-m55 -mcmse -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -march=armv8.1-m.main+fp.dp+mve"
OPT_FLAGS="-g3 -O0 -std=gnu11 -ffunction-sections -fdata-sections"

# 宏定义（.cproject Debug 配置，仅 OSAL 改动）
DEFINES="-DUSE_HAL_DRIVER -DSTM32N657xx -DLL_ATON_DUMP_DEBUG_API \
-DLL_ATON_PLATFORM=LL_ATON_PLAT_STM32N6 \
-DLL_ATON_OSAL=LL_ATON_OSAL_FREERTOS \
-DLL_ATON_RT_MODE=LL_ATON_RT_ASYNC \
-DLL_ATON_SW_FALLBACK -DLL_ATON_EB_DBG_INFO -DLL_ATON_DBG_BUFFER_INFO_EXCLUDED=1"

# include 路径
INCLUDES="-I$ROOT/Appli/Core/Inc \
-I$ROOT/Appli/X-CUBE-AI/App \
-I$ROOT/Appli/X-CUBE-AI \
-I$ROOT/Secure_nsclib \
-I$ROOT/Middlewares/Third_Party/FreeRTOS/Source/include \
-I$ROOT/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM55_NTZ/non_secure \
-I$ROOT/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 \
-I$ROOT/Middlewares/Third_Party/CMSIS/RTOS2/Include \
-I$ROOT/Middlewares/ST/AI/Inc \
-I$ROOT/Drivers/STM32N6xx_HAL_Driver/Inc \
-I$ROOT/Drivers/CMSIS/Device/ST/STM32N6xx/Include \
-I$ROOT/Drivers/STM32N6xx_HAL_Driver/Inc/Legacy \
-I$ROOT/Drivers/CMSIS/Include \
-I$ROOT/Middlewares/ST/AI/Npu/Devices/STM32N6XX \
-I$ROOT/Middlewares/ST/AI/Npu/ll_aton"

compile() {
    local src="$1"
    local obj="$OUT/$(basename "$src" .c).o"
    echo "CC   $(basename "$src")"
    "$GCC" $CPU_FLAGS $OPT_FLAGS $DEFINES $INCLUDES -c "$src" -o "$obj" \
        2> "$OUT/$(basename "$src" .c).err" || {
        echo "  !! FAILED: $(basename "$src")"
        cat "$OUT/$(basename "$src" .c).err"
        exit 1
    }
}

# 20 个源文件（与 build_local 一致）
compile "$SRC/ll_aton/ecloader.c"
compile "$SRC/ll_aton/ll_aton.c"
compile "$SRC/ll_aton/ll_aton_cipher.c"
compile "$SRC/ll_aton/ll_aton_dbgtrc.c"
compile "$SRC/ll_aton/ll_aton_debug.c"
compile "$SRC/ll_aton/ll_aton_lib.c"
compile "$SRC/ll_aton/ll_aton_lib_sw_operators.c"
compile "$SRC/ll_aton/ll_aton_osal_freertos.c"
compile "$SRC/ll_aton/ll_aton_profiler.c"
compile "$SRC/ll_aton/ll_aton_reloc_callbacks.c"
compile "$SRC/ll_aton/ll_aton_reloc_network.c"
compile "$SRC/ll_aton/ll_aton_rt_main.c"
compile "$SRC/ll_aton/ll_aton_runtime.c"
compile "$SRC/ll_aton/ll_aton_util.c"
compile "$SRC/ll_aton/ll_sw_float.c"
compile "$SRC/ll_aton/ll_sw_integer.c"
compile "$SRC/Devices/STM32N6XX/mcu_cache.c"
compile "$SRC/Devices/STM32N6XX/npu_cache.c"

echo ""
echo "=== 全部编译完成，共 $(ls "$OUT"/*.o 2>/dev/null | wc -l) 个 .o ==="
