#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Apollo2 内存占用解析器 v2
=========================
以链接器脚本的 Memory Configuration (ROM/RAM/EXTRAM/HYPERRAM) 为权威分区,
结合 .ioc 的 memoryPool 配置(仅 AI 视角的补充), 把 .elf/.map/.raw 解析成
统一 JSON, 供 memmap.html 可视化。

用法:
    python parse_memory.py --elf <path.elf> [--map <path.map>]
                          [--raw <path.raw> ...] [--ioc <Apollo_2.ioc>]
                          [--out out.json]

设计说明:
  - 分区以 .map "Memory Configuration" 为准(ROM=代码+rodata, RAM=内部SRAM,
    EXTRAM=octoFlash权重, HYPERRAM=激活值)。
  - 若没有 .map, 用内置默认分区(STM32N657 典型布局)。
  - .raw 文件大小归入 EXTRAM(octoFlash, 权重)。
"""

import argparse
import json
import os
import re
import subprocess
import sys

# ---------------------------------------------------------------------------
# STM32N657 典型链接内存分区 (与 .ld 脚本一致)
# 单位: 字节
# ---------------------------------------------------------------------------
DEFAULT_REGIONS = [
    {"name": "ROM",      "desc": "内部 Flash(代码+rodata)", "start": 0x34000400, "size": 0x0007FC00},
    {"name": "RAM",      "desc": "内部 SRAM(data+bss+激活句柄)", "start": 0x34080000, "size": 0x00180000},
    {"name": "EXTRAM",   "desc": "octoFlash 权重", "start": 0x71000000, "size": 0x03000000},
    {"name": "HYPERRAM", "desc": "hyperRAM 激活值", "start": 0x90000000, "size": 0x04000000},
]

# 可选: .ioc 的 memoryPool(AI 视角) 用于对照
def parse_ioc_pools(ioc_path):
    if not ioc_path or not os.path.exists(ioc_path):
        return None
    txt = open(ioc_path, encoding="utf-8", errors="replace").read()
    pools = []
    for m in re.finditer(r"memoryPool(\d)name=([^\r\n]+)", txt):
        idx, name = int(m.group(1)), m.group(2).strip()
        # 取同 idx 的 start/size
        s = re.search(r"memoryPool%dstart=0x([0-9a-fA-F]+)" % idx, txt)
        z = re.search(r"memoryPool%dsize=([^\r\n]+)" % idx, txt)
        start = int(s.group(1), 16) if s else 0
        size_kb = int(float(z.group(1))) if z else 0
        u = re.search(r"memoryPool%dused=([^\r\n]+)" % idx, txt)
        used_bytes = int(float(u.group(1))) if u else 0
        pools.append({"id": idx, "name": name, "start": start,
                      "size_kb": size_kb, "used_bytes": used_bytes})
    return pools if pools else None


def readelf_sections(elf_path, readelf_bin):
    """解析 ELF section -> [(name, addr, size, flags), ...]"""
    if not os.path.exists(readelf_bin):
        raise RuntimeError("找不到 readelf: " + readelf_bin)
    out = subprocess.run(
        [readelf_bin, "-S", elf_path],
        capture_output=True, text=True, errors="replace",
    ).stdout
    secs = []
    for line in out.splitlines():
        m = re.match(
            r"\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+[0-9a-fA-F]+\s+([0-9a-fA-F]+)",
            line.strip(),
        )
        if m:
            name, addr, size = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            if size > 0 and addr != 0:  # 跳过空段和 debug(addr=0)
                secs.append({"name": name, "addr": addr, "size": size})
    return secs


def parse_map_regions(map_path):
    """从 .map 读 Memory Configuration, 返回 regions 列表。"""
    if not map_path or not os.path.exists(map_path):
        return None
    txt = open(map_path, encoding="utf-8", errors="replace").read()
    regions = []
    # 在 Memory Configuration 之后、Linker script 之前
    m = re.search(r"Memory Configuration\n(.*?)Linker script", txt, re.S)
    block = m.group(1) if m else ""
    for line in block.splitlines():
        mm = re.match(r"^\s*(\w+)\s+(0x[0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+)", line)
        if mm:
            name = mm.group(1)
            if name == "*default*":
                continue
            regions.append({
                "name": name, "desc": "",
                "start": int(mm.group(2), 16), "size": int(mm.group(3), 16),
            })
    return regions if regions else None


def classify(addr, regions):
    """把地址归类到 region, 返回 index 或 None。"""
    for i, r in enumerate(regions):
        if r["start"] <= addr < r["start"] + r["size"]:
            return i
    return None


def fmt(n):
    if n >= 1024 * 1024:
        return f"{n/1024/1024:.2f} MB"
    if n >= 1024:
        return f"{n/1024:.1f} KB"
    return f"{n} B"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--elf")
    ap.add_argument("--map")
    ap.add_argument("--raw", action="append", default=[])
    ap.add_argument("--ioc")
    ap.add_argument("--readelf",
                    default=r"E:\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin\arm-none-eabi-readelf.exe")
    ap.add_argument("--out", default="memory_report.json")
    args = ap.parse_args()

    # 分区: 优先 .map, 否则默认
    regions = parse_map_regions(args.map) or DEFAULT_REGIONS
    # 补 desc
    for r in regions:
        if not r.get("desc"):
            r["desc"] = _desc_for(r["name"])

    # section
    sections = []
    if args.elf and os.path.exists(args.elf):
        sections = readelf_sections(args.elf, args.readelf)

    # 归类
    used = [0] * len(regions)
    detail = {r["name"]: [] for r in regions}
    for sec in sections:
        idx = classify(sec["addr"], regions)
        if idx is not None:
            used[idx] += sec["size"]
            detail[regions[idx]["name"]].append(sec)

    # raw 文件 -> EXTRAM(权重)。注意: .raw 与 .ai_weights 是同一份权重,
    # 若 ELF 里已有 .ai_weights section 则不再重复累加(取两者较大值)。
    raw_files = []
    for r in args.raw:
        if os.path.exists(r):
            sz = os.path.getsize(r)
            raw_files.append({"path": r, "size": sz})
            target = next((i for i, rg in enumerate(regions)
                           if rg["name"] in ("EXTRAM", "octoFlash", "FLASH")), None)
            if target is not None:
                ai_w = next((s["size"] for s in sections if s["name"] == ".ai_weights"), 0)
                # 只补 raw 超出 ai_weights 的部分(通常是压缩/对齐差异)
                if sz > ai_w:
                    used[target] += (sz - ai_w)
                elif ai_w == 0:
                    used[target] += sz

    # 组装
    out_regions = []
    for i, r in enumerate(regions):
        out_regions.append({
            "name": r["name"],
            "desc": r["desc"],
            "start": r["start"],
            "size": r["size"],
            "used": used[i],
            "sections": detail[r["name"]],
        })

    report = {
        "regions": out_regions,
        "raw_files": raw_files,
        "pools": parse_ioc_pools(args.ioc),
        "elf": args.elf,
        "map": args.map,
    }

    with open(args.out, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2, ensure_ascii=False)

    # 控制台
    print("内存占用报告 (链接分区)")
    print("=" * 74)
    for r in out_regions:
        u, s = r["used"], r["size"]
        pct = (u / s * 100) if s > 0 else 0.0
        bar = "█" * int(pct / 4) + "░" * (25 - int(pct / 4))
        print(f"{r['name']:<10} {r['start']:#010x}  {fmt(u):>12} / {fmt(s):>12}  "
              f"{pct:5.1f}%  {bar}")
        if r["sections"]:
            for sec in sorted(r["sections"], key=lambda x: -x["size"])[:6]:
                print(f"          └─ {sec['name']:<22} {fmt(sec['size'])}")
    print("=" * 74)
    print(f"输出: {os.path.abspath(args.out)}")


def _desc_for(name):
    return {
        "ROM": "内部 Flash(代码+rodata)",
        "RAM": "内部 SRAM(data+bss)",
        "EXTRAM": "octoFlash 权重",
        "HYPERRAM": "hyperRAM 激活值",
    }.get(name, "")


if __name__ == "__main__":
    main()
