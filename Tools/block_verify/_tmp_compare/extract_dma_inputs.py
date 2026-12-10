#!/usr/bin/env python3
"""从 network.c 提取每个 epoch 的真实 DMA 输入地址（LL_Streng_TensorInitTypeDef *_dma_init_in_*）。"""
import re
from pathlib import Path

ROOT = Path(r"D:/STM32/STM32CubeIDE/Apollo_2")
lines = (ROOT / "Appli/X-CUBE-AI/App/network.c").read_text(
    encoding="utf-8", errors="ignore").splitlines()

WANT = {4, 5, 6, 7, 8, 11, 17}
res: dict[int, list[tuple]] = {}

for i, l in enumerate(lines):
    if "LL_Streng_TensorInitTypeDef " not in l or "= {" not in l:
        continue
    sym = l.split("LL_Streng_TensorInitTypeDef ", 1)[1].split(" = ", 1)[0]
    if "_dma_init_in_" not in sym:
        continue
    tail = sym.rsplit("_", 1)[-1]
    if not tail.isdigit():
        continue
    ep = int(tail)
    if ep not in WANT:
        continue
    chunk = "\n".join(lines[i:i + 18])
    addr = None
    offset_end = None
    comment = "?"
    for line in chunk.splitlines():
        if ".addr_base =" in line and "0x" in line:
            m = re.search(r"0x([0-9A-Fa-f]+)UL", line)
            if m:
                addr = "0x" + m.group(1)
            c = re.search(r"/\*\s*([A-Za-z0-9_]+)\s*\*/\s*$", line)
            if c:
                comment = c.group(1)
        if ".offset_end =" in line:
            m = re.search(r"=\s*([0-9]+)", line)
            if m:
                offset_end = m.group(1)
    if addr:
        res.setdefault(ep, []).append((sym, addr, offset_end or "?", comment))

for ep in sorted(res):
    print("E%d:" % ep)
    for sym, addr, off, cname in res[ep]:
        print("   %-46s %-12s off=%-8s %s" % (sym, addr, off, cname))
