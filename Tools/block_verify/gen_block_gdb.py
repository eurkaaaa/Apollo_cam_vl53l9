#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_block_gdb.py — Apollo_2 逐 block(epoch) 验证：GDB 脚本 + 清单生成器

设计思路
--------
X-CUBE-AI 生成的 network.c 在每个 epoch 结束时都会调用一个静态回调
``LL_ATON_End_EpochBlock_<N>(const void *epoch_block)``（epoch=0 没有 End，
用 ``LL_ATON_Start_EpochBlock_1`` 代替，此时输入 buffer 已就绪）。

本脚本把「哪个 epoch 的哪个输出张量在哪个地址、多大、什么类型/布局」这三件事
从三个数据源交叉核对出来，然后生成一份纯 GDB 命令脚本：在每个回调入口下断点，
断点命中时用 ``dump binary memory`` 把该 epoch 的全部输出张量各导出一个二进制文件
（等价于对该内存区间做一次 mini core dump），随后自动 continue，直到整个推理跑完。

数据来源
  1. ELF 符号表      —— 确认 LL_ATON_End_EpochBlock_N 真实存在（不靠猜）
  2. network.c       —— 每个 buffer 的 addr_base + offset_start/offset_end
  3. network_c_info  —— format / shape / intq(scale,zp) / epochs(start,end) / batch
  4. optimized ONNX  —— 张量名 + 语义 shape（PC 参考推理的取值点）

用法
  # 只 dump 关键块（快）
  python gen_block_gdb.py --epochs 0,2,11,132,133,134,135

  # dump 全部可验证张量（默认，一次完整推理内完成）
  python gen_block_gdb.py

  # 全量张量（含 cp_in / inserted 等中间别名，体积更大）
  python gen_block_gdb.py --include-unverifiable

产物
  <out-dir>/block_dump.gdb        纯 GDB 命令脚本（可直接 source）
  <out-dir>/blocks_manifest.json  清单：epoch -> 张量 -> (文件, 地址, 字节数, 类型, 布局)
  <out-dir>/run_blocks.bat        可选：一条命令启动 gdb 并 source
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
import sys
from datetime import datetime
from pathlib import Path

# ---------------------------------------------------------------- 常量与路径

HERE = Path(__file__).resolve().parent
PROJECT_DEFAULT = Path(r"D:\STM32\STM32CubeIDE\Apollo_2")

DEFAULT_NETWORK_C = PROJECT_DEFAULT / "Appli/X-CUBE-AI/App/network.c"
DEFAULT_CINFO = Path(r"C:\Users\haoli\.stm32cubemx\network_output\network_c_info.json")
DEFAULT_ONNX = Path(r"C:\Users\haoli\.stm32cubemx\network_output\ssd_mobilenet_v2_fpnlite_100_256_int8_OE_3_3_0.onnx")
DEFAULT_ELF = PROJECT_DEFAULT / "STM32CubeIDE/Appli/Debug/Apollo_2_Appli.elf"
DEFAULT_GDB = Path(r"E:\STM32CubeCLT_1.21.0\GNU-tools-for-STM32\bin\arm-none-eabi-gdb.exe")

FMT_TO_DTYPE = {
    "STAI_FORMAT_S8": "int8",
    "STAI_FORMAT_U8": "uint8",
    "STAI_FORMAT_FLOAT": "float32",
    "STAI_FORMAT_Q": "fxp16",       # 定点临时缓冲，布局私有，不做数值比较
}
DTYPE_SIZE = {"int8": 1, "uint8": 1, "float32": 4, "fxp16": 2}

SCHEMA = "block_verify/1"


# ---------------------------------------------------------------- 小工具

def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def parse_epochs_arg(text: str | None):
    """'0,11,132-135' -> 有序去重列表；None 表示全部"""
    if not text:
        return None
    out = []
    for part in text.replace(" ", "").split(","):
        if not part:
            continue
        if "-" in part:
            a, b = part.split("-", 1)
            out.extend(range(int(a), int(b) + 1))
        else:
            out.append(int(part))
    return sorted(set(out))


# ---------------------------------------------------------------- ELF 符号表

def elf_symbols(path: Path) -> dict[str, int]:
    """极简 ELF32 little-endian 符号表解析，返回 {符号名: 地址}。

    只依赖标准库，避免 pyelftools / nm 的环境依赖。
    """
    data = path.read_bytes()
    if data[:4] != b"\x7fELF":
        raise ValueError(f"不是 ELF 文件: {path}")
    ei_class = data[4]
    if ei_class != 1:
        raise ValueError("只支持 ELF32（Cortex-M）")
    (e_shoff,) = struct.unpack_from("<I", data, 0x20)
    (e_shentsize,) = struct.unpack_from("<H", data, 0x2E)
    (e_shnum,) = struct.unpack_from("<H", data, 0x30)
    (e_shstrndx,) = struct.unpack_from("<H", data, 0x32)

    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        name_off, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize = \
            struct.unpack_from("<IIIIIIIIII", data, off)
        secs.append(dict(name_off=name_off, type=sh_type, offset=sh_offset,
                         size=sh_size, link=sh_link, entsize=sh_entsize))

    if e_shstrndx >= len(secs):
        return {}
    shstr = secs[e_shstrndx]
    shstr_data = data[shstr["offset"]: shstr["offset"] + shstr["size"]]

    def cstr(blob: bytes, off: int) -> str:
        end = blob.find(b"\0", off)
        return blob[off:end].decode("latin-1") if end >= 0 else ""

    syms: dict[str, int] = {}
    for sec in secs:
        if sec["type"] not in (2, 11):     # SHT_SYMTAB / SHT_DYNSYM
            continue
        if sec["link"] >= len(secs):
            continue
        strtab = secs[sec["link"]]
        strdata = data[strtab["offset"]: strtab["offset"] + strtab["size"]]
        entsize = sec["entsize"] or 16
        for off in range(sec["offset"], sec["offset"] + sec["size"], entsize):
            if off + 16 > len(data):
                break
            st_name, st_value, _size, _info, _other, _shndx = struct.unpack_from("<IIIBBH", data, off)
            if not st_name:
                continue
            nm = cstr(strdata, st_name)
            if nm and nm not in syms:
                syms[nm] = st_value
    return syms


def epoch_callbacks(network_c: Path, elf: Path | None) -> tuple[set[int], set[int], str]:
    """返回 (End 断点可用的 epoch 集合, Start 可用的 epoch 集合, 来源说明)"""
    ends, starts, src = set(), set(), ""
    if elf and elf.is_file():
        try:
            syms = elf_symbols(elf)
            for nm in syms:
                m = re.fullmatch(r"LL_ATON_End_EpochBlock_(\d+)", nm)
                if m:
                    ends.add(int(m.group(1)))
                m = re.fullmatch(r"LL_ATON_Start_EpochBlock_(\d+)", nm)
                if m:
                    starts.add(int(m.group(1)))
            if ends:
                src = f"ELF {elf.name}: {len(ends)} 个 End 回调、{len(starts)} 个 Start 回调"
        except Exception as exc:                      # noqa: BLE001
            print(f"[warn] 解析 ELF 符号失败({exc})，回退到 network.c 正则", file=sys.stderr)
    if not ends and network_c.is_file():
        text = network_c.read_text(encoding="utf-8", errors="ignore")
        ends = {int(m) for m in re.findall(r"LL_ATON_End_EpochBlock_(\d+)\s*\(", text)}
        starts = {int(m) for m in re.findall(r"LL_ATON_Start_EpochBlock_(\d+)\s*\(", text)}
        src = f"network.c 正则: {len(ends)} 个 End 回调、{len(starts)} 个 Start 回调"
    return ends, starts, src


def parse_sw_compute_epochs(path: Path) -> set[int]:
    """返回「真正的计算发生在 End_EpochBlock_N 函数体内」的 epoch 集合。

    绝大多数 epoch 的计算在 Start_EpochBlock_N 之后、End 回调之前完成，
    所以在 End 回调入口 dump 能拿到输出。但 SW 算子（Resize / Softmax /
    DequantizeLinear）的生成代码直接写在 ``LL_ATON_End_EpochBlock_N``
    函数体里，并在函数末尾才调用 ``ll_sw_forward_*``。此时在 End 入口
    下断点抓到的还是**上一帧残留**（典型表现：整片 0x00）。

    对这些 epoch，输出必须延后到下一个 epoch 的 Start 回调（或下一个
    可用回调）再 dump，此时算子已执行完、buffer 生命周期尚未结束。
    """
    if not path.is_file():
        return set()
    src = path.read_text(encoding="utf-8", errors="ignore")
    parts = re.split(r"static void LL_ATON_End_EpochBlock_(\d+)\s*\(", src)
    out: set[int] = set()
    for i in range(1, len(parts), 2):
        body = parts[i + 1] if i + 1 < len(parts) else ""
        if "ll_sw_forward_" in body or "LL_SW_" in body:
            out.add(int(parts[i]))
    return out


# ---------------------------------------------------------------- 数据源解析

def parse_network_c(path: Path) -> dict[str, dict]:
    """name -> {address, offset_start, epoch, chpos, type, nbits, is_param, ...}"""
    src = path.read_text(encoding="utf-8", errors="ignore")
    pat = re.compile(
        r"\{\s*\.name = \"([^\"]+)\",\s*"
        r"\.addr_base = \{\(unsigned char \*\)\((0x[0-9a-fA-F]+)UL\).*?"
        r"\.offset_start = (\d+),\s*\.offset_end = (\d+),\s*\.offset_limit = \d+,\s*"
        r"\.is_user_allocated = (\d+),\s*\.is_param = (\d+),\s*"
        r"\.epoch = (\d+),\s*\.batch = (\d+),\s*"
        r"\.mem_shape = ([A-Za-z0-9_]+),\s*\.mem_ndims = (\d+),\s*"
        r"\.chpos = (CHPos_\w+),\s*"
        r"\.Qm = (-?\d+),\s*\.Qn = (-?\d+),\s*\.Qunsigned = (\d+),\s*"
        r"\.type = (DataType_\w+),\s*\.nbits = (\d+)",
        re.S,
    )
    out: dict[str, dict] = {}
    for m in pat.finditer(src):
        (name, base, os_, oe, _ua, is_param, epoch, batch,
         mem_shape, mem_ndims, chpos, _qm, _qn, _qu, type_, nbits) = m.groups()
        out[name] = {
            "address": int(base, 16) + int(os_),
            "offset_start": int(os_),
            "offset_end": int(oe),
            "epoch": int(epoch),
            "batch": int(batch),
            "chpos": chpos,
            "type": type_,
            "nbits": int(nbits),
            "is_param": int(is_param),
            "mem_shape": mem_shape,
            "mem_ndims": int(mem_ndims),
        }
    return out


def load_cinfo(path: Path) -> dict[str, dict]:
    d = json.loads(path.read_text(encoding="utf-8"))
    return {b["name"]: b for b in d["buffers"]}


def parse_dma_input_addrs(path: Path) -> dict[int, set[int]]:
    """epoch -> 被 DMA 真实读取（in port）的 buffer 起始地址集合。

    network.c 里每个 LL_Streng_TensorInitTypeDef *_dma_init_in_<port>_<epoch>
    的 .addr_base 就是该 epoch 真正从内存读的输入。用它校验输入测试点，
    避免把「同一 epoch 内被写入但与目标算子无关」的 buffer 误当成输入。
    权重输入（0x7100_0000 起）是参数，不是激活，单独排除。
    """
    src = path.read_text(encoding="utf-8", errors="ignore")
    lines = src.splitlines()
    out: dict[int, set[int]] = {}
    sym_re = re.compile(r"LL_Streng_TensorInitTypeDef\s+(\w+)\s*=\s*\{")
    addr_re = re.compile(r"0x([0-9a-fA-F]+)UL")
    for i, line in enumerate(lines):
        m = sym_re.search(line)
        if not m or "_dma_init_in_" not in m.group(1):
            continue
        tail = m.group(1).rsplit("_", 1)[-1]
        if not tail.isdigit():
            continue
        ep = int(tail)
        base = None
        for follow in lines[i + 1:i + 20]:
            if ".addr_base" in follow and base is None:
                a = addr_re.search(follow)
                if a:
                    base = int(a.group(1), 16)
            if ".offset_start" in follow and base is not None:
                o = re.search(r"=\s*(\d+)", follow)
                if o:
                    addr = base + int(o.group(1))
                    # 排除 xSPI2 flash 权重区（0x7000_0000-0x7FFF_FFFF）；
                    # HyperRAM 0x9000_0000 与 SRAM 0x3400_0000 都是激活区，保留。
                    if not (0x70000000 <= addr < 0x80000000):
                        out.setdefault(ep, set()).add(addr)
                break
    return out


def parse_dma_inputs_by_node(path: Path) -> dict[tuple[int, str], set[int]]:
    """(epoch, 算子名) -> 该算子 DMA 真实读取的激活地址集合。

    与 parse_dma_input_addrs 的区别：按「算子名」而非只按 epoch 分组。
    同一 epoch 内可以有多个算子（如 E11 有 Conv2D_42 和 Add_45），
    它们的输入地址不同。输入测试点只应取「产生该 epoch 输出张量的算子」的输入，
    否则会把同 epoch 其它算子的输入误当成该 block 的输入（假差异根源）。
    """
    lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
    out: dict[tuple[int, str], set[int]] = {}
    sym_re = re.compile(r"LL_Streng_TensorInitTypeDef\s+(\w+)\s*=\s*\{")
    addr_re = re.compile(r"0x([0-9a-fA-F]+)UL")
    off_re = re.compile(r"=\s*(\d+)")
    for i, line in enumerate(lines):
        m = sym_re.search(line)
        if not m or "_dma_init_in_" not in m.group(1):
            continue
        sym = m.group(1)
        if "_ca_pipe_" in sym:  # 内部流水线拆分，非独立算子输入端口
            continue
        node = sym.split("_dma_init_in_", 1)[0]
        tail = sym.rsplit("_", 1)[-1]
        if not tail.isdigit():
            continue
        ep = int(tail)
        base = None
        for follow in lines[i + 1:i + 20]:
            if ".addr_base" in follow and base is None:
                a = addr_re.search(follow)
                if a:
                    base = int(a.group(1), 16)
            if ".offset_start" in follow and base is not None:
                o = off_re.search(follow)
                if o:
                    addr = base + int(o.group(1))
                    if not (0x70000000 <= addr < 0x80000000):
                        out.setdefault((ep, node), set()).add(addr)
                break
    return out


def parse_schedule(network_c: Path) -> tuple[dict[str, int], set[str]]:
    """从 network.c 的调度注释里恢复"节点在哪个 epoch 执行"。

    生成代码中每个 epoch 前都有 ``/* scheduling epoch=N nodes=M */``，函数体内的
    ``/* kind=Conv node=Conv2D_9 */`` 注释标明本 epoch 执行了哪些节点。这比 c_info 的
    ``epochs.start``（缓冲区生命期起点，不等于被写入的时刻）更准确。

    返回 (node -> epoch, 被优化省略的节点集合)
    """
    src = network_c.read_text(encoding="utf-8", errors="ignore")
    parts = re.split(r"/\*\s*scheduling epoch=(\d+)\s+nodes=(\d+)", src)
    node_epoch: dict[str, int] = {}
    omitted: set[str] = set()
    for i in range(1, len(parts), 3):
        e = int(parts[i])
        body = parts[i + 2] if i + 2 < len(parts) else ""
        for m in re.finditer(r"node=([A-Za-z0-9_]+)", body):
            node_epoch.setdefault(m.group(1), e)
        for line in body.splitlines():
            if "can be omitted" in line or "no resources allocated" in line:
                omitted.update(re.findall(r"node=([A-Za-z0-9_]+)", line))
    return node_epoch, omitted


def producer_node(tensor: str) -> str:
    """Transpose_550_out_0_cp_in_502 -> Transpose_550"""
    m = re.match(r"^(.+?)_out_\d+", tensor)
    return m.group(1) if m else tensor


def onnx_index(path: Path | None) -> dict[str, dict]:
    """名字 -> {dtype, shape}；没装 onnx 时返回空（只影响"可验证"筛选，不影响 dump）"""
    if not path or not Path(path).is_file():
        return {}
    try:
        import onnx
    except ImportError:
        print("[warn] 未安装 onnx，跳过 ONNX 交叉核对（--all 输出全部张量）", file=sys.stderr)
        return {}
    model = onnx.shape_inference.infer_shapes(onnx.load(str(path)))
    tmap = {1: "float32", 2: "uint8", 3: "int8", 4: "int16", 7: "int64", 9: "bool", 10: "float16"}
    info: dict[str, dict] = {}
    for v in list(model.graph.input) + list(model.graph.value_info) + list(model.graph.output):
        tt = v.type.tensor_type
        info[v.name] = {
            "dtype": tmap.get(tt.elem_type, str(tt.elem_type)),
            "shape": [d.dim_value if d.dim_value else 0 for d in tt.shape.dim],
        }
    return info


def layout_of(chpos: str, batch: int) -> tuple[str, int]:
    """chpos + 通道分块 -> (布局标签, 块因子)"""
    if chpos == "CHPos_First":
        return "CHW", 1
    if chpos == "CHPos_Last":
        return "HWC", 1
    if batch and batch > 1:
        return f"C{batch}HW{batch}", batch      # 通道被切成 batch 个块，块内 NHWC 式交错
    return "CHW", 1


# ---------------------------------------------------------------- 清单构建

def build_manifest(args) -> dict:
    network_c = Path(args.network_c)
    cinfo_p = Path(args.cinfo)
    onnx_p = Path(args.onnx) if args.onnx else None
    elf = Path(args.elf) if args.elf else None

    addr = parse_network_c(network_c)
    cinfo = load_cinfo(cinfo_p)
    onnx_info = onnx_index(onnx_p)
    ends, starts, sym_src = epoch_callbacks(network_c, elf)
    node_epoch, omitted = parse_schedule(network_c)
    sw_compute = parse_sw_compute_epochs(network_c)
    if sw_compute:
        print(f"[info] SW 算子在 End 回调体内执行的 epoch: {sorted(sw_compute)}"
              " -> 输出 dump 延后到下一 epoch 的 Start 回调", file=sys.stderr)

    want = parse_epochs_arg(args.epochs)
    dump_dir = Path(args.out_dir).resolve()

    # 可验证集合：network.c + c_info + ONNX 三方同名（ONNX 缺失时退化为两方）
    verifiable = set(addr) & set(cinfo)
    if onnx_info:
        verifiable &= set(onnx_info)
    if args.all_tensors:
        verifiable = set(addr) & set(cinfo)

    # ---- 输入张量：epoch=0 的输入 buffer，在 Start_EpochBlock_1 之前已就绪 ----
    input_name = args.input_name
    if not input_name:
        cand = [n for n, b in cinfo.items()
                if (b.get("epochs") or {}).get("start") == 0 and not b.get("is_param")
                and b.get("size_bytes", 0) > 0 and n in addr]
        input_name = cand[0] if cand else None

    blocks: dict[int, list[dict]] = {}
    seen: set[tuple[int, int, int]] = set()

    for name in sorted(verifiable):
        ci, ai = cinfo[name], addr[name]
        if ci.get("is_param"):
            continue
        ep = ci.get("epochs") or {}
        e_start = int(ep.get("start", -1))
        if e_start < 0:
            continue
        # 缓冲区生命期起点 != 被写入的时刻：优先用调度注释里的节点 epoch
        node = producer_node(name)
        ne = node_epoch.get(node)
        epoch_src = "cinfo"
        if ne is not None and ne >= e_start:
            if ne != e_start:
                epoch_src = "schedule"
            e_start = ne
        materialized = node not in omitted
        if want is not None and e_start not in want:
            continue
        size = int(ci.get("size_bytes") or 0)
        if size <= 0:
            continue

        fmt = FMT_TO_DTYPE.get(ci["format"], ci["format"])
        if fmt not in DTYPE_SIZE:
            continue
        # 字节数校验：size 必须能整除元素宽度
        if size % DTYPE_SIZE[fmt]:
            print(f"[warn] {name}: size_bytes={size} 不能整除 {fmt} 宽度，跳过", file=sys.stderr)
            continue

        layout, blk = layout_of(ai["chpos"], int(ci.get("batch") or 1))
        q = ci.get("intq") or {}
        sc = (q.get("scales") or [None])[0]
        zp = (q.get("offsets") or [None])[0]

        key = (e_start, int(ai["address"]), size)
        alias_of = None
        if key in seen and args.dedupe:
            # 同一 epoch 内同地址同长度的别名（cp_in / inserted 等）只 dump 一次
            for t in blocks.get(e_start, []):
                if (t["addr"], t["bytes"]) == (key[1], key[2]):
                    t["aliases"].append(name)
                    alias_of = t["name"]
                    break
            if alias_of:
                continue
        seen.add(key)

        blocks.setdefault(e_start, []).append({
            "name": name,
            "file": f"epoch{e_start:03d}_{name}.bin",
            "addr": int(ai["address"]),
            "bytes": size,
            "dtype": fmt,
            "producer": node,
            "epoch_source": epoch_src,
            "materialized": materialized,
            "shape": list(ci.get("shape") or []),
            "mem_shape": list(ai.get("mem_shape") or ci.get("shape") or []),
            "onnx_shape": list((onnx_info.get(name) or {}).get("shape") or ci.get("shape") or []),
            "layout": layout,
            "block": blk,
            "scale": float(sc) if sc is not None else None,
            "zero_point": int(zp) if zp is not None else None,
            "chpos": ai["chpos"],
            "onnx_tensor": name if name in onnx_info else None,
            "aliases": [],
        })

    # ---- 输入测试点：把在 epoch e 被 DMA 真实读取的激活 buffer 纳入验证 ----
    # 判据（已修正）：c_info 中 epochs.end == e 的非参数激活 buffer **且**
    # 其地址出现在 network.c 中该 epoch 的 *_dma_init_in_* 的 .addr_base。
    # 旧判据只看 epochs.end，会把同 epoch 内被写入但与目标算子无关的 buffer
    # 误当成输入（如 E11 的 Conv2D_42_zero_off_out_73 其实是 Conv2D_42 的输入，
    # 不是 Add_45 的输入），产生假差异。
    # 注意：ARITH_AFFINE 的第二输入常由 ARITH 单元内部直传，不落独立 buffer、
    # 也没有 DMA 地址，因此无法抓取；这类输入只能靠 affine 公式反证，不在测试点内。
    # 用 --inputs-epoch 指定；不指定时默认空（保持向后兼容）。
    inputs_by_epoch: dict[int, list[dict]] = {}
    inputs_epochs = set(getattr(args, "inputs_epoch", None) or [])
    dma_by_node = parse_dma_inputs_by_node(network_c)
    dma_all = parse_dma_input_addrs(network_c)
    # 每个 epoch 的「目标算子」= 产生该 epoch 输出张量的算子（Add_45_out_0 -> Add_45）。
    # 输入测试点只取这些目标算子的 DMA 输入；同 epoch 内其它算子（如 E11 的
    # Conv2D_42）的输入不算，否则就是之前 E11/E17 假差异的根源。
    epoch_target_nodes: dict[int, set[str]] = {}
    for e, outs in blocks.items():
        for t in outs:
            node = re.sub(r"_out_\d+$", "", t["name"])
            if (e, node) in dma_by_node:
                epoch_target_nodes.setdefault(e, set()).add(node)
    # 无输出张量的 block（如 E4-E8 只有输入测试点）：没有目标算子可限定，
    # 退化为取该 epoch 的全部 DMA 读地址（这些确实是对应 Conv2D 的输入）。
    if inputs_epochs:
        for name, ci in cinfo.items():
            if ci.get("is_param") or name not in addr:
                continue
            ep = ci.get("epochs") or {}
            e_end = int(ep.get("end", -1))
            if e_end not in inputs_epochs:
                continue
            # 精确的 DMA 校验：有输出算子的 block 只认该算子的输入；
            # 无输出算子的 block（E4-E8）取该 epoch 全部 DMA 读地址。
            ai_addr = int(addr[name]["address"])
            targets = epoch_target_nodes.get(e_end, set())
            if targets:
                valid = any(ai_addr in dma_by_node.get((e_end, node), set())
                            for node in targets)
            else:
                valid = ai_addr in dma_all.get(e_end, set())
            if not valid:
                continue
            size = int(ci.get("size_bytes") or 0)
            if size <= 0:
                continue
            fmt = FMT_TO_DTYPE.get(ci["format"], ci["format"])
            if fmt not in DTYPE_SIZE or size % DTYPE_SIZE[fmt]:
                continue
            ai = addr[name]
            q = ci.get("intq") or {}
            sc = (q.get("scales") or [None])[0]
            zp = (q.get("offsets") or [None])[0]
            layout, blk = layout_of(ai["chpos"], int(ci.get("batch") or 1))
            t = {
                "name": name,
                "file": f"epoch{e_end:03d}_in_{name}.bin",
                "addr": int(ai["address"]),
                "bytes": size,
                "dtype": fmt,
                "producer": producer_node(name),
                "epoch_source": "cinfo",
                "materialized": producer_node(name) not in omitted,
                "shape": list(ci.get("shape") or []),
                "mem_shape": list(ai.get("mem_shape") or ci.get("shape") or []),
                "onnx_shape": list((onnx_info.get(name) or {}).get("shape") or ci.get("shape") or []),
                "layout": layout,
                "block": blk,
                "scale": float(sc) if sc is not None else None,
                "zero_point": int(zp) if zp is not None else None,
                "chpos": ai["chpos"],
                "onnx_tensor": name if name in onnx_info else None,
                "aliases": [],
                "role": "input",
            }
            inputs_by_epoch.setdefault(e_end, []).append(t)

    # ---- 按 epoch 排序，绑定断点 ----
    out_blocks = []
    for e in sorted(set(blocks) | set(inputs_by_epoch)):
        # epoch 0 没有 End 回调 -> 用 Start_EpochBlock_1
        if e == 0:
            bp = "LL_ATON_Start_EpochBlock_1"
            has_bp = (1 in starts) or not starts
        else:
            bp = f"LL_ATON_End_EpochBlock_{e}"
            has_bp = (e in ends) or not ends
        deferred = False
        dump_reason = None
        if e in sw_compute and e > 0:
            # End_EpochBlock_e 函数体里才真正执行 SW 算子，入口断点抓到的是旧 buffer。
            # 延后到 e+1 的 Start 回调；若该 epoch 没有 Start 回调，退到它的 End 入口
            # （此时 e 的输出已写完、且 e+1 自己的 SW 算子尚未执行）。
            nxt = e + 1
            if (nxt in starts) or not starts:
                bp = f"LL_ATON_Start_EpochBlock_{nxt}"
                has_bp = True
                reason = (f"SW 算子在 End_EpochBlock_{e} 函数体内执行，"
                          f"输出 dump 延后到 Start_EpochBlock_{nxt}")
            elif nxt in ends:
                bp = f"LL_ATON_End_EpochBlock_{nxt}"
                has_bp = True
                reason = (f"SW 算子在 End_EpochBlock_{e} 函数体内执行，"
                          f"Start_EpochBlock_{nxt} 不存在，退到 End_EpochBlock_{nxt} 入口")
            else:
                reason = (f"SW 算子在 End_EpochBlock_{e} 内执行，且找不到 e+1 回调"
                          "，输出 dump 时机不可靠")
            deferred = True
            dump_reason = reason
            print(f"[warn] epoch {e}: {reason}", file=sys.stderr)
        # 输入测试点 dump 在 e 的 Start 断点（执行前，输入就绪且未被覆盖）
        ibp = f"LL_ATON_Start_EpochBlock_{e}" if e > 0 else bp
        iok = (e in starts) or not starts if e > 0 else has_bp
        blk = {
            "epoch": e,
            "breakpoint": bp,
            "breakpoint_ok": bool(has_bp),
            "tensors": sorted(blocks.get(e, []), key=lambda t: -t["bytes"]),
        }
        if deferred:
            blk["dump_deferred"] = True
            blk["dump_reason"] = dump_reason
        if e in inputs_by_epoch:
            blk["input_breakpoint"] = ibp
            blk["input_breakpoint_ok"] = bool(iok)
            blk["input_tensors"] = sorted(inputs_by_epoch[e], key=lambda t: -t["bytes"])
        out_blocks.append(blk)

    n_tensors = sum(len(b["tensors"]) + len(b.get("input_tensors", [])) for b in out_blocks)
    total_bytes = sum(
        t["bytes"] for b in out_blocks
        for t in (b["tensors"] + b.get("input_tensors", []))
    )

    manifest = {
        "schema": SCHEMA,
        "generated_at": datetime.now().isoformat(timespec="seconds"),
        "project": str(PROJECT_DEFAULT),
        "symbol_source": sym_src,
        "sources": {
            "elf": str(elf) if elf else None,
            "network_c": str(network_c),
            "cinfo": str(cinfo_p),
            "onnx": str(onnx_p) if onnx_p else None,
        },
        "hashes": {
            "elf": sha256(elf) if elf and elf.is_file() else None,
            "network_c": sha256(network_c) if network_c.is_file() else None,
            "cinfo": sha256(cinfo_p) if cinfo_p.is_file() else None,
            "onnx": sha256(onnx_p) if onnx_p and onnx_p.is_file() else None,
        },
        "dump_dir": str(dump_dir),
        "input": input_name,
        "stats": {
            "blocks": len(out_blocks),
            "tensors": n_tensors,
            "bytes": total_bytes,
            "epoch_total": (max(ends) if ends else None),
        },
        "blocks": out_blocks,
    }
    return manifest


# ---------------------------------------------------------------- GDB 脚本

def _core_regions(manifest: dict) -> list[tuple[int, int, str]]:
    """从张量地址推导需要整块导出的内存区（页对齐 + 合并相邻区间）。

    ST-LINK 远程目标不支持 gcore，因此用 dump binary memory 导出 AI 激活池。
    按地址高位分簇：内部 SRAM 池 (0x34xxxxxx) 与 HyperRAM 池 (0x90xxxxxx)。
    """
    spans: list[tuple[int, int]] = []
    for blk in manifest["blocks"]:
        for t in blk["tensors"]:
            spans.append((t["addr"], t["addr"] + t["bytes"]))
    if not spans:
        return []
    # 按最高有效字节分簇（0x34 / 0x90），各簇内取 min..max 并向下/向上页对齐
    clusters: dict[int, list[tuple[int, int]]] = {}
    for lo, hi in spans:
        clusters.setdefault(lo >> 24, []).append((lo, hi))
    out = []
    for key in sorted(clusters):
        lo = min(s[0] for s in clusters[key]) & ~0xFFF
        hi = (max(s[1] for s in clusters[key]) + 0xFFF) & ~0xFFF
        out.append((lo, hi, "sram" if key == 0x34 else "hyperram"))
    return out


def emit_gdb(manifest: dict, args) -> str:
    dump_dir = Path(manifest["dump_dir"]).as_posix()
    flush = (args.flush_cmd or "").strip()
    nd = len(dump_dir) + 1
    L: list[str] = []
    A = L.append

    A("# " + "=" * 78)
    A("# block_dump.gdb — Apollo_2 逐 block(epoch) 输出抓取脚本（自动生成，勿手改）")
    A(f"# 生成时间 : {manifest['generated_at']}")
    A(f"# 生成工具 : gen_block_gdb.py")
    A(f"# ELF      : {manifest['sources']['elf']}")
    A(f"# 断点来源 : {manifest['symbol_source']}")
    A(f"# 规模     : {manifest['stats']['blocks']} 个 block / "
      f"{manifest['stats']['tensors']} 个张量 / "
      f"{manifest['stats']['bytes'] / 1e6:.2f} MB")
    A("#")
    A("# 用法（二选一）：")
    A("#   A. 交互：arm-none-eabi-gdb -q <elf> -x block_dump.gdb")
    A("#              然后 (gdb) continue        # 开始跑，每个断点自动 dump 并继续")
    A("#   B. 批处理：arm-none-eabi-gdb -batch -q <elf> -x block_dump.gdb -ex continue")
    A("#")
    A("# 断点位置说明：常规 epoch 在 End_EpochBlock_N 入口 dump（输出已写入且尚未被复用）。")
    A("# 例外：SW 算子（Resize/Softmax/DequantizeLinear）的计算写在 End_EpochBlock_N")
    A("# 函数体内部，入口处还是旧 buffer；这类 block 的 dump 已自动延后到下一 epoch 的")
    A("# Start 回调（见 manifest 的 dump_deferred / dump_reason）。")
    A("# 必须在上板调试会话中一次推理内完成全部抓取。")
    A("# " + "=" * 78)
    A("")
    A("set pagination off")
    A("set confirm off")
    A("set height 0")
    A("set width 0")
    A("set print elements 0")
    A("set breakpoint pending on")
    # GDB 日志：CubeIDE 的 Debugger Console 在 target 一直 running 时不刷新
    # commands 块里的 printf，只显示最前面几行（典型现象：只看到 BV|start|0）。
    # 用 set logging 把所有输出同步写入文件，判断进度以日志文件和 dump 时间戳为准。
    A(f'set logging file {dump_dir}/bv_session.log')
    A("set logging overwrite on")
    A("set logging enabled on")
    A(f'printf "BV|init|logging={dump_dir}/bv_session.log\\n"')
    # 加载时自动清理旧断点：CubeIDE 会话里残留的旧断点（含 Breakpoints 视图手动加的）
    # 会与本脚本在同一地址叠加，GDB 只命中先装的那个的 commands，导致 dump 不执行。
    A("delete breakpoints")
    A('printf "BV|init|old breakpoints cleared\\n"')
    A("set $bv_blocks = 0")
    A("set $bv_dumps = 0")
    A("")
    A("define bv_clear")
    A("  delete breakpoints")
    A('  printf "BV|cleared\\n"')
    A("end")
    A("")
    A("document bv_clear")
    A("  删除本脚本安装的全部断点")
    A("end")
    A("")
    A("define bv_status")
    A('  printf "BV|status|blocks=%d|dumps=%d\\n", $bv_blocks, $bv_dumps')
    A("  info breakpoints")
    A("end")
    A("")
    A("document bv_status")
    A("  显示已安装断点数与已 dump 次数")
    A("end")
    A("")
    A("define bv_disable")
    A("  disable breakpoints")
    A('  printf "BV|disabled\\n"')
    A("end")
    A("")
    A("document bv_disable")
    A("  临时禁用全部断点（clear 是删除，disable 可再 enable）")
    A("end")
    A("")

    # 所有断点动作先收集、最后统一发射：同一个符号只装一个断点。
    # GDB 对同址断点只命中先装的那个，若分开装会导致另一组 commands 永不执行。
    bp_acts: dict[str, list[str]] = {}
    bp_no_continue: set[str] = set()

    def add_core_actions(sym: str, e: int) -> None:
        acts = bp_acts.setdefault(sym, [])
        # gcore 对 ST-LINK 远程目标不可靠；改为导出实际 AI 内存池镜像
        for lo, hi, tag in _core_regions(manifest):
            acts.append(f"  dump binary memory {dump_dir}/core_epoch{e:03d}_{tag}.bin 0x{lo:08X} 0x{hi:08X}")
        acts.append(f'  printf "BV|core|{e}\\n"')
        # 抓完最后一个 core 后必须清断点并停机：否则 CPU 继续自由运行，
        # FreeRTOS 调度器把它切到任意任务/中断上下文，此时用户点 stop 会
        # 停在不可预测的栈上，表现为"跑飞"。清断点后 CPU 停在此处。
        acts.append("  delete breakpoints")
        acts.append(f'  printf "BV|finished|{e}|dumps=%d|breakpoints cleared, CPU left halted at this breakpoint\\n", $bv_dumps')
        # 断点命中时 CPU 已 halted，commands 块不写 continue 就保持停机。
        # 不要再发 halt/interrupt（部分 GDB 版本无此命令且会打断 commands 块）。
        bp_no_continue.add(sym)

    for blk in manifest["blocks"]:
        e = blk["epoch"]
        if not blk["breakpoint_ok"]:
            A(f"# [skip] epoch {e}: ELF 中找不到 {blk['breakpoint']}")
            continue
        A("")
        A(f"# ---- epoch {e:03d}  ({len(blk['tensors'])} 个输出) ----")
        for t in blk["tensors"]:
            names = t["name"] + (f" (+{len(t['aliases'])} 别名)" if t["aliases"] else "")
            flag = "" if t.get("materialized", True) else "  [写操作被优化省略]"
            A(f"#      {names}  {t['dtype']} {t['shape']} @0x{t['addr']:08X} {t['bytes']}B{flag}")
        if blk.get("dump_deferred"):
            A(f"# [deferred] {blk.get('dump_reason')}")
            continue
        sym = blk["breakpoint"]
        acts = bp_acts.setdefault(sym, [])
        acts.append(f'  printf "BV|start|{e}\\n"')
        if flush:
            acts.append(f"  {flush}")
        for t in blk["tensors"]:
            f = f"{dump_dir}/{t['file']}"
            start = f"0x{t['addr']:08X}"
            end = f"0x{t['addr'] + t['bytes']:08X}"
            acts.append(f"  printf \"BV|dump|{e}|{t['name']}|{start}|{t['bytes']}\\n\"")
            acts.append(f"  dump binary memory {f} {start} {end}")
        acts.append("  set $bv_dumps = $bv_dumps + 1")
        acts.append('  printf "BV|done|%d\\n", $bv_dumps')
        acts.append("  set $bv_blocks = $bv_blocks + 1")
        if args.core_at == e:
            add_core_actions(sym, e)

    # ---- 延迟 dump：SW 算子在 End_N 函数体内执行，输出要等 N+1 的回调才有效 ----
    for blk in manifest["blocks"]:
        if not blk.get("dump_deferred") or not blk["breakpoint_ok"]:
            continue
        e = blk["epoch"]
        sym = blk["breakpoint"]
        acts = bp_acts.setdefault(sym, [])
        acts.append(f'  printf "BV|start|{e}|deferred@{sym}\\n"')
        if flush:
            acts.append(f"  {flush}")
        for t in blk["tensors"]:
            f = f"{dump_dir}/{t['file']}"
            start = f"0x{t['addr']:08X}"
            end = f"0x{t['addr'] + t['bytes']:08X}"
            acts.append(f"  printf \"BV|dump|{e}|{t['name']}|{start}|{t['bytes']}\\n\"")
            acts.append(f"  dump binary memory {f} {start} {end}")
        acts.append("  set $bv_dumps = $bv_dumps + 1")
        acts.append('  printf "BV|done|%d\\n", $bv_dumps')
        acts.append("  set $bv_blocks = $bv_blocks + 1")
        if args.core_at == e:
            add_core_actions(sym, e)

    # ---- Start 侧统一断点：输入测试点 + 写入探针（同一 epoch 合并到一个断点）----
    probe_epochs = set(getattr(args, "probe_epoch", None) or [])
    input_epochs = {
        b["epoch"] for b in manifest["blocks"]
        if b["epoch"] > 0 and b.get("input_tensors") and b.get("input_breakpoint_ok")
    }
    for pe in sorted(probe_epochs | input_epochs):
        blk = next((b for b in manifest["blocks"] if b["epoch"] == pe), None)
        if not blk:
            continue
        sym = f"LL_ATON_Start_EpochBlock_{pe}"
        acts = bp_acts.setdefault(sym, [])
        # (a) 写入探针：输出地址 block 前快照
        if pe in probe_epochs and blk["tensors"]:
            t = blk["tensors"][0]
            lo, hi = t["addr"], t["addr"] + t["bytes"]
            tag = f"e{pe:03d}_{t['name']}"
            acts.append(f'  printf "BV|probe_start|{pe}|{t["name"]}|0x{lo:08X}|{t["bytes"]}\\n"')
            acts.append(f"  dump binary memory {dump_dir}/probe_{tag}_start.bin 0x{lo:08X} 0x{hi:08X}")
        # (b) 输入测试点：Add_45 两输入等，在 block 执行前 dump（此时输入就绪未被覆盖）
        for t in blk.get("input_tensors", []):
            lo, hi = t["addr"], t["addr"] + t["bytes"]
            acts.append(f'  printf "BV|input|{pe}|{t["name"]}|0x{lo:08X}|{t["bytes"]}\\n"')
            acts.append(f"  dump binary memory {dump_dir}/{t['file']} 0x{lo:08X} 0x{hi:08X}")

    # ---- 统一发射：每个符号只 break 一次 ----
    for sym in sorted(bp_acts):
        A("")
        A(f"# ---- breakpoint {sym} ----")
        A(f"break {sym}")
        A("commands")
        A("  silent")
        for act in bp_acts[sym]:
            A(act)
        if sym not in bp_no_continue:
            A("  continue")
        A("end")

    if args.core_at is not None and not any(
            b.get("epoch") == args.core_at and b["breakpoint_ok"] for b in manifest["blocks"]):
        A("")
        A(f"# ---- 可选：在 epoch {args.core_at} 额外导出 AI 内存池完整镜像（体积大，慎用） ----")
        A(f"break LL_ATON_End_EpochBlock_{args.core_at}")
        A("commands")
        A("  silent")
        A(f'  printf "BV|core|{args.core_at}\\n"')
        for lo, hi, tag in _core_regions(manifest):
            A(f"  dump binary memory {dump_dir}/core_epoch{args.core_at:03d}_{tag}.bin 0x{lo:08X} 0x{hi:08X}")
        A("  continue")
        A("end")

    A("")
    A(f'printf "BV|ready|blocks=%d|meta={dump_dir}/blocks_manifest.json\\n", $bv_blocks')
    A("")
    A("# 提示：脚本只装断点，不自动运行；请手动 continue，或使用 -ex continue 批处理。")
    A("")
    return "\n".join(L)


def emit_runner(manifest: dict, gdb: Path, elf: Path, gdb_script: Path) -> str:
    dump_dir = manifest["dump_dir"]
    here = Path(gdb_script).resolve().parent
    verify = here / "verify_runner.bat"
    return "\r\n".join([
        "@echo off",
        "rem 由 gen_block_gdb.py 生成：逐 block 上板抓取（一条命令）",
        "rem 两种执行方式：",
        "rem   [1] 已在 STM32CubeIDE 调试会话中：在 Debugger Console 里执行",
        "rem       source " + str(gdb_script),
        "rem       continue",
        "rem   [2] 独立命令行：先启动 ST-LINK_gdbserver（见同目录 run_server.bat），",
        "rem       再运行本 bat 连 61234 端口自动抓取。",
        "setlocal",
        f'set GDB="{gdb}"',
        f'set ELF="{elf}"',
        f'set SCRIPT="{gdb_script}"',
        "",
        "echo [0/2] 探测 61234 端口是否有 gdbserver...",
        'powershell -NoProfile -Command "(Test-NetConnection -ComputerName 127.0.0.1 -Port 61234 -InformationLevel Quiet -WarningAction SilentlyContinue)" > "%TEMP%\\bv_port.txt" 2>nul',
        'set /p PORT_OK=<"%TEMP%\\bv_port.txt"',
        'if /I "%PORT_OK%"=="True" goto :HAS_SERVER',
        "",
        "echo.",
        "echo [!] 未检测到 gdbserver。请二选一：",
        "echo     A) 先双击 run_server.bat 启动 ST-LINK gdbserver，再重跑本脚本",
        "echo     B) 在 STM32CubeIDE 已暂停的 Debugger Console 里手动执行：",
        "echo        source " + str(gdb_script),
        "echo        continue",
        "echo.",
        "goto :END",
        "",
        ":HAS_SERVER",
        "echo [1/2] 连接 gdbserver :61234，载入 ELF 与 dump 脚本...",
        f'%GDB% -q -batch -ex "file %ELF%" -ex "target remote 127.0.0.1:61234" '
        '-ex "source %SCRIPT%" -ex "continue"',
        'echo [2/2] 抓取完成，输出在 ' + dump_dir,
        "echo        下一步运行 verify_runner.bat 做逐块分析",
        "",
        ":END",
        "pause",
        "",
    ])


def emit_server_bat(elf: Path) -> str:
    """启动 ST-LINK gdbserver（独立命令行模式用）。"""
    servers = [
        Path(r"E:\STM32CubeCLT_1.21.0\STLink-gdb-server\bin\ST-LINK_gdbserver.exe"),
        Path(r"D:\STM32\STM32CubeIDE_2.0.0\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.externaltools.stlink-gdb-server.win32_2.2.300.202509021040\tools\bin\ST-LINK_gdbserver.exe"),
    ]
    exe = next((str(s) for s in servers if s.exists()), str(servers[0]))
    return "\r\n".join([
        "@echo off",
        "rem 启动 ST-LINK gdbserver，监听 61234（与 CubeIDE launch 一致）",
        f'set SERVER="{exe}"',
        'if not exist %SERVER% (echo [!] 找不到 gdbserver: %SERVER% & pause & exit /b 1)',
        'echo 启动 gdbserver ...（保持此窗口打开；抓取完后关掉）',
        '%SERVER% -p 61234 -cp "ST-LINK_gdbserver_config.txt" -d -r -s 0',
        "pause",
        "",
    ])


def emit_verify_bat(here: Path, py: str) -> str:
    """一键分析：固定用带 onnxruntime 的 venv Python。"""
    return "\r\n".join([
        "@echo off",
        "rem 逐 block 分析：板端 dump vs ONNX 参考，输出 report/report.md|json|csv",
        f'set PY="{py}"',
        'if not exist %PY% (echo [!] 找不到 Python: %PY% & pause & exit /b 1)',
        "cd /d " + str(here),
        "%PY% verify_blocks.py --top 0",
        "echo.",
        "echo 报告: " + str(here / "report" / "report.md"),
        "pause",
        "",
    ])


def emit_probe_bat(here: Path, py: str) -> str:
    """写入探针分析：判断 epoch 输出 SRAM buffer 是否被真实写入。"""
    return "\r\n".join([
        "@echo off",
        "rem 写入探针分析：比对 probe_*_start/end.bin，判断 SRAM 是否被真实写入",
        f'set PY="{py}"',
        'if not exist %PY% (echo [!] 找不到 Python: %PY% & pause & exit /b 1)',
        "cd /d " + str(here),
        "%PY% probe_compare.py",
        "pause",
        "",
    ])


# ---------------------------------------------------------------- main

def main() -> int:
    ap = argparse.ArgumentParser(description="生成 Apollo_2 逐 block dump 的 GDB 脚本与清单")
    ap.add_argument("--network-c", default=str(DEFAULT_NETWORK_C))
    ap.add_argument("--cinfo", default=str(DEFAULT_CINFO))
    ap.add_argument("--onnx", default=str(DEFAULT_ONNX), help="留空 '' 表示不做 ONNX 交叉核对")
    ap.add_argument("--elf", default=str(DEFAULT_ELF))
    ap.add_argument("--epochs", default=None, help="只抓指定 epoch，如 0,11,132-135（默认全部）")
    ap.add_argument("--input-name", default=None, help="输入张量名（默认自动找 epoch=0 的输入 buffer）")
    ap.add_argument("--all-tensors", action="store_true",
                    help="dump 全部非参数张量（含 ONNX 里没有的 cp_in/inserted 中间别名）")
    ap.add_argument("--no-dedupe", dest="dedupe", action="store_false",
                    help="同 epoch 同地址的别名也各存一份")
    ap.add_argument("--out-dir", default=str(HERE / "dumps"), help="bin 输出目录")
    ap.add_argument("--out-gdb", default=str(HERE / "block_dump.gdb"))
    ap.add_argument("--out-manifest", default=str(HERE / "blocks_manifest.json"))
    ap.add_argument("--flush-cmd", default="",
                    help='每次 dump 前执行的 gdb 命令，如 "call (void)bv_flush_cache()"（清 D-Cache，见 README）')
    ap.add_argument("--core-at", type=int, default=None, help="在指定 epoch 额外 gcore 一份完整 core")
    ap.add_argument("--probe-epoch", type=int, action="append", default=[],
                    help="对指定 epoch 的输出地址在 block 前/后各 dump 一次（可多次指定），"
                         "用于判断该 SRAM 是否被真实写入，如 --probe-epoch 11")
    ap.add_argument("--inputs-epoch", type=int, action="append", default=None,
                    help="把指定 epoch 的输入 buffer（c_info 中 epochs.end==该 epoch 的非参数"
                         "激活）作为常规测试点，在 Start 断点 dump 并纳入 verify 比对。"
                         "不指定时默认 E11(Add_45) 与 E17(Add_72) 两处 Add 的输入；"
                         "显式指定则覆盖默认值，如 --inputs-epoch 11 --inputs-epoch 17 --inputs-epoch 20")
    ap.add_argument("--gdb", default=str(DEFAULT_GDB))
    ap.add_argument("--emit-runner", action="store_true", help="同时生成 run_blocks.bat")
    args = ap.parse_args()
    # argparse 的 append + 非空 default 会把用户值叠加到默认上；这里显式覆盖
    if args.inputs_epoch is None:
        args.inputs_epoch = [11, 17]

    for p, label in ((args.network_c, "network.c"), (args.cinfo, "c_info")):
        if not Path(p).is_file():
            print(f"[error] 找不到 {label}: {p}", file=sys.stderr)
            return 2

    manifest = build_manifest(args)
    if not manifest["blocks"]:
        print("[error] 没有可 dump 的 epoch（检查 --epochs / 数据源）", file=sys.stderr)
        return 3

    # 目录与脚本落盘
    dump_dir = Path(manifest["dump_dir"])
    dump_dir.mkdir(parents=True, exist_ok=True)
    out_gdb = Path(args.out_gdb)
    out_gdb.parent.mkdir(parents=True, exist_ok=True)
    out_gdb.write_text(emit_gdb(manifest, args), encoding="utf-8", newline="\n")
    Path(args.out_manifest).write_text(json.dumps(manifest, ensure_ascii=False, indent=1) + "\n",
                                       encoding="utf-8")

    if args.emit_runner:
        here = out_gdb.resolve().parent
        b = here / "run_blocks.bat"
        b.write_text(emit_runner(manifest, Path(args.gdb), Path(args.elf), out_gdb),
                     encoding="gbk", newline="\r\n")
        (here / "run_server.bat").write_text(emit_server_bat(Path(args.elf)),
                                             encoding="gbk", newline="\r\n")
        _py = r"D:\pystudy\pystudy\senior\venv\Scripts\python.exe"
        (here / "verify_runner.bat").write_text(emit_verify_bat(here, _py),
                                                encoding="gbk", newline="\r\n")
        (here / "probe_runner.bat").write_text(emit_probe_bat(here, _py),
                                               encoding="gbk", newline="\r\n")

    st = manifest["stats"]
    n_inputs = sum(len(b.get("input_tensors", [])) for b in manifest["blocks"])
    print(f"符号来源 : {manifest['symbol_source']}")
    print(f"断点/块  : {st['blocks']} 个 block，{st['tensors']} 个张量（含 {n_inputs} 个输入测试点），"
          f"预计输出 {st['bytes'] / 1e6:.2f} MB")
    nm = [t["name"] for b in manifest["blocks"] for t in b["tensors"] if not t.get("materialized", True)]
    if nm:
        print(f"[note] {len(nm)} 个张量的生产节点被优化省略（buffer 不会被写入，验证时会标 SKIP）："
              f"{nm[:4]}{'...' if len(nm) > 4 else ''}")
    print(f"输入张量 : {manifest['input']}")
    print(f"GDB 脚本 : {out_gdb}")
    print(f"清单     : {args.out_manifest}")
    print(f"输出目录 : {dump_dir}")

    bad = [b for b in manifest["blocks"] if not b["breakpoint_ok"]]
    if bad:
        print(f"[warn] {len(bad)} 个 epoch 未找到对应断点符号，已跳过："
              f"{[b['epoch'] for b in bad][:10]}...", file=sys.stderr)

    print("\n下一步：")
    print(f'  "{args.gdb}" -q "{args.elf}" -x "{out_gdb}"')
    print("  (gdb) continue     # 一次完整推理内完成全部 dump")
    print(f'  python verify_blocks.py --manifest "{args.out_manifest}"')
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
