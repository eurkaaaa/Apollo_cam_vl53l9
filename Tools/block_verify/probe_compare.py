#!/usr/bin/env python3
"""写入探针分析：判断某 epoch 的 SRAM 输出 buffer 是否被真实计算写入。

由 gen_block_gdb.py --probe-epoch N 生成的两份 dump：
  probe_eNNN_<tensor>_start.bin   block 执行前，地址 0x342E0000
  probe_eNNN_<tensor>_end.bin     block 执行后，同一地址

判定逻辑（核心）：
  start == end             -> 该地址在 block 执行期间根本没被写（残留/固定填充）
                              => 问题在 DMA 输出配置 / 地址映射 / 该节点被省略
  start != end, end 有熵   -> 被真实计算覆盖，原"0% 一致"是权重/数值问题
  start == end 且低熵固定  -> 最严重：连残留都不是有效数据，是固定字节模式

同时对 E0(输入) 和 PC 参考做交叉比对，帮助区分"残留的是谁"。

用法：
  python probe_compare.py                       # 默认找 dumps/ 下所有 probe_*_start.bin
  python probe_compare.py --epoch 11
  python probe_compare.py --dump-dir dumps --pc pc_ref_cache
"""
from __future__ import annotations

import argparse
import sys
from collections import Counter
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent


def stats(a: np.ndarray) -> dict:
    c = Counter(a.tolist())
    top = c.most_common(4)
    return {
        "size": int(a.size),
        "unique": len(c),
        "top": [(int(v), round(int(n) / a.size * 100, 2)) for v, n in top],
    }


def load(p: Path) -> np.ndarray:
    return np.fromfile(str(p), dtype=np.uint8)


def cmp_pair(a: np.ndarray, b: np.ndarray) -> tuple[int, float]:
    n = min(a.size, b.size)
    if n == 0:
        return 0, 0.0
    diff = int(np.count_nonzero(a[:n] != b[:n]))
    return diff, 100.0 * (1 - diff / n)


def main() -> int:
    ap = argparse.ArgumentParser(description="写入探针分析：判断 SRAM buffer 是否被真实写入")
    ap.add_argument("--dump-dir", default=str(HERE / "dumps"))
    ap.add_argument("--pc", default=str(HERE / "pc_ref_cache"), help="PC 参考 cache 目录（可选）")
    ap.add_argument("--epoch", type=int, default=None, help="只分析指定 epoch（默认全部探针）")
    args = ap.parse_args()

    dump_dir = Path(args.dump_dir)
    pc_dir = Path(args.pc)
    if not dump_dir.is_dir():
        print(f"[error] dump 目录不存在: {dump_dir}", file=sys.stderr)
        return 2

    starts = sorted(dump_dir.glob("probe_*_start.bin"))
    if args.epoch is not None:
        starts = [p for p in starts if f"_e{args.epoch:03d}_" in p.name]
    if not starts:
        print(f"[warn] 没找到 probe_*_start.bin。请先用 --probe-epoch N 重新生成 block_dump.gdb 并上板抓取。")
        return 1

    for sp in starts:
        ep = sp.name.split("_e")[1].split("_")[0]
        tag = sp.name[len("probe_"):-len("_start.bin")]
        endp = dump_dir / f"probe_{tag}_end.bin"
        print("=" * 78)
        print(f"探针 epoch {int(ep):03d}  ({tag})")
        print("=" * 78)
        # end 侧优先用探针自己的 end.bin；没有则回退到常规 End 断点抓的 epochNNN_<tensor>.bin
        # （二者都由同一个 LL_ATON_End_EpochBlock_N 断点在同一时刻 dump，内容等价）
        if not endp.is_file():
            tensor = tag.split("_", 1)[1]  # e011_Add_45_out_0 -> Add_45_out_0
            fallback = dump_dir / f"epoch{int(ep):03d}_{tensor}.bin"
            if fallback.is_file():
                print(f"[info] 无 {endp.name}（探针 end 断点与常规断点是同址，GDB 只命中一个）；")
                print(f"       改用常规 End dump: {fallback.name}")
                endp = fallback
            else:
                print(f"[warn] 缺少 {endp.name} 且找不到常规 dump {fallback.name}，跳过")
                continue
        s = load(sp)
        e = load(endp)
        print(f"  start dump : {sp.name}  ({s.size} B)")
        print(f"  end   dump : {endp.name}  ({e.size} B)")

        # 1) start vs end —— 核心判定
        diff, same_pct = cmp_pair(s, e)
        print(f"\n[核心] start vs end：不同 {diff} B，逐字节一致 {same_pct:.3f}%")
        ss, es = stats(s), stats(e)
        print(f"  start: 唯一值={ss['unique']}  最常见={ss['top']}")
        print(f"  end  : 唯一值={es['unique']}  最常见={es['top']}")
        if diff == 0:
            print("  >>> 判定：block 执行前后该地址内容完全一致 => 该 SRAM buffer 未被真实写入（残留/固定填充）。")
        else:
            print("  >>> 判定：block 执行前后内容改变 => 该地址被 block 真实覆盖；")
            print("      若 end 仍是低熵(唯一值<40)固定模式，则写入的是错误来源（DMA 源/权重），不是正常特征图。")

        # 2) 与 E0 输入比对（判断是否残留输入）
        e0 = dump_dir / "epoch000_Input_2_out_0.bin"
        if e0.is_file():
            a0 = load(e0)
            d1, p1 = cmp_pair(s, a0[:s.size])
            d2, p2 = cmp_pair(e, a0[:e.size])
            print(f"\n[交叉] vs E0 输入(同址 0x342E0000, 取前 N 字节)：")
            print(f"  start vs E0: 一致 {p1:.3f}%   end vs E0: 一致 {p2:.3f}%")
            if p1 > 50:
                print("  >>> start 基本就是 E0 输入残留（该地址在上一个生命周期装过输入）。")

        # 3) 与常规 dump（End 断点抓的那份）比对，验证探针本身可靠
        normal = dump_dir / f"epoch{int(ep):03d}_"
        cands = list(dump_dir.glob(normal.name + "*.bin"))
        cands = [p for p in cands if not p.name.startswith("probe_")]
        for c in cands[:1]:
            cc = load(c)
            d3, p3 = cmp_pair(e, cc[:e.size])
            print(f"\n[自检] end vs 常规 dump {c.name}: 一致 {p3:.3f}%"
                  f"  ({'探针可靠' if p3 > 99 else '两份不一致，需查断点时机'})")

        # 4) 与 PC 参考比对
        pcs = list(pc_dir.glob(f"epoch{int(ep):03d}_*.bin"))
        for pcp in pcs[:1]:
            pr = load(pcp)
            d4, p4 = cmp_pair(e, pr[:e.size])
            print(f"[交叉] end vs PC 参考 {pcp.name}: 一致 {p4:.3f}%")
        print()

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
