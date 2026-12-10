#!/bin/bash
# Post-build: generate the two flashable images for the LRUN boot flow.
#
#   Apollo_2_Appli_LRUN.bin  -> flash @0x70100000  (FSBL copies 1 MB to 0x34000000)
#   Apollo_2_Weights.bin     -> flash @0x71000000  (.ai_weights, XIP via XSPI2)
#
# The LRUN image carries a real ST boot header produced by STM32_SigningTool_CLI
# (magic "STM32", 0x400 bytes with -align), matching the reference project's
# Apollo_Appli-Trusted.bin. FSBL jumps to dest + EXTMEM_HEADER_OFFSET (0x400),
# which lands exactly on the payload's first byte = vector table.
# NOTE: the payload handed to the SigningTool must be the RAW binary (vector
# table at offset 0) - do NOT pre-pad it, the header is the 0x400 padding.
set -u

BUILD_DIR="$(pwd)"
PROJ_ROOT="$(cd "$BUILD_DIR/../../.." && pwd)"
ELF="$BUILD_DIR/Apollo_2_Appli.elf"
APP_BIN="$BUILD_DIR/Apollo_2_Appli_LRUN.bin"
W_BIN="$BUILD_DIR/Apollo_2_Weights.bin"
TMP_BIN="$BUILD_DIR/.appli_lrun_payload.bin"

if [ ! -f "$ELF" ]; then
  echo "postbuild_lrun: 找不到 $ELF（请先编译出 elf）"
  exit 1
fi

OBJCOPY="${OBJCOPY:-}"
if [ -z "$OBJCOPY" ]; then
  if command -v arm-none-eabi-objcopy >/dev/null 2>&1; then
    OBJCOPY=arm-none-eabi-objcopy
  elif [ -x "/e/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-objcopy" ]; then
    OBJCOPY="/e/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-objcopy"
  else
    echo "postbuild_lrun: 找不到 arm-none-eabi-objcopy"
    exit 1
  fi
fi

SIGNTOOL="${SIGNTOOL:-}"
if [ -z "$SIGNTOOL" ]; then
  for c in "/e/STM32CUBEPROGRAMMER/bin/STM32_SigningTool_CLI.exe" \
           "E:/STM32CUBEPROGRAMMER/bin/STM32_SigningTool_CLI.exe"; do
    if [ -x "$c" ]; then SIGNTOOL="$c"; break; fi
  done
fi
if [ -z "$SIGNTOOL" ]; then
  echo "postbuild_lrun: 找不到 STM32_SigningTool_CLI.exe（可用 SIGNTOOL=... 环境变量指定）"
  exit 1
fi

# 1) 内部 RAM 部分：去掉所有不进 flash 镜像的段后再扁平化。
#    - .ai_weights: 独立生成 Weights.bin（0x71000000, XSPI2 NOR）
#    - .ai_activations: VMA 在 HYPERRAM(0x90000000)——易失区，运行时才有内容，
#      不剔除的话 objcopy 会把 0x34000400..0x90000000 的地址空洞拍平，
#      LRUN.bin 会膨胀到 1.5 GB
"$OBJCOPY" -O binary \
    --remove-section=.ai_weights \
    --remove-section=.ai_activations \
    "$ELF" "$TMP_BIN" || exit 1

# 2) 加 ST boot 头（开发模式 -nk，不签名，头 0x400 字节，魔数 "STM32"）。
#    头 + payload = Apollo_2_Appli_LRUN.bin，向量表落在偏移 0x400，
#    与 FSBL 的 dest + EXTMEM_HEADER_OFFSET(0x400) 严格对齐。
echo y | "$SIGNTOOL" -bin "$TMP_BIN" -nk -of 0x80000000 -t fsbl \
  -o "$APP_BIN" -hv 2.3 -dump "$APP_BIN" -align || exit 1
rm -f "$TMP_BIN"

# 3) 权重部分：int8 网络代码用 0x71000000 + offset 的 XIP 绝对地址，
#    必须与 Cube.AI 生成的 atonn 权重池镜像一致。ELF 里的 .ai_weights
#    来自旧版 network_data_params.c，只有 3,291,448 B，覆盖不到
#    0x71436820；因此优先直接使用工程根目录的完整 raw 镜像。
RAW_WEIGHTS="$PROJ_ROOT/network_atonbuf.xSPI2.raw"
if [ -f "$RAW_WEIGHTS" ]; then
  cp -f "$RAW_WEIGHTS" "$W_BIN" || exit 1
else
  echo "postbuild_lrun: 找不到 $RAW_WEIGHTS，回退到 ELF .ai_weights"
  "$OBJCOPY" -O binary --only-section=.ai_weights "$ELF" "$W_BIN" || exit 1
fi

sz_app=$(wc -c < "$APP_BIN" | tr -d ' ')
sz_w=$(wc -c < "$W_BIN" | tr -d ' ')

printf 'postbuild_lrun: LRUN.bin   %s (%d B, ST header 0x400 + payload) -> to 0x70100000\n' "$(basename "$APP_BIN")" "$sz_app"
printf 'postbuild_lrun: weight.bin    %s (%d B) -> to 0x71000000\n' "$(basename "$W_BIN")" "$sz_w"
exit 0
