# E11 Add_45 输出异常 — 根因分析（2026-12-08）

## 结论

**E11 的 SRAM 输出 buffer 确实被写入，但写入的不是"算错的结果"，而是根本没做加法：
输出是一个 48 字节模板重复 2048 次的固定模式，与两个输入的数值完全无关。**

不是"写没写"的问题，也不是 FLASH 权重烧录错位的问题；是 **Add_45 这个 epoch 的 NPU 计算/输出环节没有产生有效特征图**。

## 证据链

### 1. 全量逐 block 比对（板端 E0 作为 PC 输入，同源）

- 状态：EXACT 2 / DIFF 41 / SKIP 22，共 6,298,498 字节差异
- E0 `Input_2_out_0`：100.00% EXACT
- E2 `Quantize_7_out_0`：100.00% EXACT
- **首个实质分歧：E11 `Add_45_out_0`，命中率 0.00%，MAE 93 LSB**
- 输入侧、量化侧都正确，问题精确落在 E11 这一层。

### 2. 写入探针：block 前后对比

| 项 | 结果 |
|---|---|
| Start dump vs End dump | 98,304 B 全不同，一致率 0.000% |
| Start 唯一值 | 48（最常见 255=43.75%, 0=34.73%） |
| End 唯一值 | **32**（最常见 128=37.5%, 209=29.23%, 127=12.5%） |

判定：**该地址被 E11 真实覆盖，不是残留**。但 end 只有 32 种值，远低于正常特征图（PC 模拟 Add_45 有约 2003 种浮点值、量化后 118 种），说明写入源错误。

### 3. 输出结构：48 字节模式重复 2048 次

输出 98,304 B = 128 通道 × 768 B。分析显示：

- 相邻偏移 lag=768 一致率 **96.30%**（128 通道几乎完全同构）
- 每个通道的代表值全部是 209（128 个通道代表值唯一数 = 1）
- 模板 = 前 48 B 循环：
  ```
  209, 50, 209, 128, 209, 128, 209, 127, 85, 127, 209, 127, 128, 209, 134, 27,
  128, 128, 128, 209, 128, 190, 128, 128, 209, 50, 209, 128, 209, 128, 209, 127,
  83, 127, 209, 127, 128, 209, 136, 27, 128, 128, 128, 209, 128, 196, 128, 128
  ```
- 模板内仅 11 种值：{27, 50, 83, 85, 127, 128, 134, 136, 190, 196, 209}
- 这是典型的 **未初始化 / 错误搬运的固定模式**，不是任何真实卷积特征。

### 4. 来源排查（均已排除）

| 候选来源 | 结果 |
|---|---|
| 权重 raw (`network_atonbuf.xSPI2.raw`) | 模板前 8/16/32/64 B 均未找到；按 128 步长近似最优 MAE=18.5，非同源 |
| E0 输入 / E2 量化输入 | corr ≈ 0.001 |
| E11 Start（执行前残留） | 无匹配 |
| core dump 中 in1 `0x34270000` | corr = 0.00006（且该地址在 E135 时已被复用） |
| core dump 中 in2 `0x34100000` | corr = 0.00398（同上，E135 时刻非 E11 内容） |
| PC 参考 `pc_ref_cache/epoch011_Add_45_out_0.bin` | corr = -0.0029，逐字节一致 0.002% |

**结论：输出既不是权重、不是输入、不是残留、也不是正确的加法结果。**

### 5. PC 端模拟：正确的 Add_45 应该长什么样

用板端 E0 输入喂 ONNX，把两个输入和输出都提升为 graph output：

| 张量 | shape | min | max | mean | std | 唯一值 |
|---|---|---|---|---|---|---|
| Dequantize_32_out_0 (in1) | (98304,) | -19.26 | 12.46 | -0.297 | 2.29 | 68 |
| Dequantize_44_out_0 (in2) | (98304,) | -30.92 | 35.34 | -0.448 | 3.42 | 88 |
| Add_45_out_0 (out) | (98304,) | -37.72 | 34.58 | -0.745 | 3.91 | 2003 |

- `out == in1 + in2`：**max|err| = 0，精确成立**
- `corr(out, in2) = 0.81238`（更相近）
- `corr(out, in1) = 0.49681`

所以用户问的"输出和两个输入谁更相近"——**正常的 Add_45 输出更像第二个输入（Dequantize_44 / Conv2D_42 分支，幅度更大）**，因为它是主导项。但**板端输出与两者 corr 都 ≈ 0**，连"偏向谁"都谈不上，说明加法根本没执行。

## 补充：E11 的两个输入有没有检查？（13:11 追加）

**直接检查：没有。** 本次 dump 中没有 `probe_add45_in1/in2_*.bin`；清单里 E3–E10 也没有可验证张量，
core dump 是 E135 时刻，两个输入地址（0x34270000 / 0x34100000）已被后续 epoch 复用。因此**无法确认板端这两个输入当时的实际内容**。

**间接检查（已做，见 `_tmp_compare/check_inputs.py`）：**

| 项 | in1 `Dequantize_32` @0x34270000 | in2 `Dequantize_44` @0x34100000 |
|---|---|---|
| PC 理论 float | min -19.26 / max 12.46 / std 2.29 / 68 种值 | min -30.92 / max 35.34 / std 3.42 / 88 种值 |
| 按板端 scale/zp 量化后 | int8, -40..44, 68 种值 | uint8, 0..255, **仅 12 种值**：{0,23,47,70,94,117,141,164,188,211,235,255} |
| core dump 残留（E135，已复用） | 13 种值 128..142，corr 0.061，逐字节一致 0% | 256 种值，corr -0.033，一致 0.118% |

**关键发现：值域完全不重叠（已用 c_info 精确 scale/zp 重算，见下方更正）。**

按 c_info 精确参数 `in1 scale=0.377554864 zp=11`、`in2 scale=0.0235294122 zp=0`、
`out scale=0.607432544 zp=5` 重算：

- PC 理论 out 量化后 int8 值域：`-57 .. 62`（93 种值），全是**小数值**（因为 scale≈0.6）
- 板端 OUT 按 int8 解释：值域 `-128 .. 127`，32 种值，其中 `-128/-125/-122/...` 与 `127/128/209` 等**大量超出 PC 理论值域**
- 两者值集合交集只有 `{-57,-53,-49,-44,27,40}` 6 个值

如果 E11 真的做了 `out = in1 + in2` 且 scale/zp 配置正确，输出 int8 值应集中在 -57..62；
实际却出现 -128 饱和值和 127/209 这类大值，说明**要么加法没执行，要么输出 scale/zp 在 runtime 里被配错**。

**更正说明（13:15）**：此前 13:11 一版用近似 scale=0.3775/0.0235 且未减 zero_point 直接量化，
得出"手工整数域模拟 0.10% 一致"的结论**不成立**。用 c_info 精确参数并按标准公式
`(q-zp)*scale` 反量化相加后再量化，PC 理论值自洽（max|err|=51 是量化舍入累积，均值 2.64，44.77% 逐字节一致），
说明**PC 端量化链路本身没问题**，问题在板端。

**要定论仍需重抓一次带 `--probe-add45` 的 dump**（约 1 分钟上板），才能区分"两个输入本身就错"与"输入对、加法错"。

## 建议下一步

根因在 E11 epoch 内部，优先查这三类（按可能性排序）：

1. **Add_45 节点的配置 / 调度**：检查 `network.c` 中 E11 的 `LL_ATON_Start/End_EpochBlock_11` 与对应 unit 配置，确认 Add 节点是否被错误启用 bypass、输出 buffer 的 stride / channel 排布是否与输入一致。48B × 2048 的重复非常像 stride=0 或地址回归（同一行反复写）。
2. **两个输入 buffer 的实际内容**：本次只抓了 start/end，**没有抓 `probe_add45_in1/in2`**（文件不存在）。要确定是"输入本身就错"还是"加法错"，必须重新生成带 `--probe-add45` 的 GDB 脚本抓一次两个输入地址（0x34270000 / 0x34100000）。core dump 是 E135 时刻，这两个地址已被后续 epoch 复用，**不能用来还原 E11 的输入**。
3. **量化参数**：in1 是 int8 scale 0.3775 zp 11，in2 是 uint8 scale 0.0235 zp 0，out 是 int8 scale 0.6074 zp 5。三者 dtype/scale 都不同，Add 前必须反量化对齐；若 runtime 配置里 scale/zp 读错，会产生饱和到固定值的结果。但当前固定模式与任何单一量化值都不符，可能性低于 1/2。

## 本次运行的命令

```bash
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks.py --top 0
D:/pystudy/pystudy/senior/venv/Scripts/python.exe probe_compare.py --epoch 11
D:/pystudy/pystudy/senior/venv/Scripts/python.exe add45_probe.py
# 以下为针对已有 dump 的临时深度分析（_tmp_compare/deep*.py）
```

## 修正参考模型：改用量化 tflite（14:31 追加）

用户指出 PC 端实际使用的参考模型不是 `.onnx`，而是 modelzoo 的 h5 / 量化 tflite。
已先用 tflite 重做全部比对。

**模型**：
`D:/STM32/stm32ai-modelzoo/object_detection/ssd_mobilenet_v2_fpnlite/ST_pretrainedmodel_public_dataset/coco_2017_80_classes/ssd_mobilenet_v2_fpnlite_100_256/ssd_mobilenet_v2_fpnlite_100_256_int8.tflite`（3,965,168 B）

**方法**：新增 `verify_blocks_tflite.py`。tflite 中间层是原生 int8，与 c_info 的 scale/zp
完全一致，无需像 ONNX 那样手工量化。通过 scale/zp+shape 指纹把 c_info 张量名映射到 tflite
index（tflite 用 Keras 原名）。关键映射：
`Add_45_out_0` → idx276 `model_1/block_2_add/add`（scale 0.607432544 zp 5，完全吻合）。

**结果（全量 53 block）**：
| 层 | tflite 原生参考 vs 板端 dump |
|---|---|
| E0 `Input_2_out_0` | 100.00% EXACT |
| E2 `Quantize_7_out_0` | 100.00% EXACT |
| E11 `Add_45_out_0` | **0.00%，首个分歧** |

状态：EXACT 2 / DIFF 26 / NO_REF 15 / SKIP 22。报告在 `report_tflite/`。

**结论：换成 tflite 后结论完全不变**，排除了"此前 ONNX 浮点参考+手工量化导致误判"的可能。
tflite 原生值：in1 idx272 int8 [-40,46]/65 种值，in2 idx275 int8 [-49,72]/88 种值，
out idx276 int8 [-54,62]/94 种值；板端输出却是 [-128,127]/32 种值，
含 tflite 输出里根本不存在的 -128/-125/127 等，board∩tflite_out 值集合仅 5 个交集，corr≈0.07。

新证据强化"固定模式搬运"判断：板端输出既不像 in1、也不像 in2、更不像正确的 out。

## Add_45 输入一致性验证（16:45 追加）

**用户要求验证"Add_45 的输入 PC 和端侧是否一致"。**

### 直接结论：现有 dump 无法回答，缺板端输入快照

`dumps/` 里只有 E11 的**输出**（`epoch011_Add_45_out_0.bin`）和 start 探针（抓的是输出地址
`0x342E0000`，不是输入地址）。两个输入地址 `0x34270000` / `0x34100000` 的快照**从未抓过**。

### 但用一个更强的验证路径锁定了 PC 侧完全自洽

查 `network.c:3730-3771`，Add_45 实际是 **ARITH_AFFINE** 仿射算子（不是简单加法）：
`A_scalar=20367, B_scalar=29785, C_scalar=-18655, C_shift=4, shift_o=15`。

用 tflite 的两个输入（idx272 / idx275）按这组参数复现（`_tmp_compare/affine_check.py`）：

| 比对 | 结果 |
|---|---|
| 仿射复现 vs tflite 原生输出 | **max\|err\|=0，100.00% 逐字节一致** |
| 仿射复现 vs 板端输出 | 0.000%，corr=0.074 |

**意义**：PC 侧的输入、算子参数、量化链路三者完全对得上，能精确算出正确输出。
所以问题 100% 在**板端**：要么两个输入没正确送到 Add 单元，要么 ARITH_AFFINE 的配置运行时出错。
这比"只比对相关性"强得多——是精确的数值复现。

### 第二输入链路的重要澄清

板端 Add_45 的 port 1 **不是直接从内存读** `0x34100000`，而是来自另一个算术单元
`Conv2D_42_off_bias_78`（ARITH_ACC_V2 0）的输出，经 switch 直连进 Add。
`0x34100000` 存的是 off_bias **之前**的 144ch `Conv2D_42_zero_off_out_73`；
tflite 的 idx275 是 off_bias **之后**的 24ch。因此抓 `0x34100000` 得到的是上游，
与 tflite idx275 并非逐字节同一份，需按 off_bias 参数换算后再比。

### 验证工具（已就绪）

- `probe_add45_inputs.gdb`：只装 2 个断点（Start/End E11），抓两个输入 + 输出，比重跑 53 块快得多。
  CubeIDE Debugger Console: `source D:/.../probe_add45_inputs.gdb` 然后 `continue`。
- `compare_add45_inputs.py`：重抓后运行，直接给出 PC(tflite) vs 板端输入的逐字节一致率/corr/MAE。
- 实测当前状态：缺两个输入 dump，板端输出 vs PC 理论输出 一致 0.000%，corr=+0.07447，MAE=92.82。

## 断点冲突排查 + 板端输入抓取结果（17:12 重大修正）

### 用户问题："elf 文件里是不是不应该有其他断点"

**概念澄清**：断点不存在 ELF 文件里。ELF 只是带符号的可执行文件。断点存在于两处：
1. GDB 调试会话的运行时状态
2. CubeIDE 工作空间 Breakpoints 视图的持久化配置

**但用户的怀疑方向是对的** —— 确实存在断点冲突：
- `block_dump.gdb` 装了 53 个断点，其中 **line 99 `break LL_ATON_End_EpochBlock_11`**、
  **line 840 `break LL_ATON_Start_EpochBlock_11`**，与新探针脚本完全同址。
- GDB 同一地址只能命中先安装的那个断点的 commands，后装的探针 dump 永远不会执行。
- 若当前会话先 source 过 block_dump.gdb 再 source 探针脚本，就会"没配合好"。

**已修复**：`probe_add45_inputs.gdb` 开头加了 `delete breakpoints`，source 时自动清空
会话里所有旧断点（包括 CubeIDE Breakpoints 视图里手动加的）。抓完后如需恢复，重新加即可。

### 板端输入 dump 终于抓到（17:12），结果推翻此前判断

三个文件均已生成：in1 32768B、in2 589824B、out 98304B。

**关键发现：板端 in1 本身就是固定模式垃圾数据，不是有效的 Conv2D 输出。**

| 项 | PC(tflite) | 板端 dump |
|---|---|---|
| in1 `Conv2D_30_off_bias_out_52` | 98304B，65 种值，range[-40,46] | **32768B，仅 10 种值** {127,128,150,166,173,188,189,240,241,242}，lag48 一致率 **99.5%** |
| in2 `Conv2D_42_zero_off_out_73` | 24ch 有效 | 589824B，111 种值，lag48 仅 37% |
| out `Add_45_out_0` | 98304B，94 种值，range[-54,62] | 98304B，33 种值，lag48 **99.1%** |

- in1 首 48B 模板：`127,166,127,128,127,188,127,127,...127,128,242,128,...`
- out 首 48B 模板：`209,50,209,128,209,128,209,127,85,127,...`
- 两者在相同位置有同构的"骨架"（127↔209、166↔50 等），但 out 混入了 in2 的值，
  所以 `in1→out` 不是单值映射（127 对应 {54,61,68,72,73,83,85,127,209} 九种值）。

**in1 vs PC 理论：一致 0.000%，corr=-0.043，MAE=119.73。**

### 结论修正

此前基于"无板端输入快照"的推断是「输入正确、Add 没算对」。现在有了直接证据：
- **板端 in1（`0x34270000`）在 E11 开始时就是固定模式数据**，与 PC 理论输入完全不相关。
- 因此 out 的固定模式是"垃圾输入 + 仿射运算"的自然结果，不是加法单元凭空产生的。
- **首个分歧 E11 只是"第一个有可验证张量的观测点"，真正的问题在更上游**
  （Conv2D_30 或 E3–E8 之间，这段在 manifest 里全部是 NO_REF/SKIP，从未被验证过）。

### 两点必须说明的限制

1. **in1 只抓了 32768B**：旧脚本地址范围写成 `0x34270000`–`0x34278000`（=32768B），
   而 in1 实际 98304B（应为 `0x34288000` 结尾）。已修正脚本，需重抓拿完整 98304B。
2. **`0x34270000` 是 npuRAM4 共享内存池基址**，network.c 里被 30+ 个张量复用
   （Conv2D_30、Dequantize_32、Add_72、Conv2D_33 等）。需确认 `Start_EpochBlock_11`
   时刻它确实装着 Conv2D_30_off_bias_out_52，而非被复用的其他张量。

## 工具链改造：E11 输入纳入常规测试点（17:28）

用户要求"没必要单独设置脚本，把 E11 之前的输入部分也作为需要测试的测试点，完成 gdb 和 py 脚本"。

**已完成的改造**：
1. `gen_block_gdb.py` 新增 `--inputs-epoch N`（可多次指定）：把 c_info 中 `epochs.end==N`
   的非参数激活 buffer 作为常规输入测试点纳入 manifest，带 `"role": "input"`，
   文件名 `epochNNN_in_<name>.bin`。默认 `--inputs-epoch 11`。
2. GDB 脚本在 `LL_ATON_Start_EpochBlock_N` 断点 dump 输入测试点（block 执行前，
   输入就绪且未被内存池复用覆盖）。**Start 侧与写入探针合并到同一断点**，
   彻底避免 GDB 同址只命中一个的坑。E11 的两个输入地址范围用 c_info 精确值：
   - in1 `Conv2D_30_off_bias_out_52` 0x34270000–0x34288000 (98304B, int8)
   - in2 `Conv2D_42_zero_off_out_73` 0x34100000–0x34190000 (589824B, uint8)
3. `verify_blocks.py` / `verify_blocks_tflite.py` 把输入测试点与输出一起比对。
   tflite 版新增 U8(zp=0)↔int8(zp=-128) 的 +128 偏移支持（判据：scale 相同），
   in2 成功映射到 tflite idx273。
4. 删除独立脚本 `probe_add45_inputs.gdb` 和 `compare_add45_inputs.py`（功能已并入主流程）。
5. README_zh.md 新增「E11 输入作为常规测试点」章节；四个 bat 已重新生成。

**实测**：全量 53 block / 67 张量（含 2 输入测试点），两版验证脚本均正常，
状态 EXACT2/DIFF27/NO_REF15/SIZE_MISMATCH1/SKIP22（tflite 版）。
当前 in1 dump 是旧文件仅 32768B → 正确标 SIZE_MISMATCH；重抓后应为 98304B。

**重抓流程（一次全抓，无需单独脚本）**：
```
python gen_block_gdb.py --core-at 135 --probe-epoch 11 --inputs-epoch 11 --emit-runner
# CubeIDE Debugger Console: source block_dump.gdb ; continue
python verify_blocks_tflite.py --top 0
```

**已知映射歧义**：in2(144ch) 在 tflite 中 idx273(expand_relu)/idx274(depthwise_relu)
的 scale/zp/shape 完全相同，指纹取靠前的 idx273，两者差一个 depthwise 卷积，
不影响"板端输入是否为垃圾"的结论。

**附：文件恢复事件** — 17:20 左右 block_verify 根目录所有脚本文件被外部进程删除
（非本会话操作），已从 WorkBuddy file-history（session 75c07f7d…）的 trackedFileBackups
恢复 21 个文件（含全部修改），验证脚本可正常导入运行。恢复脚本在 `_tmp_compare/restore_files.py`。

## 布局假设证伪 + 摘要判定修复 + E17 输入测试点（17:39）

### 用户假设："E11 验证通过了，是不是布局问题——数据本身没问题、验证方法有问题"

**先纠正前提**：E11 **没有通过**。报告里"首个实质分歧 epoch 17"是摘要逻辑的 bug，
不是 E11 通过。`report_tflite/report.md` 明细表明确写着
`| 11 | Add_45_out_0 | int8 | 98304 | asis[HWC] | 98304 | 0.00% | 92.824 | 190 | DIFF |`。

**bug 根因**：`verify_blocks.py:summarize()` 用 block 的汇总 status 找首个 DIFF，
而汇总 status 取 `STATUS_ORDER` 最大值（`SIZE_MISMATCH`=3 > `DIFF`=2）。
E11 同时有 `Add_45_out_0` DIFF 和旧输入 dump 的 SIZE_MISMATCH →
E11 汇总成 SIZE_MISMATCH → 被 `first_bad` 跳过 → 错误后移到 E17。
**已修复**：改为按"该 block 是否存在 DIFF 张量"（`x["bad"]`）判定。
重跑后正确输出 `首个实质分歧: epoch 11 (Add_45_out_0, Conv2D_42_zero_off_out_73) 命中率 0.00%`。

### 布局假设的决定性证伪：字节直方图

纯布局重排（CHW↔HWC、分块 C16HW16 等）只是**置换**，字节多重集必须完全一致。
对 tflite 原生正确的 Add_45 输出与板端 dump 做直方图：

| 项 | 板端 dump | tflite 正确输出 |
|---|---|---|
| 元素数 | 98,304 | 98,304 |
| 唯一值数 | **33** | **94** |
| 值域 | **-128 .. 127** | **-54 .. 62** |
| `-128` 占比 | **37.5%**（36,864 个） | 0（不存在该值） |
| `127` 占比 | **12.5%**（12,288 个） | 0（不存在该值） |
| 直方图 L1 距离 | **196,494**（板端 vs tflite；若为纯布局问题应为 0） |

板端存在 tflite 输出里根本不存在的大量饱和值 -128/127，且 50% 的字节集中在这两个值。
**任何布局变换都无法把 [-54,62] 的 94 种值变成含 37.5% -128 的 33 种值** →
不是布局问题，是数据本身错误。此前 lag=768 一致率 96.3% / 48B 固定模板重复也指向同一结论。

### E17 输入纳入常规测试点

`gen_block_gdb.py` 的 `--inputs-epoch` 默认值改为 `[11, 17]`（显式指定会覆盖默认，
argparse append + 非空 default 的叠加陷阱已用 `default=None` + 手动赋值规避）。
E17 两个输入（Add_72 的输入）已纳入 manifest / GDB / 两个验证脚本：

| 输入 | 地址 | 大小 | tflite idx |
|---|---|---|---|
| `Conv2D_57_off_bias_out_106` | 0x34340000–0x34348000 | 32768B int8 | 280 `block_3_project_BN` |
| `Conv2D_69_zero_off_out_127` | 0x34310000–0x34340000 | 196608B uint8 | 281 `block_4_expand_relu` |

`LL_ATON_Start_EpochBlock_17` 只有一处断点，含两个输入 dump；与 End 侧无同址冲突。
全量验证：53 block / 69 张量（4 个输入测试点），tflite 映射 54/69；
E17 两输入当前标 MISSING（尚未上板重抓），重抓 `source block_dump.gdb ; continue` 后
即可在报告里看到 PC vs 板端的逐字节比对。

### 重新抓取命令

```
python gen_block_gdb.py --core-at 135 --probe-epoch 11 --emit-runner
# CubeIDE Debugger Console: source D:/.../block_dump.gdb ; continue
python verify_blocks_tflite.py --top 0
