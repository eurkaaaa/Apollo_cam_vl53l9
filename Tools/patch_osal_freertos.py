#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
把 LL_ATON OSAL 切到 FreeRTOS（交权版）的移植补丁脚本。

新工程若是"复制 .ioc 重新生成"出来的，CubeMX/CubeIDE 会重新写 .cproject 和
Debug 下的 subdir.mk，因此必须同时改两处：
  - .cproject  : 宏定义（IDE 重新生成 subdir.mk 的源头）
  - subdir.mk  : 当前已生成的编译命令（命令行 make 直接用它，IDE 构建会覆盖）

用法:
    python Tools/patch_osal_freertos.py <新工程根目录> [选项]
    python Tools/patch_osal_freertos.py <新工程根目录> --dry-run

<新工程根目录> = 同时含 STM32CubeIDE/<Proj>/.cproject 和
Middlewares/ST/AI/Lib/libnpu_full.a 的那一层，例如
D:/STM32/STM32CubeIDE/Apollo_2_new

选项:
    --project NAME   指定工程名（默认自动找含 LL_ATON 宏的 .cproject）
    --config NAME    只处理某个构建配置目录（默认 Debug + Release）
    --dry-run        只报告不写文件
    --no-libs        不改 Libraries / objects.mk，只改宏
    --no-nm          跳过 libnpu_full.a 的符号检查

改动前每个文件都会备份为 <原名>.bak_osal_<时间戳>；重复运行是幂等的。
"""

import argparse
import re
import shutil
import subprocess
import sys
from datetime import datetime
from pathlib import Path

TARGET = "LL_ATON_OSAL=LL_ATON_OSAL_FREERTOS"

# .cproject: 两种写法都要改
#   1) value="LL_ATON_OSAL=LL_ATON_OSAL_BARE_METAL"      （编译宏）
#   2) ... | LL_ATON_OSAL=LL_ATON_OSAL_BARE_METAL | ...  （scanner discovery 宏列表）
CPROJ_OSAL_RE = re.compile(rb'(LL_ATON_OSAL=)LL_ATON_OSAL_[A-Za-z0-9_]*')
PLATFORM_RE = re.compile(rb'(?m)^([ \t]*)(<listOptionValue\b[^\r\n]*?value="LL_ATON_PLATFORM=[^"]*"[^\r\n]*?/>)')
LIBS_OPTION_RE = re.compile(rb'(?m)^([ \t]*)(<option\b[^\r\n]*?valueType="libs"[^\r\n]*?>)')
LIB_REMOVE_RE = re.compile(
    rb'(?m)^[ \t]*<listOptionValue\b[^\r\n]*?value=":?'
    rb'(?:libllaton_local|NetworkRuntime1020_CM55_GCC)\.a"'
    rb'[^\r\n]*?/>[ \t]*\r?$'
)
LIB_SCAN_RE = re.compile(rb'(?:NetworkRuntime1020_CM55_GCC|libllaton_local)\.a')
LIB_FULL_RE = re.compile(rb'value=":?libnpu_full\.a"')

# subdir.mk: -DLL_ATON_OSAL=LL_ATON_OSAL_BARE_METAL
MK_OSAL_RE = re.compile(rb'(-DLL_ATON_OSAL=)LL_ATON_OSAL_[A-Za-z0-9_]*')
OBJECTS_LIBS_RE = re.compile(rb'(?m)^(LIBS\s*:=\s*)[^\r\n]*')


def stamp():
    return datetime.now().strftime("%Y%m%d_%H%M%S")


def newline_at(data: bytes, pos: int) -> bytes:
    return b"\r\n" if data[pos:pos + 2] == b"\r\n" else b"\n"


def save(path: Path, data: bytes, dry: bool, backup_tag: str) -> bool:
    """写回文件；返回是否实际改动。按字节写，保留原 CRLF/LF 混合格式。"""
    if path.read_bytes() == data:
        return False
    if not dry:
        bak = path.with_name(path.name + ".bak_osal_" + backup_tag)
        if not bak.exists():
            shutil.copy2(path, bak)
        path.write_bytes(data)
    return True


def patch_cproject(path: Path, dry: bool, fix_libs: bool, tag: str):
    data = path.read_bytes()
    before = data

    n = len(CPROJ_OSAL_RE.findall(data))
    data = CPROJ_OSAL_RE.sub(rb"\1LL_ATON_OSAL_FREERTOS", data)
    inserted = False
    if n == 0:
        m = PLATFORM_RE.search(data)
        if not m:
            print(f"  [警告] {path.name}: 没找到 LL_ATON_OSAL 宏，也没有 LL_ATON_PLATFORM 锚点，"
                  f"请在 IDE 里手动添加符号 {TARGET}")
        else:
            nl = newline_at(data, m.end())
            indent = m.group(1)
            line = (indent + b'<listOptionValue builtIn="false" value="'
                    + TARGET.encode() + b'"/>')
            pos = m.end()
            data = data[:pos] + nl + line + data[pos:]
            inserted = True

    lib_removed = lib_added = 0
    if fix_libs:
        data, lib_removed = LIB_REMOVE_RE.subn(b"", data)
        # scanner discovery 里残留的旧库路径同步一下（不影响链接，避免误导）
        data = LIB_SCAN_RE.sub(b"libnpu_full.a", data)
        if not LIB_FULL_RE.search(data):
            m = LIBS_OPTION_RE.search(data)
            if m:
                nl = newline_at(data, m.end())
                indent = m.group(1)
                line = (indent + b'<listOptionValue builtIn="false" srcPrefixMapping="" '
                        b'srcRootPath="" value=":libnpu_full.a"/>')
                data = data[:m.end()] + nl + line + data[m.end():]
                lib_added = 1
            else:
                print(f"  [警告] {path.name}: 没找到 Libraries 配置，请手动确认只链接 :libnpu_full.a")

    changed = save(path, data, dry, tag)
    return {
        "path": path, "changed": changed, "macro_replaced": n,
        "macro_inserted": inserted, "libs_removed": lib_removed,
        "libs_added": lib_added, "before": before, "after": data,
    }


def patch_subdir_mk(cfg_dir: Path, dry: bool, tag: str):
    results = []
    for mk in sorted(cfg_dir.rglob("subdir.mk")):
        data = mk.read_bytes()
        hits = len(MK_OSAL_RE.findall(data))
        if not hits:
            continue
        new = MK_OSAL_RE.sub(rb"\1LL_ATON_OSAL_FREERTOS", data)
        changed = save(mk, new, dry, tag)
        results.append((mk.relative_to(cfg_dir), hits, changed))
    return results


def patch_objects_mk(cfg_dir: Path, dry: bool, tag: str):
    path = cfg_dir / "objects.mk"
    if not path.exists():
        return None
    data = path.read_bytes()
    new, n = OBJECTS_LIBS_RE.subn(rb"\1-l:libnpu_full.a", data)
    if not n:
        return None
    changed = save(path, new, dry, tag)
    return path, changed


def find_projects(root: Path, wanted: str | None):
    cprojs = sorted((root / "STM32CubeIDE").glob("*/.cproject"))
    if wanted:
        cprojs = [p for p in cprojs if p.parent.name == wanted]
    candidates = [p for p in cprojs if b"LL_ATON" in p.read_bytes()]
    return candidates or cprojs


def check_library(root: Path, do_nm: bool):
    lib = root / "Middlewares/ST/AI/Lib/libnpu_full.a"
    if not lib.exists():
        print(f"  [错误] 缺少 {lib}")
        return False
    size = lib.stat().st_size
    print(f"  库文件: {lib}  ({size:,} B)")
    if size < 1_000_000:
        print("  [错误] 库文件异常小，可能没拷全")
        return False
    if not do_nm:
        return True
    nm = shutil.which("arm-none-eabi-nm")
    if not nm:
        for cand in (
            "/e/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-nm",
            "E:/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-nm.exe",
        ):
            if Path(cand).exists():
                nm = cand
                break
    if not nm:
        print("  [跳过] 找不到 arm-none-eabi-nm，无法核对符号")
        return True
    try:
        out = subprocess.run([nm, str(lib)], stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, timeout=120).stdout
    except Exception as exc:
        print(f"  [跳过] nm 执行失败: {exc}")
        return True
    ok = b"aton_osal_freertos_wfe" in out
    print(f"  符号 aton_osal_freertos_wfe: {'存在 OK' if ok else '缺失 !! 库不是 FreeRTOS 版'}")
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("root", type=Path, help="新工程根目录")
    ap.add_argument("--project", help="工程名（默认自动检测）")
    ap.add_argument("--config", action="append", help="只处理指定构建目录，可重复")
    ap.add_argument("--dry-run", action="store_true", help="只报告，不写文件")
    ap.add_argument("--no-libs", action="store_true", help="不改 Libraries/objects.mk")
    ap.add_argument("--no-nm", action="store_true", help="跳过库符号检查")
    args = ap.parse_args()

    root = args.root.resolve()
    if not (root / "STM32CubeIDE").is_dir():
        sys.exit(f"[错误] {root} 下没有 STM32CubeIDE 目录")
    tag = stamp()
    mode = "[DRY-RUN] " if args.dry_run else ""
    print(f"{mode}目标工程根: {root}")

    projects = find_projects(root, args.project)
    if not projects:
        sys.exit("[错误] 没找到 .cproject")
    print(f"{mode}.cproject: {', '.join(str(p.relative_to(root)) for p in projects)}")

    configs = args.config or ["Debug", "Release"]
    for cp in projects:
        proj = cp.parent
        print(f"\n=== {proj.name} ===")
        if not args.no_libs:
            print("  检查 NPU 库:")
            check_library(root, not args.no_nm)

        r = patch_cproject(cp, args.dry_run, not args.no_libs, tag)
        print(f"  {cp.name}: 宏替换 {r['macro_replaced']} 处"
              f"{' + 新增 1 处' if r['macro_inserted'] else ''}, "
              f"库条目删 {r['libs_removed']} 加 {r['libs_added']}, "
              f"{'已改动' if r['changed'] else '无需改动'}")
        if r["macro_replaced"] == 0 and not r["macro_inserted"] and TARGET not in \
                r["after"].decode("utf-8", "replace"):
            print("    [警告] 未写入 FreeRTOS 宏，请检查工程配置")

        for cfg in configs:
            cfg_dir = proj / cfg
            if not cfg_dir.is_dir():
                continue
            print(f"  {cfg}/subdir.mk:")
            results = patch_subdir_mk(cfg_dir, args.dry_run, tag)
            if not results:
                print("    (没有找到含 LL_ATON_OSAL 的编译命令)")
            for rel, hits, changed in results:
                print(f"    {rel}: {hits} 处 -> "
                      f"{'已改动' if changed else '本来就是 FREERTOS'}")
            if not args.no_libs:
                objs = patch_objects_mk(cfg_dir, args.dry_run, tag)
                if objs:
                    print(f"    objects.mk LIBS -> -l:libnpu_full.a "
                          f"({'已改动' if objs[1] else '无需改动'})")

    print(f"\n完成{'(试运行，未写任何文件)' if args.dry_run else ''}。")
    if not args.dry_run:
        print("下一步：CubeIDE 中 Refresh/重启工程以重新读取 .cproject，然后 clean build。")
        print("注意：IDE 构建会按 .cproject 重新生成 subdir.mk；改 subdir.mk 只解决命令行 make。")


if __name__ == "__main__":
    main()
