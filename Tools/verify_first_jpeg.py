"""Check and visualize a dumped first-frame JPEG.

Usage:
    python Tools/verify_first_jpeg.py [path/to/first_frame.jpg]

Prints the byte size, checks SOI/EOI markers, decodes with Pillow to report
dimensions/mode, and writes a decoded PNG next to the JPEG for viewing.
"""
import os
import sys

from PIL import Image

DEFAULT_JPEG = r"D:/STM32/STM32CubeIDE/Apollo_2/first_frame.jpg"


def main() -> int:
    path = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_JPEG
    if not os.path.isfile(path):
        print(f"[check] file not found: {path}")
        return 1

    with open(path, "rb") as f:
        data = f.read()

    ok_soi = data[:2] == b"\xff\xd8"
    ok_eoi = data[-2:] == b"\xff\xd9"
    print(f"[check] file : {path}")
    print(f"[check] bytes: {len(data)} B ({len(data) / 1024.0:.2f} KB)")
    print(f"[check] SOI  : {data[:2].hex().upper()} {'OK' if ok_soi else 'BAD'}")
    print(f"[check] EOI  : {data[-2:].hex().upper()} {'OK' if ok_eoi else 'BAD'}")

    if not (ok_soi and ok_eoi):
        print("[check] not a complete JPEG stream")
        return 2

    im = Image.open(path)
    im.load()
    print(f"[check] decode: {im.size[0]}x{im.size[1]} mode={im.mode}")

    out_png = os.path.splitext(path)[0] + "_decoded.png"
    im.save(out_png)
    print(f"[check] preview saved: {out_png}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
