# Dump the HyperRAM image-log ring buffer (0x906AD000 .. 0x90800000, 1,388,544 B).
# 1) Halt the target in the CubeIDE debugger.
# 2) In the gdb console:  source D:/STM32/STM32CubeIDE/Apollo_2/Tools/dump_ring.gdb
# 3) On the PC:           python Tools/replay_ring.py ring.bin
dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/ring.bin 0x906AD000 0x90800000
# Control block fields (magic/version/hdr_size/data_addr/data_size/idx_addr/
# idx_capacity/write_off/head/count/used/total_records/...)
x/17wx 0x906AD000
