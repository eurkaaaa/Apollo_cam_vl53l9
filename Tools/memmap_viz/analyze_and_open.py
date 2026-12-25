#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
一键分析 + 打开可视化
======================
自动定位工程里的 .elf/.map/.raw/.ioc, 调用 parse_memory.py 生成 JSON,
然后用浏览器打开 memmap.html(页面内置读取该 JSON 需手动加载, 这里提供
便捷的交互式生成)。

用法:
    python analyze_and_open.py [--elf 路径] [--map 路径] [--raw 路径...]
"""

import os
import subprocess
import sys
import webbrowser

ROOT = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.abspath(os.path.join(ROOT, "..", ".."))

DEFAULT_ELF = os.path.join(PROJ, "STM32CubeIDE", "Appli", "Debug", "Apollo_2_Appli.elf")
DEFAULT_MAP = os.path.join(PROJ, "STM32CubeIDE", "Appli", "Debug", "Apollo_2_Appli.map")
DEFAULT_RAW = os.path.join(PROJ, "network_atonbuf.xSPI2.raw")
DEFAULT_IOC = os.path.join(PROJ, "Apollo_2.ioc")


def main():
    elf = sys.argv[sys.argv.index("--elf") + 1] if "--elf" in sys.argv else DEFAULT_ELF
    mapf = sys.argv[sys.argv.index("--map") + 1] if "--map" in sys.argv else DEFAULT_MAP
    ioc = DEFAULT_IOC
    raw = [DEFAULT_RAW]

    # 额外 raw 参数
    if "--raw" in sys.argv:
        raw = sys.argv[sys.argv.index("--raw") + 1:]

    out = os.path.join(ROOT, "memory_report.json")
    cmd = [sys.executable, os.path.join(ROOT, "parse_memory.py"),
           "--elf", elf, "--map", mapf, "--ioc", ioc, "--out", out]
    for r in raw:
        cmd += ["--raw", r]

    print("运行解析...")
    subprocess.run(cmd)

    html = os.path.join(ROOT, "memmap.html")
    print(f"JSON 已生成: {out}")
    print(f"请用浏览器打开 HTML 并「加载解析结果 JSON」选择: {out}")
    # 尝试自动打开 HTML
    try:
        webbrowser.open("file://" + html)
    except Exception:
        pass


if __name__ == "__main__":
    main()
