# Dump the first-frame hardware JPEG result from the running target.
#
# Usage (STM32CubeIDE Debugger Console, or arm-none-eabi-gdb attached to the
# ST-LINK GDB server with Apoll_2_Appli.elf symbols loaded, target halted):
#
#   source D:/STM32/STM32CubeIDE/Apollo_2/Tools/dump_first_jpeg.gdb
#
# It prints the probe status/size and writes the compressed JPEG stream to
# D:/STM32/STM32CubeIDE/Apollo_2/first_frame.jpg
#
# Note: s_out_buf / g_jpeg_probe_* live in the running application image, so
# the debug session must have Debug/Apollo_2_Appli.elf loaded and the target
# must be halted (Halt / Suspend) while the command executes.  The probe runs
# once on the first processed frame; the result stays valid afterwards.

set pagination off

printf "[jpeg-dump] rc=%d seq=%u size=%u ms=%u\n", g_jpeg_probe_rc, g_jpeg_probe_seq, g_jpeg_probe_size, g_jpeg_probe_ms

if g_jpeg_probe_size == 0
  printf "[jpeg-dump] no data: probe has not run yet or failed (rc=%d)\n", g_jpeg_probe_rc
else
  if g_jpeg_probe_size > 262144
    printf "[jpeg-dump] size=%u exceeds output buffer (262144 B), refusing\n", g_jpeg_probe_size
  else
    dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/first_frame.jpg &s_out_buf[0] &s_out_buf[g_jpeg_probe_size]
    printf "[jpeg-dump] wrote D:/STM32/STM32CubeIDE/Apollo_2/first_frame.jpg (%u bytes)\n", g_jpeg_probe_size
  end
end
