"""Check and visualize a dumped first-frame JPEG.

Usage:
    python Tools/verify_first_jpeg.py [path/to/first_frame.jpg]

Prints the byte size, checks SOI/EOI markers, decodes with Pillow to report
dimensions/mode, and writes a decoded PNG next to the JPEG for viewing.
"""
import io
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
    # The STM32 JPEG codec emits output in 32-bit words, so the reported
    # OutDataLength is padded with 0..3 zero bytes after the real EOI (FFD9).
    # Locate the EOI marker instead of assuming it sits exactly at the tail.
    eoi_pos = data.rfind(b"\xff\xd9")
    ok_eoi = eoi_pos >= 2
    padding = data[eoi_pos + 2:] if ok_eoi else b""
    print(f"[check] file : {path}")
    print(f"[check] bytes: {len(data)} B ({len(data) / 1024.0:.2f} KB)")
    print(f"[check] SOI  : {data[:2].hex().upper()} {'OK' if ok_soi else 'BAD'}")
    if ok_eoi:
        print(f"[check] EOI  : FFD9 @ {eoi_pos} OK "
              f"(word padding: {len(padding)} B {padding.hex().upper()})")
    else:
        print(f"[check] EOI  : {data[-2:].hex().upper()} BAD")

    if not (ok_soi and ok_eoi):
        print("[check] not a complete JPEG stream")
        return 2

    # Decode only up to EOI so trailing word padding cannot upset decoders.
    stream = data[:eoi_pos + 2]
    im = Image.open(io.BytesIO(stream))
    im.load()
    print(f"[check] decode: {im.size[0]}x{im.size[1]} mode={im.mode}")

    out_png = os.path.splitext(path)[0] + "_decoded.png"
    im.save(out_png)
    print(f"[check] preview saved: {out_png}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
