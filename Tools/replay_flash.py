"""Parse and replay a NOR flash log dump (stage 2 image log, 32 MB @ 0x72000000).

Usage:
    python Tools/replay_flash.py [path/to/flash.bin] [--out DIR] [--no-html] [--raw-order]

Dump from CubeIDE gdb (target halted, before clicking Continue):
    dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/flash.bin 0x72000000 0x74000000
or run:  Tools/dump_flash.gdb  from the gdb console.

Layout must match Appli/Core/Inc/app_flash.h:
    scan every 4 KB sector: 64 B header at offset 0 (magic 'APF1'), payload
    starts at offset 256 = det[det_count] (12 B each) + JPEG; payload_len bytes;
    record occupies sector_count whole sectors; no persistent index.

Verification performed on the PC side (same rules as the firmware boot scan):
    header magic/version/type/flags, sector_count/total_len consistency,
    header CRC-32 over bytes [0..59], payload CRC-32 over det[] + JPEG,
    JPEG SOI/EOI, and full decode by PIL.

Outputs (default DIR = <project>/flash_replay):
    frames/frame_XXXX_eE_seqNNNN.png  annotated frames (boxes + class + conf)
    frames/frame_XXXX_eE_seqNNNN.jpg  raw JPEG payload
    index.html                        local player (prev/next/play + metadata)
"""

import argparse
import io
import os
import struct
import sys
import zlib

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from replay_ring import COCO_LABELS, DET_FMT, DET_SIZE, draw_dets, build_html  # noqa: E402

# --- flash layout constants (must match app_flash.h) ------------------------
SECTOR = 4096
HDR_AREA = 256
HDR_SIZE = 64
MAGIC = 0x31465041                # "APF1"
VERSION = 1
TYPE_KEYFRAME = 1
FLAG_VALID = 0x01
MAX_DET = 5
DEFAULT_DUMP_SIZE = 32 * 1024 * 1024

HDR_FMT = "<IHBBIIB3xIIIHHII16xI"  # 64 B
assert struct.calcsize(HDR_FMT) == HDR_SIZE


def parse_header(raw: bytes):
    """Return dict for a 64 B header; crc_ok tells whether header_crc32 matches."""
    (magic, version, rtype, flags, seq, ts_ms, det_count,
     payload_len, total_len, sector_count, width, height,
     payload_crc, epoch, header_crc) = struct.unpack(HDR_FMT, raw)
    return {
        "magic": magic, "version": version, "type": rtype, "flags": flags,
        "seq": seq, "ts_ms": ts_ms, "det_count": det_count,
        "payload_len": payload_len, "total_len": total_len,
        "sector_count": sector_count, "width": width, "height": height,
        "payload_crc": payload_crc, "epoch": epoch,
        "header_crc": header_crc,
        "crc_ok": (zlib.crc32(raw[:60]) & 0xFFFFFFFF) == header_crc,
    }


def header_errors(h: dict, sectors_total: int, sector: int):
    errs = []
    if h["magic"] != MAGIC:
        errs.append(f"magic 0x{h['magic']:08X}")
    if h["version"] != VERSION:
        errs.append(f"version {h['version']}")
    if h["type"] != TYPE_KEYFRAME:
        errs.append(f"type {h['type']}")
    if not (h["flags"] & FLAG_VALID):
        errs.append("VALID flag clear")
    if h["det_count"] > MAX_DET:
        errs.append(f"det_count {h['det_count']} > {MAX_DET}")
    if not h["crc_ok"]:
        errs.append("header CRC mismatch")
    if h["sector_count"] == 0:
        errs.append("sector_count 0")
    if sector + h["sector_count"] > sectors_total:
        errs.append(f"sector_count {h['sector_count']} runs past end (sector {sector})")
    if h["total_len"] != h["sector_count"] * SECTOR:
        errs.append(f"total_len {h['total_len']} != sectors*4096")
    min_pl = h["det_count"] * DET_SIZE + 4
    if h["payload_len"] < min_pl:
        errs.append(f"payload_len {h['payload_len']} < {min_pl}")
    if h["payload_len"] > h["total_len"] - HDR_AREA:
        errs.append("payload_len exceeds record body")
    return errs


def parse_payload(dump: bytes, sector: int, h: dict):
    """Return (rec_dets, jpeg or None, errs)."""
    errs = []
    base = sector * SECTOR + HDR_AREA
    det_bytes = h["det_count"] * DET_SIZE
    total = h["payload_len"]          # det[det_count] + JPEG, as stored by firmware
    if base + total > len(dump):
        return [], None, ["payload truncated by dump size"]
    body = dump[base:base + total]
    det_raw, payload = body[:det_bytes], body[det_bytes:]

    crc = zlib.crc32(body) & 0xFFFFFFFF
    if crc != h["payload_crc"]:
        errs.append(f"payload CRC got 0x{crc:08X} want 0x{h['payload_crc']:08X}")

    dets = []
    for i in range(h["det_count"]):
        cls, dflags, conf, cx, cy, w, hh = struct.unpack_from(DET_FMT, det_raw, i * DET_SIZE)
        dets.append({
            "cls": cls, "flags": dflags, "conf": conf / 65535.0,
            "cx": cx / 65535.0, "cy": cy / 65535.0,
            "w": w / 65535.0, "h": hh / 65535.0,
        })

    jpeg = None
    if len(payload) < 4 or payload[:2] != b"\xff\xd8":
        errs.append("JPEG SOI missing")
    elif payload[-2:] != b"\xff\xd9":
        errs.append("JPEG EOI missing")
    else:
        jpeg = payload
    return dets, jpeg, errs


def flash_html(frames_meta, out_dir: str) -> str:
    return build_html(frames_meta, out_dir).replace(
        "HyperRAM 图像日志回放", "NOR Flash 图像日志回放"
    ).replace(
        "环形缓冲中没有可回放的记录", "Flash 中没有可回放的记录"
    )


def main() -> int:
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description="Replay a NOR flash log dump")
    ap.add_argument("dump", nargs="?", default=os.path.join(root, "flash.bin"))
    ap.add_argument("--out", default=os.path.join(root, "flash_replay"))
    ap.add_argument("--no-html", action="store_true")
    ap.add_argument("--raw-order", action="store_true",
                    help="keep physical scan order instead of sorting by (epoch, seq)")
    args = ap.parse_args()

    if not os.path.isfile(args.dump):
        print(f"[flash] dump not found: {args.dump}")
        print("[flash] gdb: dump binary memory flash.bin 0x72000000 0x74000000")
        return 1

    with open(args.dump, "rb") as f:
        dump = f.read()

    if len(dump) != DEFAULT_DUMP_SIZE:
        print(f"[flash] WARNING: dump size {len(dump)} B != {DEFAULT_DUMP_SIZE} B; "
              f"scanning {len(dump) // SECTOR} of {DEFAULT_DUMP_SIZE // SECTOR} sectors")
    sectors_total = len(dump) // SECTOR
    if sectors_total == 0:
        print("[flash] dump too small")
        return 2

    records = []
    bad_hdr = 0
    sector = 0
    while sector < sectors_total:
        raw = dump[sector * SECTOR:sector * SECTOR + HDR_SIZE]
        h = parse_header(raw)
        if h["magic"] != MAGIC:
            sector += 1
            continue
        errs = header_errors(h, sectors_total, sector)
        if errs:
            bad_hdr += 1
            print(f"[sector {sector:04d}] BAD header: " + "; ".join(errs))
            sector += 1
            continue
        h["sector"] = sector
        records.append(h)
        sector += h["sector_count"]

    if not records:
        print("[flash] no valid record headers found")
        print("[flash] check dump address (0x72000000..0x74000000) and that logging ran")
        return 2

    if args.raw_order:
        ordered = records
    else:
        ordered = sorted(records, key=lambda r: (r["epoch"], r["seq"]))

    epochs = sorted({r["epoch"] for r in records})
    print(f"[flash] scanned={sectors_total} valid={len(records)} bad_hdr={bad_hdr} "
          f"epochs={epochs} seq {ordered[0]['seq']}..{ordered[-1]['seq']} "
          f"(first epoch {ordered[0]['epoch']}, last epoch {ordered[-1]['epoch']})")

    frames_dir = os.path.join(args.out, "frames")
    if os.path.isdir(frames_dir):
        for name in os.listdir(frames_dir):
            if name.startswith("frame_") and (name.endswith(".png") or name.endswith(".jpg")):
                try:
                    os.remove(os.path.join(frames_dir, name))
                except OSError:
                    pass
    os.makedirs(frames_dir, exist_ok=True)

    frames_meta = []
    valid = 0
    bad = 0
    for r in ordered:
        sector = r["sector"]
        dets, jpeg, errs = parse_payload(dump, sector, r)
        tag = "OK" if not errs else "BAD"
        if jpeg is None:
            if not errs:
                errs.append("no JPEG payload")
            tag = "BAD"
        if errs:
            bad += 1
            print(f"[sector {sector:04d}] {tag} epoch={r['epoch']} seq={r['seq']} "
                  f"ts={r['ts_ms']} sectors={r['sector_count']} :: " + "; ".join(errs))
            continue
        try:
            im = Image.open(io.BytesIO(jpeg))
            im.load()
        except Exception as e:  # noqa: BLE001
            bad += 1
            print(f"[sector {sector:04d}] BAD epoch={r['epoch']} seq={r['seq']} "
                  f"JPEG decode failed: {e}")
            continue

        valid += 1
        annotated = draw_dets(im, dets, COCO_LABELS)
        base = f"frame_{valid - 1:04d}_e{r['epoch']}_seq{r['seq']:04d}"
        png_rel = f"frames/{base}.png"
        annotated.save(os.path.join(args.out, png_rel))
        with open(os.path.join(frames_dir, base + ".jpg"), "wb") as jf:
            jf.write(jpeg)

        frames_meta.append({
            "png": png_rel,
            "jpg": f"frames/{base}.jpg",
            "seq": r["seq"],
            "epoch": r["epoch"],
            "sector": sector,
            "ts_ms": r["ts_ms"],
            "jpeg_bytes": len(jpeg),
            "width": r["width"],
            "height": r["height"],
            "det_count": len(dets),
            "dets": [{
                "cls": d["cls"],
                "name": COCO_LABELS[d["cls"]] if 0 < d["cls"] < len(COCO_LABELS) else "?",
                "conf": round(d["conf"], 4),
                "cx": round(d["cx"], 4), "cy": round(d["cy"], 4),
                "w": round(d["w"], 4), "h": round(d["h"], 4),
            } for d in dets],
        })
        print(f"[sector {sector:04d}] OK  epoch={r['epoch']} seq={r['seq']} "
              f"ts={r['ts_ms']} jpeg={len(jpeg)} B det={len(dets)} "
              f"sectors={r['sector_count']} rec={r['total_len']} B")

    print(f"[sum] frames valid={valid} bad={bad} sectors_used="
          f"{sum(r['sector_count'] for r in records)}/{sectors_total}")

    if not args.no_html:
        html_path = os.path.join(args.out, "index.html")
        with open(html_path, "w", encoding="utf-8") as f:
            f.write(flash_html(frames_meta, args.out))
        print(f"[out] player : {html_path}")
    print(f"[out] frames : {frames_dir}")
    return 0 if bad == 0 else 3


if __name__ == "__main__":
    raise SystemExit(main())
