# Dump the complete int8 XIP weight pool from the board.
# Range matches network_atonbuf.xSPI2.raw (4417569 bytes, 0x71000000..0x71436820).
set pagination off
set confirm off
dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/dumps/board_weights.bin 0x71000000 0x71436821
printf "board weights dumped: 0x71000000 .. 0x71436821\n"
detach
quit
