"""Parse and replay a HyperRAM ring-buffer dump (stage 1 image log).

Usage:
    python Tools/replay_ring.py [path/to/ring.bin] [--out DIR] [--no-html]

Dump from CubeIDE gdb (target halted):
    dump binary memory D:/STM32/STM32CubeIDE/Apollo_2/ring.bin 0x906AD000 0x90800000

Layout must match Appli/Core/Inc/app_ring.h:
    ctrl block 68 B @0, index ring 256 x 16 B @128, data @0x2000, data size 0x151000.

Outputs (default DIR = <project>/ring_replay):
    frames/frame_XXXX_seqNNNN.png  annotated frames (boxes + class + confidence)
    frames/frame_XXXX_seqNNNN.jpg  raw JPEG payload (optional copy)
    index.html                     local player (prev/next/play + metadata)
"""

import argparse
import io
import json
import os
import struct
import sys
import zlib

import numpy as np
from PIL import Image, ImageDraw

# --- ring layout constants (must match app_ring.h) --------------------------
BASE_ADDR = 0x906AD000
TOTAL_SIZE = 0x00153000
HDR_SIZE = 0x00002000
DATA_OFFSET = HDR_SIZE
DATA_SIZE = TOTAL_SIZE - HDR_SIZE          # 0x151000
MAGIC = 0x31525041                         # "APR1" in memory
VERSION = 1
IDX_OFFSET = 128
IDX_CAPACITY = 256
MAX_DET = 5

TYPE_KEYFRAME = 1
TYPE_DET_ONLY = 2
TYPE_H264_AU = 3

REC_HDR_FMT = "<IBBBBIIIHHI"               # 28 B
REC_HDR_SIZE = struct.calcsize(REC_HDR_FMT)
DET_FMT = "<BBHHHHH"                       # 12 B
DET_SIZE = struct.calcsize(DET_FMT)
IDX_FMT = "<IIII"                          # 16 B
IDX_SIZE = struct.calcsize(IDX_FMT)
CTRL_FMT = "<IHH15I"                       # 68 B
CTRL_SIZE = struct.calcsize(CTRL_FMT)

COCO_LABELS = [
    "background", "person", "bicycle", "car", "motorcycle", "airplane", "bus",
    "train", "truck", "boat", "traffic light", "fire hydrant", "stop sign",
    "parking meter", "bench", "bird", "cat", "dog", "horse", "sheep", "cow",
    "elephant", "bear", "zebra", "giraffe", "backpack", "umbrella", "handbag",
    "tie", "suitcase", "frisbee", "skis", "snowboard", "sports ball", "kite",
    "baseball bat", "baseball glove", "skateboard", "surfboard", "tennis racket",
    "bottle", "wine glass", "cup", "fork", "knife", "spoon", "bowl", "banana",
    "apple", "sandwich", "orange", "broccoli", "carrot", "hot dog", "pizza",
    "donut", "cake", "chair", "couch", "potted plant", "bed", "dining table",
    "toilet", "tv", "laptop", "mouse", "remote", "keyboard", "cell phone",
    "microwave", "oven", "toaster", "sink", "refrigerator", "book", "clock",
    "vase", "scissors", "teddy bear", "hair drier", "toothbrush",
]


def ring_read(data_area: bytes, off: int, n: int) -> bytes:
    """Read n bytes from the circular data area starting at off."""
    if n <= 0:
        return b""
    if off + n <= DATA_SIZE:
        return data_area[off:off + n]
    return data_area[off:] + data_area[:off + n - DATA_SIZE]


def parse_ctrl(dump: bytes) -> dict:
    if len(dump) < CTRL_SIZE:
        raise ValueError(f"dump too small: {len(dump)} B")
    v = struct.unpack_from(CTRL_FMT, dump, 0)
    keys = ["magic", "version", "hdr_size", "data_addr", "data_size",
            "idx_addr", "idx_capacity", "write_off", "head", "count", "used",
            "total_records", "total_evicted", "total_dropped", "wrapped",
            "last_seq", "last_ts_ms", "crc32"]
    c = dict(zip(keys, v))
    c["crc_ok"] = (zlib.crc32(dump[:CTRL_SIZE - 4]) & 0xFFFFFFFF) == c["crc32"]
    return c


def parse_record(dump: bytes, data_area: bytes, idx: dict, off: int):
    """Parse one record; returns (rec_dict, jpeg_bytes or None, errors list)."""
    errs = []
    hdr = ring_read(data_area, idx["offset"], REC_HDR_SIZE)
    (magic, ver, rtype, flags, det_count, seq, ts_ms, payload_len,
     width, height, payload_crc) = struct.unpack(REC_HDR_FMT, hdr)
    rec = {
        "offset": idx["offset"], "total_len": idx["total_len"],
        "seq": seq, "ts_ms": ts_ms, "type": rtype, "flags": flags,
        "det_count": det_count, "payload_len": payload_len,
        "width": width, "height": height, "dets": [],
        "jpeg_bytes": payload_len,
    }
    if magic != MAGIC:
        errs.append(f"record magic 0x{magic:08X} != 0x{MAGIC:08X}")
        return rec, None, errs
    if ver != VERSION:
        errs.append(f"unsupported record version {ver}")
    if not (flags & 1):
        errs.append("commit flag not set")
    if det_count > MAX_DET:
        errs.append(f"det_count {det_count} > {MAX_DET}")
        det_count = MAX_DET
    need = REC_HDR_SIZE + det_count * DET_SIZE + payload_len
    if need > idx["total_len"]:
        errs.append(f"record needs {need} B > index total_len {idx['total_len']}")
    if seq != idx["seq"]:
        errs.append(f"header seq {seq} != index seq {idx['seq']}")
    if ts_ms != idx["ts_ms"]:
        errs.append(f"header ts {ts_ms} != index ts {idx['ts_ms']}")

    body = ring_read(data_area, idx["offset"] + REC_HDR_SIZE,
                     det_count * DET_SIZE + payload_len)
    det_raw = body[:det_count * DET_SIZE]
    payload = body[det_count * DET_SIZE:]

    for i in range(det_count):
        cls, dflags, conf, cx, cy, w, h = struct.unpack_from(
            DET_FMT, det_raw, i * DET_SIZE)
        rec["dets"].append({
            "cls": cls, "flags": dflags,
            "conf": conf / 65535.0,
            "cx": cx / 65535.0, "cy": cy / 65535.0,
            "w": w / 65535.0, "h": h / 65535.0,
            "conf_q": conf, "cx_q": cx, "cy_q": cy, "w_q": w, "h_q": h,
        })

    crc = zlib.crc32(body) & 0xFFFFFFFF
    if crc != payload_crc:
        errs.append(f"payload CRC mismatch: got 0x{crc:08X} want 0x{payload_crc:08X}")

    jpeg = None
    if rtype == TYPE_KEYFRAME:
        if len(payload) < 4 or payload[:2] != b"\xff\xd8":
            errs.append("JPEG SOI missing")
        elif payload[-2:] != b"\xff\xd9":
            errs.append("JPEG EOI missing")
        else:
            jpeg = payload
    return rec, jpeg, errs


def draw_dets(im: Image.Image, dets, cls_names) -> Image.Image:
    rgb = im.convert("RGB")
    draw = ImageDraw.Draw(rgb)
    W, H = rgb.size
    for d in dets:
        x0 = (d["cx"] - d["w"] / 2.0) * W
        y0 = (d["cy"] - d["h"] / 2.0) * H
        x1 = (d["cx"] + d["w"] / 2.0) * W
        y1 = (d["cy"] + d["h"] / 2.0) * H
        x0 = max(0, min(W - 1, int(round(x0))))
        y0 = max(0, min(H - 1, int(round(y0))))
        x1 = max(0, min(W - 1, int(round(x1))))
        y1 = max(0, min(H - 1, int(round(y1))))
        color = (255, 60, 60)
        draw.rectangle([x0, y0, x1, y1], outline=color, width=2)
        ci = d["cls"]
        name = cls_names[ci] if 0 <= ci < len(cls_names) else f"cls{ci}"
        label = f"{name} {d['conf'] * 100:.0f}%"
        tx = min(max(0, x0), max(0, W - len(label) * 6 - 6))
        ty = y0 - 14 if y0 >= 14 else min(H - 14, y0 + 2)
        try:
            bb = draw.textbbox((0, 0), label)
            tw, th = bb[2] - bb[0], bb[3] - bb[1]
        except Exception:
            tw, th = len(label) * 6, 11
        draw.rectangle([tx, ty, tx + tw + 4, ty + th + 2], fill=(0, 0, 0))
        draw.text((tx + 2, ty + 1), label, fill=(255, 255, 255))
    return rgb


def build_html(frames_meta, out_dir: str) -> str:
    meta_json = json.dumps(frames_meta, ensure_ascii=False)
    return """<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<title>Ring replay</title>
<style>
  :root { color-scheme: dark; }
  body { margin: 0; background: #14161a; color: #e8eaed;
         font-family: "Segoe UI", Consolas, sans-serif; }
  .wrap { max-width: 1100px; margin: 0 auto; padding: 16px; }
  h1 { font-size: 18px; font-weight: 600; margin: 0 0 12px; }
  .viewer { position: relative; background: #000; border-radius: 8px;
            overflow: hidden; display: flex; justify-content: center; }
  #view { max-width: 100%; max-height: 72vh; display: block; }
  .bar { display: flex; gap: 8px; align-items: center; margin-top: 12px;
         flex-wrap: wrap; }
  button, select { background: #2a2f37; color: #e8eaed; border: 1px solid #3c424c;
         border-radius: 6px; padding: 6px 12px; cursor: pointer; font-size: 14px; }
  button:hover { background: #363d48; }
  input[type=range] { flex: 1; min-width: 160px; }
  .meta { margin-top: 10px; font-size: 13px; line-height: 1.5; color: #b8bfca; }
  .meta b { color: #fff; }
  .dets { margin-top: 6px; }
  .tag { display: inline-block; background: #2a2f37; border-radius: 4px;
         padding: 2px 6px; margin: 2px 4px 0 0; color: #ffb3b3; }
  .hint { color: #7f8794; font-size: 12px; margin-top: 8px; }
</style>
</head>
<body>
<div class="wrap">
  <h1>HyperRAM 图像日志回放</h1>
  <div class="viewer"><img id="view" alt="frame"></div>
  <div class="bar">
    <button id="prev">上一帧</button>
    <button id="play">播放</button>
    <button id="next">下一帧</button>
    <input type="range" id="pos" min="0" max="0" value="0">
    <select id="speed">
      <option value="1000">1/s</option>
      <option value="500" selected>2/s</option>
      <option value="250">4/s</option>
      <option value="120">8/s</option>
    </select>
  </div>
  <div class="meta" id="meta"></div>
  <div class="dets" id="dets"></div>
  <div class="hint">左右方向键切换，空格播放/暂停</div>
</div>
<script>
const FRAMES = __FRAMES__;
const VIEW = document.getElementById('view');
const POS = document.getElementById('pos');
const META = document.getElementById('meta');
const DETS = document.getElementById('dets');
const PLAY = document.getElementById('play');
const SPEED = document.getElementById('speed');
let idx = 0, timer = null;

function render() {
  if (!FRAMES.length) {
    VIEW.alt = 'no frames';
    META.textContent = '环形缓冲中没有可回放的记录';
    return;
  }
  if (idx < 0) idx = 0;
  if (idx >= FRAMES.length) idx = FRAMES.length - 1;
  const f = FRAMES[idx];
  VIEW.src = f.png;
  POS.value = idx;
  const dt = idx > 0 ? (f.ts_ms - FRAMES[idx-1].ts_ms) : 0;
  META.innerHTML =
    `<b>frame ${idx + 1}/${FRAMES.length}</b> · seq <b>${f.seq}</b>` +
    ` · ts <b>${f.ts_ms} ms</b> · jpeg <b>${f.jpeg_bytes} B</b>` +
    ` · ${f.width}×${f.height} · det ${f.det_count}` +
    (dt ? ` · Δt ${dt} ms` : '');
  if (!f.dets.length) {
    DETS.innerHTML = '<span class="tag">no detection</span>';
  } else {
    DETS.innerHTML = f.dets.map(d =>
      `<span class="tag">${d.cls} ${d.name} conf=${(d.conf*100).toFixed(0)}%` +
      ` cx=${d.cx.toFixed(3)} cy=${d.cy.toFixed(3)}` +
      ` w=${d.w.toFixed(3)} h=${d.h.toFixed(3)}</span>`).join('');
  }
}

function setPlay(on) {
  if (timer) { clearInterval(timer); timer = null; }
  if (on && FRAMES.length) {
    timer = setInterval(() => { idx = (idx + 1) % FRAMES.length; render(); },
                        parseInt(SPEED.value, 10));
    PLAY.textContent = '暂停';
  } else {
    PLAY.textContent = '播放';
  }
}

document.getElementById('prev').onclick = () => {
  idx = (idx - 1 + FRAMES.length) % FRAMES.length; render();
};
document.getElementById('next').onclick = () => {
  idx = (idx + 1) % FRAMES.length; render();
};
PLAY.onclick = () => setPlay(!timer);
POS.oninput = () => { idx = parseInt(POS.value, 10); render(); };
SPEED.onchange = () => { if (timer) { setPlay(false); setPlay(true); } };
document.addEventListener('keydown', (e) => {
  if (e.key === 'ArrowLeft') document.getElementById('prev').click();
  else if (e.key === 'ArrowRight') document.getElementById('next').click();
  else if (e.key === ' ') { e.preventDefault(); PLAY.click(); }
});

POS.max = Math.max(0, FRAMES.length - 1);
render();
</script>
</body>
</html>
""".replace("__FRAMES__", meta_json)


def main() -> int:
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description="Replay a HyperRAM ring dump")
    ap.add_argument("dump", nargs="?", default=os.path.join(root, "ring.bin"))
    ap.add_argument("--out", default=os.path.join(root, "ring_replay"))
    ap.add_argument("--no-html", action="store_true")
    args = ap.parse_args()

    if not os.path.isfile(args.dump):
        print(f"[ring] dump not found: {args.dump}")
        print("[ring] gdb: dump binary memory ring.bin 0x906AD000 0x90800000")
        return 1

    with open(args.dump, "rb") as f:
        dump = f.read()

    if len(dump) != TOTAL_SIZE:
        print(f"[ring] WARNING: dump size {len(dump)} B != expected {TOTAL_SIZE} B "
              f"(0x{TOTAL_SIZE:X}); truncating/padding with 0")
    if len(dump) < DATA_OFFSET + 64:
        print("[ring] dump too small")
        return 2
    dump = dump[:TOTAL_SIZE] + b"\x00" * max(0, TOTAL_SIZE - len(dump))

    ctrl = parse_ctrl(dump)
    print(f"[ring] ctrl : magic=0x{ctrl['magic']:08X} ver={ctrl['version']} "
          f"crc={'OK' if ctrl['crc_ok'] else 'BAD'} "
          f"records={ctrl['total_records']} evicted={ctrl['total_evicted']} "
          f"dropped={ctrl['total_dropped']} wrapped={ctrl['wrapped']}")
    print(f"[ring] ring : count={ctrl['count']} head={ctrl['head']} "
          f"used={ctrl['used']}/{ctrl['data_size']} "
          f"write_off={ctrl['write_off']} last_seq={ctrl['last_seq']} "
          f"last_ts={ctrl['last_ts_ms']}")

    if ctrl["magic"] != MAGIC:
        print(f"[ring] ERROR: bad magic 0x{ctrl['magic']:08X} "
              f"(expected 0x{MAGIC:08X}); wrong dump address or empty RAM?")
        return 2
    if not ctrl["crc_ok"]:
        print("[ring] ERROR: control block CRC mismatch "
              "(dump may have caught a commit in progress; re-dump after pause)")
        return 2
    if ctrl["idx_capacity"] != IDX_CAPACITY or ctrl["data_size"] != DATA_SIZE:
        print(f"[ring] ERROR: layout mismatch idx_capacity={ctrl['idx_capacity']} "
              f"data_size=0x{ctrl['data_size']:X}")
        return 2
    if ctrl["count"] > IDX_CAPACITY:
        print("[ring] ERROR: count > idx_capacity")
        return 2

    data_area = dump[DATA_OFFSET:DATA_OFFSET + DATA_SIZE]
    idxs = []
    for k in range(ctrl["count"]):
        pos = (ctrl["head"] + k) % IDX_CAPACITY
        off = IDX_OFFSET + pos * IDX_SIZE
        offset, total_len, seq, ts_ms = struct.unpack_from(IDX_FMT, dump, off)
        idxs.append({"offset": offset, "total_len": total_len,
                     "seq": seq, "ts_ms": ts_ms})

    if ctrl["count"] and ctrl["used"] != sum(i["total_len"] for i in idxs):
        print(f"[ring] WARNING: ctrl.used={ctrl['used']} != sum(index len)="
              f"{sum(i['total_len'] for i in idxs)}")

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
    sizes = []
    det_total = 0
    seq_first = idxs[0]["seq"] if idxs else None
    seq_last = idxs[-1]["seq"] if idxs else None

    for k, idx in enumerate(idxs):
        rec, jpeg, errs = parse_record(dump, data_area, idx, idx["offset"])
        tag = "OK" if not errs else "BAD"
        if jpeg is None:
            if not errs:
                errs.append("no JPEG payload")
            tag = "BAD"
        if errs:
            bad += 1
            print(f"[rec {k:03d}] {tag} seq={idx['seq']} ts={idx['ts_ms']} "
                  f"len={idx['total_len']} :: " + "; ".join(errs))
            continue

        try:
            im = Image.open(io.BytesIO(jpeg))
            im.load()
        except Exception as e:  # noqa: BLE001
            bad += 1
            print(f"[rec {k:03d}] BAD seq={idx['seq']} JPEG decode failed: {e}")
            continue

        valid += 1
        sizes.append(len(jpeg))
        det_total += len(rec["dets"])
        annotated = draw_dets(im, rec["dets"], COCO_LABELS)
        base = f"frame_{valid - 1:04d}_seq{idx['seq']:04d}"
        png_rel = f"frames/{base}.png"
        annotated.save(os.path.join(args.out, png_rel))
        with open(os.path.join(frames_dir, base + ".jpg"), "wb") as jf:
            jf.write(jpeg)

        meta = {
            "png": png_rel,
            "jpg": f"frames/{base}.jpg",
            "seq": idx["seq"],
            "ts_ms": idx["ts_ms"],
            "jpeg_bytes": len(jpeg),
            "width": rec["width"],
            "height": rec["height"],
            "det_count": len(rec["dets"]),
            "dets": [{
                "cls": d["cls"],
                "name": COCO_LABELS[d["cls"]] if 0 < d["cls"] < len(COCO_LABELS) else "?",
                "conf": round(d["conf"], 4),
                "cx": round(d["cx"], 4), "cy": round(d["cy"], 4),
                "w": round(d["w"], 4), "h": round(d["h"], 4),
            } for d in rec["dets"]],
        }
        frames_meta.append(meta)
        print(f"[rec {k:03d}] OK  seq={idx['seq']} ts={idx['ts_ms']} "
              f"jpeg={len(jpeg)} B det={len(rec['dets'])} "
              f"rec={idx['total_len']} B")

    if sizes:
        arr = np.asarray(sizes, dtype=np.float64)
        print(f"[sum] frames valid={valid} bad={bad} seq {seq_first}..{seq_last} "
              f"det_total={det_total}")
        print(f"[sum] jpeg bytes: avg={arr.mean():.0f} min={arr.min():.0f} "
              f"max={arr.max():.0f} total={int(arr.sum())}")

    if not args.no_html:
        html_path = os.path.join(args.out, "index.html")
        with open(html_path, "w", encoding="utf-8") as f:
            f.write(build_html(frames_meta, args.out))
        print(f"[out] player : {html_path}")
    print(f"[out] frames : {frames_dir}")
    return 0 if bad == 0 else 3


if __name__ == "__main__":
    raise SystemExit(main())
