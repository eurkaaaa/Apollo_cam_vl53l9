# 逐个 block(epoch) 验证工具链

把板端 NPU 的执行链拆成 53 个可观测点，逐点比对「理论输出」与「实际输出」，用逐字节差异量
定位第一个出错的 block。

> **参考模型修正（2026-12-08）**：PC 端实际使用的是量化 tflite（或 h5），
> 不是 `.onnx`。新增 `verify_blocks_tflite.py`，直接用 modelzoo 的
> `ssd_mobilenet_v2_fpnlite_100_256_int8.tflite` 做参考：其中间层本身就是 int8，
> 与板端 c_info 的 scale/zp 精确对应，无需手工量化，消除了参考侧实现差异。
> 两套参考的结论一致：**E0/E2 EXACT，E11 Add_45 首个分歧 0%**。
> 依赖：`pip install ai-edge-litert`（当前 venv 已装）。


```
┌─ gen_block_gdb.py ─────────────┐      ┌─ block_dump.gdb ──────────────┐
│ ELF 符号 + network.c + c_info  │ ───► │ 53 个断点，每个 epoch 出口    │
│ + ONNX 四方交叉核对             │      │ 把全部输出张量 dump 成 bin    │
└────────────────────────────────┘      └───────────────┬───────────────┘
                                                        │ 上板跑一次推理
                                                        ▼
┌─ verify_blocks.py ─────────────────────────────────────────────────────┐
│ 输入 bin → ONNX Runtime 参考推理 → 每层理论输出 L_p                    │
│ 板端 bin → 反量化/布局对齐 → 实际输出 R_p                              │
│              逐字节比较 → 差异字节数 / 命中率 / MAE / 布局 / 判定        │
└────────────────────────────────────────────────────────────────────────┘
```

## 1. 为什么能"逐个 block"

X-CUBE-AI 生成的 `network.c` 在每个 epoch 结束时都会调用一个回调：

```c
static void LL_ATON_End_EpochBlock_11(const void *epoch_block)
{
  /* 这个 epoch 的所有 unit 已执行完，输出已落到 buffer，且尚未被下一 epoch 复用覆盖 */
  ...
}
```

所以**不需要改固件**，只要在这个回调入口下断点，此刻的内存就是该 block 的输出。脚本对
53 个命中点各挂一组 `dump binary memory`，命中即导出、随即 `continue`，整个过程在一次完整
推理内完成。

两点约束必须遵守：

1. **必须一次推理内抓完**。中间层 buffer 内存池是复用的（例如 `Add_45` 与输入同址
   `0x342E0000`），推理结束后再读，拿到的是被后面 epoch 覆盖过的内容。
2. **断点必须在 epoch 出口，不能在入口**。入口处本 epoch 还没算，拿到的是上一轮残留。
   例外：SW 算子（Resize / Softmax / DequantizeLinear）的计算代码直接写在
   `LL_ATON_End_EpochBlock_N` 函数体内部，函数入口仍是旧 buffer；这类 block 由
   `gen_block_gdb.py` 自动识别（`parse_sw_compute_epochs()`），把 dump 延后到下一 epoch
   的 Start 回调（无 Start 回调时退到下一 End 入口），并在 manifest 里标记
   `dump_deferred` / `dump_reason`。当前受影响 epoch：59、68、129、132、133。

## 2. 三个脚本

### 2.1 `gen_block_gdb.py` —— 生成 GDB 脚本 + 清单

```bash
# 全部 53 个 block（默认）
python gen_block_gdb.py

# 只抓关心的块
python gen_block_gdb.py --epochs 0,2,11,132,133,134,135

# 连 ATON 插入的临时张量一起抓（体积更大）
python gen_block_gdb.py --include-unverifiable
```

它做四件事：

| 来源 | 取什么 | 用途 |
|---|---|---|
| ELF 符号表 | `LL_ATON_End_EpochBlock_1..135` 是否存在 | 确认断点真的能下，避免拼错符号名 |
| `network.c` buff_info | `addr_base + offset_start`、大小、`chpos`、batch | 每个张量的物理地址与布局 |
| `network_c_info.json` | `format`/`shape`/`size_bytes`/`intq`/`epochs` | 类型、量化参数、候选 epoch |
| `network.c` 调度注释 | `/* scheduling epoch=N */` + `/* node=Conv2D_9 */` | 张量**真正被写入**的 epoch |
| optimized ONNX | 张量名、语义 shape | 可验证性筛选 + 参考推理取值点 |

产物：

- `block_dump.gdb`：纯 GDB 命令脚本（不用 `source *.py`，避免 Python 与 GDB 版本耦合）
- `blocks_manifest.json`：`epoch → 张量 → (文件, 地址, 字节数, dtype, shape, layout, scale/zp)`
- 顺带把 `dumps/` 目录建好（GDB 的 `dump` 不会自动建目录）

### 2.2 `block_dump.gdb` —— 板上抓取

```bash
arm-none-eabi-gdb -q <Apollo_2_Appli.elf> -x block_dump.gdb
(gdb) continue          # 开始跑，每个断点自动 dump 并继续
```

批处理（跑完自动退出）：

```bash
arm-none-eabi-gdb -batch -q <elf> -x block_dump.gdb -ex continue
```

脚本里每个块长这样，`printf` 打 `BV|...` 标记便于事后核对抓取顺序：

```gdb
break LL_ATON_End_EpochBlock_11
commands
  silent
  printf "BV|start|11\n"
  dump binary memory .../dumps/epoch011_Add_45_out_0.bin 0x342E0000 0x342F8000
  continue
end
```

`dump binary memory` 导出的就是该地址区间的原始镜像，等价于对这一小段内存做 core dump；
需要整机快照时用 `--core-at 135` 额外生成一份 `gcore`。

### 2.3 `verify_blocks.py` —— 逐字节验证

```bash
python verify_blocks.py                       # 用清单里的 dump_dir + 默认 ONNX
python verify_blocks.py --top 0               # 打印全部行
python verify_blocks.py --input-bin feed.bin  # 指定喂给板端的输入，并核对板端是否真收到了它
python verify_blocks.py --selftest            # 不上板自测：用参考值伪造 dump，应全部 EXACT
python verify_blocks.py --model g.json        # 只有 Netron 结构时：做结构/形状核对
python verify_blocks.py --export-graph g.json # 把 ONNX 导出成 Netron 风格结构 JSON
```

输出 `report/report.md`、`report.json`、`report.csv`，控制台同时打印关键表。

## 3. 验证脚本的正确性要点（踩过的坑）

**(1) 板端 int8 缓冲对应的 ONNX 张量常常是 float32。**
本项目 66 个可验证张量里有 58 个是这种情况：c_info 说 `STAI_FORMAT_S8`，ONNX 同名张量却是
`float32` —— 因为 c_info 用的是 QDQ 图上「QuantizeLinear 之后、DequantizeLinear 之前」的
存储值，而 ONNX 张量名指的是它前面的浮点值。所以比较前必须重新量化：

```
q = clip(round(L_p / scale) + zero_point, -128, 127)
```

不量化直接比，所有 int8 层都会"100% 不一致"，这是最容易得出的假结论。

**(2) 布局不能猜，要枚举。** 板端可能是 `NHWC`、`NCHW` 或 `C8HW8 / C16HW16` 通道分块
（c_info 的 `batch` 字段就是块因子）。脚本对每个张量把所有候选排布都算一遍，取逐字节
命中率最高的，并在报告里写明用了哪种；命中所需布局与清单推测不同时会在备注里指出。

**(3) `epochs.start` 不等于"被写入的 epoch"。** 它是缓冲区生命期起点。最典型的反例是
`Identity_1_out_0`（anchors 输出）：c_info 说 epoch 1，但生成代码里这个 DMA 被优化掉了：

```
/* node=Identity_1 satisfies input and output adjacency (DMA->DMA) and can be omitted */
```

此时输出 buffer 永远不会被写。所以脚本用 `/* scheduling epoch=N */` + `node=...` 注释恢复
真正的执行 epoch，并把这类"写操作被省略"的张量标成 `materialized:false`，验证时判 `SKIP`
并附上说明——否则会被误判成"epoch 1 已经烂了"，把排查方向带歪。

**(4) D-Cache。** 断点处用调试器读内存，读到的是物理内存；若某块数据刚被 CPU 写还在
D-Cache 里没回写，dump 就是旧值。本项目 HyperRAM（`0x90000000`，激活/scores）被 MPU 配成
non-cacheable，SRAM 池多数由 NPU/DMA 直接写，通常没问题。若怀疑有 cache 影响，在固件里加
一个只用于调试的函数，并把 `--flush-cmd` 指过去：

```c
/* app_x-cube-ai.c，仅调试期使用 */
__attribute__((noinline, used)) void bv_flush_cache(void) { SCB_CleanDCache(); }
```

```bash
python gen_block_gdb.py --flush-cmd "call (void)bv_flush_cache()"
```

**(5) fxp16 不可比。** `STAI_FORMAT_Q` 是 ST 私有的打包定点临时缓冲（元素数 ≠ 字节数），
布局不公开，脚本一律标 `SKIP`，不参与数值判定。

## 4. 判读

| 状态 | 含义 | 下一步 |
|---|---|---|
| `EXACT` | 逐字节完全一致 | 该 block 及之前都正常 |
| `NEAR` | 只有 ±1~2 LSB 舍入差 | 正常，属于不同实现/顺序的舍入 |
| `DIFF` | 有实质差异 | **根因候选**：看它是第一个 DIFF 的 epoch |
| `SKIP` | fxp16 / 写操作被省略 | 换用同 epoch 的其他张量看 |
| `MISSING` | 没有 dump 文件 | 断点没命中，检查是否一次推理跑完 |
| `NO_REF` | ONNX 里没有同名张量 | 结构 JSON 模式下的正常结果 |

报告头部的「首个实质分歧」直接指出第一个 DIFF 的 epoch；因为是 GLOBAL 对比（PC 完整推理
从板端输入出发），该 epoch 之前的层已经全部对上，误差只可能产生在这一块或它的直接输入。
再结合备注里的诊断（相关系数、仿射拟合斜率/截距、单一字节占比）可以区分三类问题：

- `corr ≈ 0`：数值完全不是同一张特征图 → 地址错、算子没执行、或者 buffer 被别的模块写过
- `斜率 ≈ 2` / `截距 ≈ ±128`：scale 或 zero_point 用错（反量化、量化点位的经典 bug）
- 单一字节占比 > 25%：填充/未初始化 → 该 buffer 根本没被写，或只写了一部分

## 5. 已验证

- 生成器：ELF 中 135 个 `End_EpochBlock` / 128 个 `Start_EpochBlock` 符号全部解析成功；
  53 个 block、65 个张量、8.65 MB，断点在真实 `Apollo_2_Appli.elf` 上 53/53 设置成功。
- 验证器自测（`--selftest`，用参考值伪造 dump）：43 个可比张量全部 `EXACT`，包括
  2.2 MB 的 float32 `scores` 与 `boxes`，说明量化/布局/逐字节比较链路正确。
- 真实板端 dump（`Tools/epoch_validation/board_dumps/run_all`）跑通：输入 `EXACT`、
  `Quantize_7` `EXACT`，从 **epoch 11 `Add_45_out_0`** 开始 `DIFF`（命中率 0.00%、
  MAE 93 LSB），与早前独立分析结论一致。

## 6. 常用命令

### 一键脚本（Windows，推荐）

同目录四个 bat，均已用真实 ELF / venv 验证：

| 脚本 | 作用 |
|---|---|
| `run_blocks.bat` | 探测 61234 端口：有 gdbserver 就连上自动抓；没有则提示两种手工方式 |
| `run_server.bat` | 启动 ST-LINK gdbserver（监听 61234，与 CubeIDE launch 一致） |
| `verify_runner.bat` | 用 `D:\pystudy\pystudy\senior\venv\Scripts\python.exe` 跑分析，固定带 onnxruntime |
| `probe_runner.bat` | 写入探针分析：判断某 epoch 的 SRAM buffer 是否被真实写入 |

注意：探针只在 Start 侧单独装断点，**End 侧复用常规 dump**（`epochNNN_<tensor>.bin`）。
原因：`End_EpochBlock_N` 常规断点已存在，若探针再装一个同址断点，GDB 只命中其中一个，
另一个的 commands 永不执行，会导致 `probe_*_end.bin` 缺失。`probe_compare.py` 在缺少
`probe_*_end.bin` 时会自动回退用常规 dump（同一断点同一时刻抓取，内容等价）。

典型流程：
1. （模型/固件变了才需要）`D:\pystudy\pystudy\senior\venv\Scripts\python.exe gen_block_gdb.py --core-at 135 --probe-epoch 11 --emit-runner`（默认含 E11/E17 输入测试点）
2. **要么** 在 CubeIDE 已暂停的 Debugger Console 里：
   `source D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/block_dump.gdb` 然后 `continue`
   **要么** 双击 `run_server.bat`，再双击 `run_blocks.bat`
3. 双击 `verify_runner.bat` → 看 `report/report.md` 的「首个实质分歧」

### E4–E8 / E11 / E17 输入作为常规测试点（--inputs-epoch）

`--inputs-epoch N` 把该 epoch 的输入 buffer（c_info 中 `epochs.end==N` 的非参数激活）
作为**常规测试点**纳入，不再需要单独的探针脚本。**不指定时默认 E11 + E17 两处 Add 的输入**；
为追查 E11 首个分歧的上游，已把从网络最前端到 `block_1_depthwise_relu` 的整条链
**E4/E5/E6/E7/E8** 全部加入。显式指定时用
`--inputs-epoch 4 --inputs-epoch 5 --inputs-epoch 6 --inputs-epoch 7 --inputs-epoch 8 --inputs-epoch 11 --inputs-epoch 17`
（会覆盖默认，共 9 个测试点）：

| epoch | 输入 buffer（= 上一卷积的输出） | 地址范围 | 大小/类型 | tflite idx / 语义 |
|---:|---|---|---|---|---|
| 4 | `Conv2D_14_zero_off_out_10` | 0x3421AA40–0x3429AA40 | 524288B uint8 | 266 `Conv1_relu`（第一层卷积 3→32） |
| 5 | `Conv2D_18_zero_off_out_19` | 0x34100000–0x34180000 | 524288B uint8 | 267 `expanded_conv_depthwise_relu` |
| 6 | `Conv2D_18_off_bias_out_25` | 0x342E0000–0x34320000 | 262144B int8 | 268 `expanded_conv_project` |
| 7 | `Conv2D_26_zero_off_out_37` | 0x90000000–0x90180000 | 1572864B uint8 | 269 `block_1_expand_relu`（HyperRAM） |
| 8 | `Conv2D_30_zero_off_out_46` | 0x342E0000–0x34340000 | 393216B uint8 | 271 `block_1_depthwise_relu` |
| 11 | `Conv2D_30_off_bias_out_52` | 0x34270000–0x34288000 | 98304B int8 | 272 |
| 11 | `Conv2D_42_zero_off_out_73` | 0x34100000–0x34190000 | 589824B uint8 | 273 |
| 17 | `Conv2D_57_off_bias_out_106` | 0x34340000–0x34348000 | 32768B int8 | 280 |
| 17 | `Conv2D_69_zero_off_out_127` | 0x34310000–0x34340000 | 196608B uint8 | 281 |

> **E4–E8 上游链说明（2026-12-08 追加）**：`Conv2D_30_zero_off_out_46`（idx271
> `block_1_depthwise_relu`）在 E11 抓取中 DIFF（命中 13.87%、MAE 140），说明分歧
> 已向上游推进到 **depthwise 卷积（`Conv2D_26`）或其更上游**。为定位「第一个真正
> 出错的层」，把它的整条上游链全部纳入验证，从网络最前端逐层比对：
>
> ```
> idx265 Quantize_7_out_0 (已验证 EXACT)
>    ↓ 第一层卷积 Conv2D_14
> idx266 Conv1_relu            = Conv2D_14_zero_off_out_10 (E4 输入测试点)
>    ↓ depthwise Conv2D_18
> idx267 expanded_conv_depthwise = Conv2D_18_zero_off_out_19 (E5)
>    ↓ project Conv2D_18
> idx268 expanded_conv_project = Conv2D_18_off_bias_out_25 (E6)
>    ↓ expand Conv2D_21
> idx269 block_1_expand_relu   = Conv2D_26_zero_off_out_37 (E7, HyperRAM)
>    ↓ depthwise Conv2D_26
> idx271 block_1_depthwise_relu = Conv2D_30_zero_off_out_46 (E8, 当前 DIFF)
> ```
>
> 逐层看第一个 status 从 EXACT 变 DIFF 的测试点，就是真正的根因层。
>
> **映射碰撞修复**：idx266 `Conv1_relu` 与 idx267 `expanded_conv_depthwise_relu`
> 都是 `[1,128,128,32]`、U8 zp=0、scale=0.02352941（relu6 输出统一 clip 到 [0,6] 所致），
> 仅靠量化指纹无法区分。已在 `verify_blocks_tflite.py` 加 `NAME_OVERRIDE` 显式映射表
> 解决（`Conv2D_14_zero_off_out_10→266`、`Conv2D_18_zero_off_out_19→267` 等）。

要点：

- 输入测试点在 `LL_ATON_Start_EpochBlock_N` 断点 dump（执行前、输入就绪且未被内存池复用覆盖），
  输出仍在 `End_EpochBlock_N`。Start 侧与写入探针合并到同一个断点，避免 GDB 同址只命中一个。
- 清单里输入测试点带 `"role": "input"`，文件名 `epochNNN_in_<name>.bin`。
- `verify_blocks.py` / `verify_blocks_tflite.py` 会把输入测试点和输出一起比对，
  在报告里同样给出逐字节一致率/corr/MAE。tflite 版自动处理
  U8(zp=0) ↔ int8(zp=-128) 的 +128 偏移（判据：scale 相同）。
- 已知映射歧义：in2（144ch）在 tflite 里 idx273(expand_relu)/idx274(depthwise_relu)
  scale/zp/shape 完全相同，指纹会取靠前的 idx273；两者差一个 depthwise 卷积，
  不影响"板端输入是否为垃圾"的判断。

### 命令行等价写法

```bash
# 1. 生成（带 core dump + E11 写入探针 + E4–E8/E11/E17 输入测试点 + 四个 bat）
D:/pystudy/pystudy/senior/venv/Scripts/python.exe gen_block_gdb.py --core-at 135 --probe-epoch 11 --inputs-epoch 4 --inputs-epoch 5 --inputs-epoch 6 --inputs-epoch 7 --inputs-epoch 8 --inputs-epoch 11 --inputs-epoch 17 --emit-runner
# --inputs-epoch 显式指定会覆盖默认 [11,17]；含 E4–E8 时务必 4/5/6/7/8/11/17 全部写全

# 2. 上板抓（CubeIDE 会话内 source，或独立 gdbserver）
"E:/STM32CubeCLT_1.21.0/GNU-tools-for-STM32/bin/arm-none-eabi-gdb.exe" -q \
  D:/STM32/STM32CubeIDE/Apollo_2/STM32CubeIDE/Appli/Debug/Apollo_2_Appli.elf \
  -x block_dump.gdb -ex "bv_status" -ex continue
# 交互时可用 bv_status / bv_disable / bv_clear

# 3. 分析（必须用带 onnxruntime 的 venv）
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks.py --top 0

# 4. 只想看某几块
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks.py --epochs 0,11,17,132-135

# 5. 把 PC 端各层输出缓存成 .bin，与板端 dump 一一对应（验证"大小一致、内容乱"）
D:/pystudy/pystudy/senior/venv/Scripts/python.exe cache_ref.py --match-board
#   输出 pc_ref_cache/epochNNN_Name.bin + size_check.md/csv（板端 vs PC 字节数对照）
#   --match-board 会自动对齐板端布局，两端同层文件可直接 fc 逐字节比
#   不加 --match-board 则用 ONNX 原生展平（asis），只能比大小，不能直接比字节
```

### 统一输入（板端 dump 的 E0，板端不用改）

PC 端两个分析脚本默认用**同一份输入**：板端 dump 自带的 `epoch000_Input_2_out_0.bin`
（196608 B = 256×256×3，板端 CAM 采集那帧的预处理结果）。`--input-bin` 默认 None，
即 PC 端与板端同源，不需要改板端或换图。这是默认且推荐的方式。

如需改用 pic.bin，先用 onnx_run.py 导出预处理输入，再显式 `--input-bin` 指定：

```bash
D:/pystudy/pystudy/senior/venv/Scripts/python.exe onnx_run.py \
  --input "D:/pystudy/pystudy/senior/pic.bin" --conf 0.25 \
  --save-input unified_input.bin --json unified_result.json
# 然后
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks.py --input-bin unified_input.bin
```

- 显式指定 `--input-bin` 时，脚本会核对该 bin 与板端 dump 的 E0 是否同一份，
  不同则告警"输入核对与板端有 N 字节不同"、首个分歧退回 epoch 0。
- `unified_input.bin` 已备好，可用，但默认不启用。

### PC 端中间层缓存（cache_ref.py）

板端每层输出是 GDB 在 epoch 出口断点 dump 的 .bin；PC 端原本只在内存里跑完就丢。
`cache_ref.py` 从板端 E0 dump 取输入（与比对同源），ONNX 一次推理拿到全部中间层，
按板端 dtype/scale/zp 量化后存成与板端同名的 .bin，落在 `pc_ref_cache/`。

- **大小对照**：`size_check.md` / `.csv`。结构没变时每层字节数应完全一致；当前实测
  37 层 OK / 0 层 SIZE_DIFF（其余为 fxp16 私有缓冲或 ONNX 无同名张量，标 SKIP/NO_REF）。
- **内容对比**：加 `--match-board` 后布局与板端对齐，可直接 `fc` 两端同层文件。
  实测 E2 `Quantize_7` 100.00% 一致、E11 `Add_45` 0.00% —— 与 verify_blocks 报告吻合：
  字节数一致但内容从 E11 起乱，指向权重内容错位而非结构问题。
- 输入可用 `--input-bin` 指定（如 pic.bin 预处理结果），否则默认读板端 E0 dump。

### core dump 说明

ST-LINK 远程目标不支持 `gcore`。`--core-at N` 改为在第 N 个 epoch 断点处导出两份完整内存池镜像：
`core_epochNNN_sram.bin`（内部 SRAM 激活区）与 `core_epochNNN_hyperram.bin`（HyperRAM 激活区），
地址范围由清单里的张量地址自动推导。体积较大（约 2.2 MB + 4.2 MB），只在需要整机快照时用。

## 8. 量化 tflite 参考版（推荐，与 PC 实际模型一致）

PC 端真正在跑的是 modelzoo 的量化 tflite，不是 ONNX。用 ONNX 浮点图做参考需要手工量化，
可能引入实现差异。`verify_blocks_tflite.py` 直接用 tflite 原生 int8 中间层，更可靠。

```bash
# 依赖（已装）
D:/pystudy/pystudy/senior/venv/Scripts/python.exe -m pip install ai-edge-litert

# 全量验证（报告写到 report_tflite/，不覆盖 ONNX 版）
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks_tflite.py

# 只看关键层
D:/pystudy/pystudy/senior/venv/Scripts/python.exe verify_blocks_tflite.py --epochs 0,2,11
```

实现要点：
- tflite 张量用 Keras 原名（如 `model_1/block_2_add/add`），与 c_info 的 `Add_45_out_0` 不同；
  通过 **scale/zero_point + shape（NHWC↔NCHW）指纹** 自动映射，65 个张量映射成功 50 个，
  其余 15 个是 ATON 插入的临时张量 / concat / dequant，tflite 无对应节点，标 NO_REF。
- 必须 `Interpreter(..., experimental_preserve_all_tensors=True)`，否则 XNNPACK 会释放中间张量，
  读 `get_tensor(idx)` 报 "Tensor data is null"。
- 关键映射（已验证 scale/zp 与 c_info 完全一致）：
  - `Input_2_out_0` → idx0 `serving_default_input_1:0`
  - `Quantize_7_out_0` → idx265 `tfl.quantize`
  - `Conv2D_30_off_bias_out_52` → idx272 `model_1/block_1_project_BN/...`
  - `Conv2D_42_zero_off_out_73` → idx275 `model_1/block_2_project_BN/...`
  - `Add_45_out_0` → idx276 `model_1/block_2_add/add`

实测结果（最新报告见 `report_tflite/report.md`，2026-12-09 17:08 重跑）：
- E0 `Input_2_out_0`、E2 `Quantize_7_out_0`：与 tflite **100% EXACT**。
- E4/E5/E6/E7/E8/E11：NEAR，MAE 0.006~1.24 LSB。这是 X-CUBE-AI 把 tflite 的
  fused Conv/BN/ReLU6 拆成 `suboff → Conv → mul_scale → off_bias` 多步分别舍入
  造成的 ±1 LSB 级差异，属预期现象，不是卡住/读错权重。
- E17~E53 的 `C16HW16`/`C24HW24`/`C20HW20` 张量：已补 `[N,C/b,H,W,b]` 布局候选
  （对应 network.c 的 `mem_shape_M16_1_32_32_32={1,2,32,32,16}`），由 DIFF 修正为 NEAR。
- 状态分布：DIFF 4 / EXACT 2 / NEAR 29 / NO_REF 15 / SKIP 22；
  首个实质分歧后移到 E59 `Resize_428_out_0`（dump 98% 为 0x00，另查 resize 布局/写入）。
- 旧版本（12-08）把 E11 判 0% 一致，是输入测试点误标（`Conv2D_42` 当成了 `Add_45` 输入），
  已在生成器级修复，不再有效。

tflite Add_45 原生值（板端 E0 输入驱动）：
- in1 idx272 int8 [-40,46] 65 种值，in2 idx275 int8 [-49,72] 88 种值，
  out idx276 int8 [-54,62] 94 种值，值域与 ONNX 手工量化结果吻合。
- 板端输出按 int8 解释值域 [-128,127]、仅 32 种值，含 tflite 输出里根本没有的 `-128/-125/127`
  等饱和/大值；board∩tflite_out 值集合仅 5 个交集，corr≈0.07。

### 报告按 epoch 归组显示（17:49 修正）

此前输入测试点被 `append` 到结果列表末尾，导致 E11 的输出在第 31 行、两个输入却被推到
报告末尾第 85–86 行，看起来"没做输入验证"。已改为按 epoch 归组：**同一 epoch 的输入在前、
输出在后，三个测试点连续显示**，并在控制台 / Markdown / CSV 增加「角色 / role」列。

`verify_blocks.py --epochs 11` 实测输出：

```
 epoch 角色     张量                                 类型    字节     差异B   命中%    状态
   11 输入     Conv2D_42_zero_off_out_73          uint8  589824  537992   8.79   DIFF
   11 输入     Conv2D_30_off_bias_out_52          int8    32768      -      -     SIZE_MISMATCH
   11 输出     Add_45_out_0                       int8    98304   98304   0.00   DIFF
```

即 E11 现在是 **3 个测试点：2 输入 + 1 输出**（E17 同理）。`report.json` / `report.csv`
也带 role 字段，可直接筛选输入测试点。

注：ONNX 版对两个输入无同名节点，只报 1 个 DIFF（输出）；tflite 版能映射输入，
所以首个分歧会列出 `Conv2D_42_zero_off_out_73` + `Add_45_out_0` 两个 DIFF。

### 重抓未生效的自动诊断（17:55）

用户反馈"已重抓"但结果未变时，先看两个证据：
1. `dumps/` 目录的 mtime（应晚于 GDB 脚本生成时间）
2. GDB Console 是否打印 `BV|done|N`（N 应递增到 55）

**真实案例**：17:42 重新生成了脚本，但 `dumps/` mtime 停在 17:26 → 说明重抓时**零写入**，
不是验证脚本算错。最可能原因：CubeIDE 会话里残留旧断点，与本脚本同址叠加，
GDB 只命中先装那一个的 commands，新 dump 命令不执行（就是之前"没配合好"的坑）。

已加两道防护：
- `gen_block_gdb.py` 生成的脚本**加载时自动 `delete breakpoints`**，并打印
  `BV|init|old breakpoints cleared`。source 后必须能看到这行。
- `verify_blocks.py` / `verify_blocks_tflite.py` 启动时做**陈旧性检查**：若目标 dump
  的 mtime 早于 `block_dump.gdb`，直接告警"重抓未生效"，避免把旧数据当新结果分析。

正确重抓流程（务必完整执行）：
```
# 1) 重新生成（清断点已内置）
python gen_block_gdb.py --core-at 135 --probe-epoch 11 --emit-runner
# 2) CubeIDE Debugger Console，source 后应看到 BV|init 行；然后 continue
source D:/STM32/STM32CubeIDE/Apollo_2/Tools/block_verify/block_dump.gdb
bv_status        # 可选：确认 55 个断点已装
continue         # 重新复位并跑完一次推理；结束时 bv_status 应显示 dumps=55
# 3) 验证（若仍显示陈旧性告警，说明第 2 步没真正执行）
python verify_blocks_tflite.py --epochs 11
```

### 陈旧性 / 日志可见性 FAQ

**Q：Debugger Console 只打印了 `Continuing.` 和 `BV|start|0`，后面全没了，是脚本卡住了吗？**

不是。脚本每个断点块末尾都有 `continue`，目标全程处于 running 状态，
CubeIDE 的 Debugger Console 不会实时刷新 commands 块里的 `printf`（MI 通道缓冲）。
判断进度请以两个**文件**为准，不要看 Console：

- `dumps/bv_session.log` —— GDB `set logging` 把所有 BV 日志同步写入这个文件，
  完整记录每一次 `BV|dump|...` / `BV|done|N`，不受 Console 刷新影响。
- `dumps/*.bin` 的 mtime —— 每个 dump 真正写盘的证据。

**Q：跑着跑着点暂停（Suspend）后程序"跑丢"了？**

正常。EP 135 会 dump SRAM 2.5 MB + HyperRAM 4.4 MB（约 9 秒），
此时按暂停会打断 `commands` 块，导致 `continue` 没执行、UI 与目标状态失步。
正确做法：`source` → `continue` → **什么都别点**，看到 `BV|finished|135` 即完成。

**Q：脚本执行完（`BV|core|135` 之后）再点 stop 就"跑飞"，为什么？**

旧脚本在 core dump 后还有一句 `continue`，让 CPU 完全自由运行。
此时 65 个断点仍然装着，但推理任务早已回到 FreeRTOS 调度器，
CPU 在任意任务/中断上下文里被 halt，栈帧和 GDB 的断点状态不一致，
表现出来就是 PC 指到奇怪地址（"跑飞"）。

已修复：**core dump 之后自动 `delete breakpoints` + `halt`**，
CPU 停在 epoch135 断点处这个干净的状态，日志打印 `BV|finished|135`。
抓完直接分析即可；如果要让程序继续跑，此时已无断点，敲 `continue` 就行。

原理：断点命中时 CPU 已经是 halted 状态，`commands` 块最后不写 `continue`
就会保持停机，不需要也不应该再发 `halt`/`interrupt`（那会打断 commands 块）。

**Q：E134 `Transpose_564_out_0` 字节命中率只有 39.24%，是不是抓错了？**

不是。board dump 与 E129 `Dequantize_563_out_0` 的 `reshape(4,6820).T` 100% 逐字节一致，
差值全部是反量化步长 `0.0114423` 的整数倍（75.6% 在 ±2 个量化码内，corr=0.985）。
float32 反量化输出本来就很难逐字节相等，已把判据改为
「corr ≥ 0.98 且 MAE ≤ 3% 幅值跨度」判 NEAR，E134 现为 NEAR。
E135 `Transpose_550_out_0` 同样不是抓取问题：`bv_session.log` 有
`BV|dump|135|Transpose_550_out_0`，core 快照同地址段与 bin 逐字节相同，
且 `bin == core[0x90000000:0x9021B790].reshape(81,6820).T` 100% 一致（DMA 已写完）。
真正原因是参考张量映射错误：`_find()` 对 float32 只匹配 tflite 的 int8 反量化，
把 E135 误配到同 shape 的 `classes_concat/concat`(idx465)，
正确参考是 softmax 反量化输出 idx467。已修为**优先匹配 tflite 真实 float32 张量**。
修复后 E135 字节命中率从 1.59% → **99.84%**，判为 NEAR
（仅 20 个离群浮点元素来自上游 Dequantize 的异常值，MAE/corr 被污染不代表整体错）。
当前全部 72 个张量无 DIFF：EXACT 2 / NEAR 33 / NO_REF 15 / SKIP 22。
