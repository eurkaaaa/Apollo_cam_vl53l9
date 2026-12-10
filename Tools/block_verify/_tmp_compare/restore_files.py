"""从 WorkBuddy file-history 恢复被删除的 block_verify 文件。"""
import json
import shutil
from pathlib import Path

SESSION = "75c07f7d-33bf-4097-9d9c-7d17f011cfc5"
JSONL = Path(f"C:/Users/haoli/.workbuddy/projects/d-STM32-STM32CubeIDE-Apollo_2/{SESSION}.jsonl")
HISTORY = Path(f"C:/Users/haoli/.workbuddy/file-history/{SESSION}")
PROJECT = Path(r"D:\STM32\STM32CubeIDE\Apollo_2")

# 收集每个文件的最新备份（version 最大且 backupFileName 存在）
latest: dict[str, tuple[int, str]] = {}
with JSONL.open(encoding="utf-8") as f:
    for line in f:
        d = json.loads(line)
        if d.get("type") != "file-history-snapshot":
            continue
        t = d.get("snapshot", {}).get("trackedFileBackups", {}) or {}
        for rel, info in t.items():
            if not rel.startswith("Tools\\block_verify"):
                continue
            bfn = info.get("backupFileName")
            if not bfn:
                continue
            ver = int(info.get("version", 0))
            if rel not in latest or ver > latest[rel][0]:
                latest[rel] = (ver, bfn)

print(f"找到 {len(latest)} 个 block_verify 文件的最新备份")
restored = []
failed = []
for rel, (ver, bfn) in sorted(latest.items()):
    src = HISTORY / bfn
    dst = PROJECT / rel.replace("\\", "/")
    if not src.is_file():
        failed.append((rel, f"备份缺失 {src}"))
        continue
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(src, dst)
    restored.append((rel, ver, dst.stat().st_size))

for rel, ver, sz in restored:
    print(f"  OK  {rel} (v{ver}, {sz} B)")
for rel, err in failed:
    print(f"  FAIL {rel}: {err}")
print(f"恢复 {len(restored)} 个，失败 {len(failed)} 个")
