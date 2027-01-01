# Dump the 32 MB NOR flash log region (XSPI2 memory-mapped window
# 0x72000000..0x74000000) to a file for Tools/replay_flash.py.
#
# Usage in STM32CubeIDE / arm-none-eabi-gdb (any thread stopped, CPU halted):
#   source D:/STM32/STM32CubeIDE/Apollo_2/Tools/dump_flash.gdb
#
# Notes:
#   - The target must be halted.  If a plain "dump binary memory" fails with
#     "Cannot access memory", set a breakpoint in ProcessTask (e.g. after
#     app_flash_append()) or press the pause button, then retry.
#   - Memory-mapped reads at 0x72000000 go through the XSPI2 window the FSBL
#     configured; the firmware restores that mode after every append, so the
#     dump is safe whenever the CPU is stopped outside app_flash_append().
#   - For a partial dump only the first N bytes are needed; the replay tool
#     scans whichever whole 4 KB sectors are present.

set pagination off
printf "dumping 0x72000000..0x74000000 (32 MB) -> flash.bin ...\n"
dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/flash.bin 0x72000000 0x74000000
printf "done. run: python Tools/replay_flash.py flash.bin\n"
