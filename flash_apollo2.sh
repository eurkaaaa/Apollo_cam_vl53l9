#!/bin/bash
# =============================================================================
#  Apollo_2 (STM32N6) 一键烧录脚本
#  ---------------------------------------------------------------------------
#  烧录清单（LRUN 双工程模型，全部烧到外部 XSPI2 NOR flash）：
#    1) Apollo_2_FSBL-Trusted.bin   -> 0x70000000  （FSBL，带 ST 签名头）
#    2) Apollo_2_Appli_LRUN.bin     -> 0x70100000  （应用，FSBL 上电拷到 0x34000000）
#    3) Apollo_2_Weights.bin        -> 0x71000000  （AI 权重，XIP 只读）
#
#  用法：
#    bash flash_apollo2.sh              # 只烧 Appli（最常用，改应用代码后）
#    bash flash_apollo2.sh all          # 烧全部三个镜像（换板 / 首次）
#    bash flash_apollo2.sh fsbl         # 只烧 FSBL
#    bash flash_apollo2.sh weights      # 只烧权重
#
#  前提：
#    - STM32CubeProgrammer CLI（STM32_Programmer_CLI.exe）可用
#    - 外部 flash loader：LRUN_STM32N6570DK.stldr 位于 ExternalLoader 目录
#    - 板子通过 ST-Link 连接电脑
# =============================================================================
set -u

# ---- 路径配置（按需修改）----
PROJ_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FSBL_BIN="$PROJ_ROOT/STM32CubeIDE/FSBL/Debug/Apollo_2_FSBL-Trusted.bin"
APPLI_BIN="$PROJ_ROOT/STM32CubeIDE/Appli/Debug/Apollo_2_Appli_LRUN.bin"
WEIGHTS_BIN="$PROJ_ROOT/STM32CubeIDE/Appli/Debug/Apollo_2_Weights.bin"

# STM32CubeProgrammer CLI 与外部 flash loader
PROG=""
for c in "/e/STM32CubeCLT_1.21.0/STM32CubeProgrammer/bin/STM32_Programmer_CLI.exe" \
         "/e/STM32CUBEPROGRAMMER/bin/STM32_Programmer_CLI.exe"; do
  if [ -x "$c" ]; then PROG="$c"; break; fi
done

LOADER_DIR=""
for d in "/e/STM32CubeCLT_1.21.0/STM32CubeProgrammer/bin/ExternalLoader" \
         "/e/STM32CUBEPROGRAMMER/bin/ExternalLoader" \
         "/e/STM32CUBEPROGRAMMER/api/lib/ExternalLoader"; do
  if [ -d "$d" ]; then LOADER_DIR="$d"; break; fi
done

# 连接方式：默认 ST-Link；可用环境变量覆盖（如 PROBE=SWD / 串口等）
PROBE="${PROBE:-SWD}"
CONNECT="${CONNECT:-port=SWD mode=UR}"

# ---- 参数解析 ----
MODE="${1:-appli}"
case "$MODE" in
  all)     TARGETS="fsbl appli weights" ;;
  fsbl)    TARGETS="fsbl" ;;
  appli)   TARGETS="appli" ;;
  weights) TARGETS="weights" ;;
  *) echo "用法: $0 [all|fsbl|appli|weights]（默认 appli）"; exit 1 ;;
esac

# ---- 前置检查 ----
if [ -z "$PROG" ]; then
  echo "错误：找不到 STM32_Programmer_CLI.exe"; exit 1
fi
if [ -z "$LOADER_DIR" ]; then
  echo "错误：找不到 ExternalLoader 目录（需 LRUN_STM32N6570DK.stldr）"; exit 1
fi
LOADER="$LOADER_DIR/LRUN_STM32N6570DK.stldr"
if [ ! -f "$LOADER" ]; then
  echo "警告：未找到 $LOADER"
  echo "      外部 flash 烧写需要 STM32N6 的 LRUN flash loader"
  echo "      请确认 stldr 文件名，必要时修改脚本里的 LOADER 变量"
fi

echo "=== Apollo_2 烧录 ==="
echo "Programmer : $PROG"
echo "Loader     : $LOADER"
echo "连接       : $CONNECT"
echo "目标       : $TARGETS"
echo ""

FAIL=0

# ---- 烧 FSBL ----
if echo "$TARGETS" | grep -q fsbl; then
  echo "[1/3] 烧录 FSBL -> 0x70000000"
  if [ ! -f "$FSBL_BIN" ]; then echo "  错误：找不到 $FSBL_BIN"; FAIL=1; else
    "$PROG" -c "$CONNECT" \
      -el "$LOADER" \
      -d "$FSBL_BIN" 0x70000000 || FAIL=1
  fi
fi

# ---- 烧 Appli ----
if echo "$TARGETS" | grep -q appli; then
  echo "[2/3] 烧录 Appli(LRUN) -> 0x70100000"
  if [ ! -f "$APPLI_BIN" ]; then echo "  错误：找不到 $APPLI_BIN"; FAIL=1; else
    "$PROG" -c "$CONNECT" \
      -el "$LOADER" \
      -d "$APPLI_BIN" 0x70100000 || FAIL=1
  fi
fi

# ---- 烧 Weights ----
if echo "$TARGETS" | grep -q weights; then
  echo "[3/3] 烧录 Weights -> 0x71000000"
  if [ ! -f "$WEIGHTS_BIN" ]; then echo "  错误：找不到 $WEIGHTS_BIN"; FAIL=1; else
    "$PROG" -c "$CONNECT" \
      -el "$LOADER" \
      -d "$WEIGHTS_BIN" 0x71000000 || FAIL=1
  fi
fi

echo ""
if [ "$FAIL" -eq 0 ]; then
  echo "=== 烧录完成 ==="
  echo "断电重启板子即可从 FSBL 启动并运行 Appli"
else
  echo "=== 烧录有失败项，请检查上方输出 ==="
  exit 1
fi
