# Chunked, retrying dump of the HyperRAM image-log ring (0x906AD000..0x90800000).
#
# Why: a single `dump binary memory` issues page-sized (4 KB) debug reads and
# aborts on the first transient failure ("Cannot access memory at 0x906c5000").
# The XSPI1 bus is shared with continuous camera DMA (and NPU weight reads), so
# a long debug read can time out transiently. This script reads in small chunks,
# retries each chunk, and splits a chunk in halves when it keeps failing.
#
# Usage (gdb console, CPU halted):
#   source D:/STM32/STM32CubeIDE/Apollo_2/Tools/dump_ring_retry.gdb
# Then on the PC:
#   python Tools/replay_ring.py ring.bin

python
import gdb
import time

BASE = 0x906AD000
END = 0x90800000
OUT = r"D:/STM32/STM32CubeIDE/Apollo_2/ring.bin"
CHUNK = 1024          # bytes per debug read
RETRY = 5             # attempts before splitting
MIN_SPLIT = 4         # smallest unit before giving up on an address

stats = {"reads": 0, "retries": 0, "splits": 0, "bad_bytes": 0, "bad_ranges": []}


def read_chunk(addr, size):
    last_err = None
    for _ in range(RETRY):
        stats["reads"] += 1
        try:
            b = bytes(gdb.selected_inferior().read_memory(addr, size))
            if len(b) == size:
                return b
            last_err = "short read %d/%d" % (len(b), size)
        except Exception as e:  # gdb.MemoryError / gdb.error
            last_err = e
        stats["retries"] += 1
        time.sleep(0.01)

    if size <= MIN_SPLIT:
        stats["bad_bytes"] += size
        stats["bad_ranges"].append((addr, size, str(last_err)))
        print("[dump] UNREADABLE 0x%08X (%d B): %s" % (addr, size, last_err))
        return b"\x00" * size

    stats["splits"] += 1
    mid = ((size // 2) // 4) * 4
    if mid == 0:
        mid = size // 2
    if mid == 0:
        mid = 1
    return read_chunk(addr, mid) + read_chunk(addr + mid, size - mid)


data = bytearray()
addr = BASE
t0 = time.time()
while addr < END:
    n = min(CHUNK, END - addr)
    data += read_chunk(addr, n)
    addr += n
    if ((addr - BASE) % (128 * 1024)) == 0:
        print("[dump] 0x%08X / 0x%08X  (%d B, %.1fs)" % (
            addr, END, len(data), time.time() - t0))

with open(OUT, "wb") as f:
    f.write(data)

print("[dump] wrote %d B to %s" % (len(data), OUT))
print("[dump] reads=%d retries=%d splits=%d bad_bytes=%d (%.1fs)" % (
    stats["reads"], stats["retries"], stats["splits"],
    stats["bad_bytes"], time.time() - t0))
if stats["bad_ranges"]:
    print("[dump] BAD ranges:")
    for a, s, e in stats["bad_ranges"]:
        print("   0x%08X..0x%08X (%d B) %s" % (a, a + s, s, e))
else:
    print("[dump] all bytes read OK")
end
