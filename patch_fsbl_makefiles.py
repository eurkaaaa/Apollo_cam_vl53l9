# -*- coding: utf-8 -*-
"""Re-add the 14 missing compile rules to FSBL Debug subdir.mk + objects.list."""
import re, io, os

DEBUG = r"D:/STM32/STM32CubeIDE/Apollo_2/STM32CubeIDE/FSBL/Debug"
ROOT  = "D:/STM32/STM32CubeIDE/Apollo_2"

HAL = ["stm32n6xx_hal.c","stm32n6xx_hal_cortex.c","stm32n6xx_hal_dma_ex.c",
       "stm32n6xx_hal_exti.c","stm32n6xx_hal_i2c.c","stm32n6xx_hal_i2c_ex.c",
       "stm32n6xx_hal_spi_ex.c","stm32n6xx_hal_uart.c","stm32n6xx_hal_xspi.c"]
# (srcfile, subdir-under-ExtMem_Manager)
EXT = [("stm32_extmem.c",""),("stm32_sal_xspi.c","sal"),
       ("stm32_sfdp_data.c","nor_sfdp"),("stm32_sfdp_driver.c","nor_sfdp"),
       ("stm32_user_driver.c","user")]

def load(p):
    with io.open(p,"r",encoding="utf-8",newline="") as f: return f.read()

def save(p,s):
    with io.open(p,"w",encoding="utf-8",newline="") as f: f.write(s)

def get_cmd_template(text):
    m = re.search(r"\n(\tarm-none-eabi-gcc \"\$<\" [^\n]+)", text)
    return m.group(1)

def patch_subdir(path, entries, mk):
    """entries: list of (src_abs_path, obj_rel_path, obj_basename)"""
    text = load(path)
    cmd = get_cmd_template(text)
    # 1) C_SRCS / OBJS / C_DEPS blocks: append before closing entry (last line ending with '\')
    blocks = {"C_SRCS":[],"OBJS":[],"C_DEPS":[]}
    for name in blocks:
        m = re.search(name + r" \+= \\\n((?:.*\\\n)*.*(?=\n\n))", text)
        blocks[name] = m
    # C_SRCS
    m = re.search(r"(C_SRCS \+= \\\n(?:.*\\\n)*[^\n]*?)(\n\n)", text)
    add_src = "".join("%s \\\n" % e[0] for e in entries)
    text = text[:m.end(1)-2] + add_src + text[m.end(1)-2:]
    # careful: above slicing may be fragile; use simpler approach below
    return text

def patch(path, entries):
    """entries: list of (src_abs, obj_rel, base)"""
    text = load(path)
    cmd = get_cmd_template(text)
    lines = text.split("\n")

    def append_to_list(marker, new_lines):
        # find "marker +=\" then walk until a line not ending with backslash
        i = next(k for k,l in enumerate(lines) if l.startswith(marker))
        j = i
        while lines[j].rstrip().endswith("\\"):
            j += 1
        # insert after last element line (index j holds closing elem)
        for nl in new_lines:
            lines.insert(j, nl)
            j += 1
        # the previous last element line already ends with '\', ours: last new line no backslash
        return j

    srcs = ["%s \\" % e[0] for e in entries]
    objs = ["./%s \\" % e[1] for e in entries]
    deps = ["./%s \\" % e[1][:-2] + ".d \\" for e in entries]
    # fix: build deps properly
    deps = ["./%s \\" % (e[1][:-2] + ".d") for e in entries]
    append_to_list("C_SRCS +=", srcs)
    append_to_list("OBJS +=", objs)
    if any(l.startswith("C_DEPS +=") for l in lines):
        append_to_list("C_DEPS +=", deps)
    # compile rules: insert before the clean section
    clean_idx = next(k for k,l in enumerate(lines) if l.startswith("clean:"))
    rules = []
    for (src, obj, base) in entries:
        rules.append("%s: %s %s" % (obj, src, os.path.basename(path)))
        rules.append(cmd)
    lines[clean_idx:clean_idx] = rules
    save(path, "\n".join(lines))
    print("patched", path, "adding", len(entries))

def patch_objects_list(path, add_objs):
    text = load(path)
    lines = text.rstrip("\n").split("\n")
    for o in add_objs:
        entry = '"./%s"' % o
        if entry in lines: continue
        lines.append(entry)
    lines.sort()   # objects.list order is irrelevant for static link; keep tidy
    save(path, "\n".join(lines) + "\n")
    print("patched", path, "total", len(lines))

# ---- Drivers subdir.mk
drv_path = os.path.join(DEBUG,"Drivers/STM32N6xx_HAL_Driver/subdir.mk")
drv_entries = [(ROOT+"/Drivers/STM32N6xx_HAL_Driver/Src/"+c,
                "Drivers/STM32N6xx_HAL_Driver/"+c[:-2]+".o", c[:-2]) for c in HAL]
patch(drv_path, drv_entries)

# ---- ExtMem subdir.mk
ext_path = os.path.join(DEBUG,"Middlewares/STM32_ExtMem_Manager/subdir.mk")
ext_entries = []
for (c, sub) in EXT:
    src = ROOT+"/Middlewares/ST/STM32_ExtMem_Manager/"+(sub+"/"+c if sub else c)
    obj = "Middlewares/STM32_ExtMem_Manager/"+c[:-2]+".o"
    ext_entries.append((src, obj, c[:-2]))
patch(ext_path, ext_entries)

# ---- objects.list
ol_path = os.path.join(DEBUG,"objects.list")
add = [e[1] for e in drv_entries] + [e[1] for e in ext_entries]
patch_objects_list(ol_path, add)
