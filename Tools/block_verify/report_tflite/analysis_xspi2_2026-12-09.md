# xSPI2 32 位访问修复后的误差分析（2026-12-09 16:21）

## 结论先行

修好 `0x71000000` 的 32 位访问后，**权重加载这条路基本没问题**。当前报告里的
"大偏差"绝大多数不是参数错，而是**验证方法本身的系统性缺陷 + 少数真实量化差异**。
三条硬证据：

1. **E2 是量化算子，根本不读权重**。它 `Quantize_7_out_0` 把 uint8 输入转成 int8，
   没有任何 kernel/bias。所以"权重修好 E2 就该 100%"的前提不成立。
2. **E0 的 100% EXACT 是循环论证**：脚本拿板端 E0 dump 当 PC 输入喂给 tflite，
   两端同源，必然相等，不代表推理被验证。
3. **统计分布高度一致**：E2 板端均值 -72.65 / tflite -72.61，范围同为 [-125,127]；
   E4 板端 0x00=37.18% / tflite 0x00=37.19%，均值 58.91/58.92。
   数值是对的，只是字节排列方式对不上。

## 逐条说明

### E2 `Quantize_7_out_0`（int8，6.96%）
- tflite 对应 idx265 `tfl.quantize`，scale=0.00784313772、zp=-1，与 c_info 完全一致，
  **映射正确**。
- 板端 c_info shape `[1,3,256,256]`（NCHW），tflite 是 `[1,256,256,3]`（NHWC）。
  直接逐字节 6.96%；做 NHWC↔NCHW 转置反而掉到 1.02%，说明板端 dump 的字节序
  本来就和 asis 对齐最优，脚本选 `asis[HWC]` 没错。
- 直方图 L1=20.4%、unique 值集合不同 → 存在真实数值差异，但 MAE 13.8 集中在
  少数元素，属于量化实现/舍入差异，不是权重错。

### E4/E5 `Conv2D_*_zero_off`（uint8，62.6%/67.3%）
- "dump 中 37%/42% 字节为 0x00，疑似未初始化"是**误报**：tflite 参考同样是 37.19%
  的 0x00，那本来就是 ReLU6 后的真实稀疏。
- E4 affine a=0.988 b=0.465、MAE 2.54 LSB，直方图 L1 仅 6.04%。
  这是 NEAR 级别的小差异被 DIFF 判定掩盖了（逐字节命中要求完全相等）。
- 一旦强制 NHWC→NCHW 转置，命中从 62.6% 崩到 14.3%、MAE 66.76，
  再次证明 asis 对齐是正确的。

## 报告脚本已修的问题

- 报告头部"模型"显示 `.onnx` 是 `write_reports` 硬编码读 `manifest.sources.onnx`。
  已加 `ref_model` 参数，tflite 版现在显示真实 tflite 路径。
- 生成时间 16:21 的报告复现结果与用户 16:07 的报告逐字节一致（差异 6,214,124），
  说明分析可重复、脚本数据链可靠。

## 已完成的脚本修正（16:26 重跑确认）

1. **报告头部模型名**：`write_reports` 增加 `ref_model` 参数，tflite 版显示真实 tflite 路径，
   不再误写 onnx。
2. **NEAR 判定放宽（不掩盖离群）**：整体仿射 a≈1（|a-1|<0.08）、|b|<4、MAE<3.5 LSB
   归为 NEAR，note 标注「整体 1:1 + 少量离群 + max 来源」。
   E4/E5/E74/E88 由 DIFF→NEAR；首个实质分歧仍正确锁定 E2。
   状态分布由 DIFF 35/NEAR 1 → DIFF 31/NEAR 5。
3. **稀疏告警去误报**：0x00 占比高时对比参考同值占比；参考同比例则判为 ReLU 真实稀疏，
   不再误写「疑似未初始化」。E4/E5 正确标注；E11（板端 39% vs 参考 21%）仍保留异常告警。

## 【根因·16:32 更新】E2 大偏差 = 输入帧错配，不是脚本算错也不是权重错

用户质疑 E2 `Quantize_7_out_0`（0.86%/MAE 44.9）"绝对不可能有差距"。直接查证确认：

### 铁证 1：E0 dump 没有随本轮重抓更新
- `epoch002_Quantize_7_out_0.bin`：16:26:47（新抓）
- `epoch000_Input_2_out_0.bin`：**15:48:36（旧）**
- 74 个 dump 中 73 个在 16:26:46–16:27:38 重抓，**唯独 E0 没更新**。
- E0 断点在脚本里确实存在（`End_EpochBlock_0` @ 0x342E0000），本轮没命中（装断点前 epoch0 已过）。

### 铁证 2：数学关系彻底破裂
E2 是纯量化算子，scale 相同、zp 127→-1，输出必须 = 输入 − 128，且 corr≈1。
实测新 E2 vs 旧 E0−128：**corr = −0.058（几乎不相关）、MAE 43.2**。
若为同一帧，corr 必然≈1。不相关只能是两端输入不是同一张图。

### 铁证 3：core dump 无法为其背书，反而印证内存已复用
- core SRAM[0x34310000]（E2 地址，epoch135 抓）vs E2 dump：corr=−0.046
- core 内 E0 地址 vs E2 地址+128：corr=0.0005
- 说明 epoch2 的 buffer 到 epoch135 已被后续层覆盖，core 快照不能用于验证 E2；
  同时也说明"用 core dump 看 E2"这条路本身不成立。

### 铁证 4（16:34，用户质疑后深挖）：根因是 E0 断点了不存在的符号
用户提出"断点暂停就截取缓冲区、此时还没覆盖"——这个理解是对的，但前提是断点真命中。
查 `bv_session.log` 实际执行行（`~"BV|` 前缀）发现：16:26 那次运行**从 `BV|start|1` 开始，
完全没有 `BV|start|0` / `BV|dump|0`**。`BV|finished|135|dumps=57` 只 dump 57 次。
进一步查断点定义：`LL_ATON_End_EpochBlock_0` 是 **PENDING（addr="<PENDING>"）**，
其余断点是真实地址。用 `arm-none-eabi-nm` 查 ELF：
- `LL_ATON_End_EpochBlock_0` **不存在**（X-CUBE-AI epoch 从 1 开始）
- `LL_ATON_End_EpochBlock_1` @ 0x340066a8、`Start_EpochBlock_1` @ 0x34006654 都存在

manifest 里 E0 断点被错写成 `End_EpochBlock_0`（生成器本有正确逻辑：epoch0 用
`Start_EpochBlock_1`，但手动重建 manifest 时写错），导致断点永不解析、E0 永不抓取。

### 结论
**当前报告的 0.86% 是假差异**：PC 端用 15:48 的旧 E0 帧喂 tflite，板端 E2 及后续层是
16:26 新一帧的结果，两端输入不同帧。不是脚本计算逻辑错、也不是权重加载错；
是 **E0 断点符号写错导致输入帧从未被抓取**，属于脚本配置问题（用户"脚本有问题"的直觉正确）。
已修复：manifest 的 E0 断点改为 `LL_ATON_Start_EpochBlock_1`，重新生成 `block_dump.gdb`
（地址 0x34006654，与 E1 的 End 断点 0x340066a8 不冲突）；并加入「输入帧不一致」自动告警。
下次 source 新脚本从头跑，E0 会正常抓取，E2 应恢复 corr≈1。

## E0 dump 与 pic.bin 的区别（16:24 查证）

- `pic.bin`（`D:/pystudy/pystudy/senior/pic.bin`）：585,728 B 的**原始图片文件**，
  无标准图像头，前 16 字节 `72 00 21 2d 28...` 是自定义/RGB565 采集格式。
- `epoch000_Input_2_out_0.bin`（E0 dump）：196,608 B = 256×256×3 uint8，是
  **板端预处理后的网络输入张量**（CAM 采集帧经缩放/转 RGB/量化）。
- 两者大小都不同，不是同一份数据。README 里说的 `onnx_run.py` 和 `unified_input.bin`
  均已不存在（过期信息），所以目前**无法用 pic.bin 做独立输入**——打破自喂这条路暂不可行。
- 结论：E0 100% EXACT 仍是同源循环论证，但不影响 E2/E4 的偏差定性（它们比的是同一份输入
  经两条推理路径的结果）。

## 【根因·决定性】E11 `Conv2D_42_zero_off_out_73` 8.96% = manifest 输入测试点误标（16:45）

新 dump（16:38 全帧一致，E0/E2 已恢复 100% EXACT）下，报告显示 E11 输入
`Conv2D_42_zero_off_out_73` 命中仅 8.96%/MAE 53.8，但同一 block 的输出 `Add_45_out_0`
却是 NEAR（44.60%/MAE 0.709/max 9）。**输入差 53、输出只差 0.7，数学上不可能**——
指向输入测试点选错，不是板端算错。

### 证据链
1. **c_info 里 Add_45 的真 in2 不存在**：`Add_45` 是 `ARITH_AFFINE`，in1=`Conv2D_30_off_bias_out_52`
   （24ch/S8/scale=0.3775），in2 应为 24ch/scale=0.5521/zp=8 的中间量。但 c_info 全部 buffer 中
   **没有任何 scale≈0.5521 的张量**——该文件由 ARITH 单元内部直传，不落独立 SRAM buffer，
   GDB 无法 dump。
2. **脚本抓错了张量**：manifest 用「c_info 中 `epochs.end==e` 的非参数激活 buffer」选输入测试点，
   于是把同 epoch 结束的 `Conv2D_42_zero_off_out_73`（144ch/U8/scale=0.0235）当成 Add_45 的 in2。
   它实际是 block_2 的 expand/depthwise 中间激活（192→144ch 那一路），跟 Add_45 输入无关。
3. **映射也对不上**：该 dump 与 tflite 所有 144ch/scale=0.0235 张量比对，最高只 16.16%（idx277，
   还是 block_3 的），与脚本当前映射的 idx273 只有 9.04%——因为它本就不在该比较链上。
4. **affine 反证板端完全正确**：用 tflite idx272（真 in1）+ idx275（block_2_project/Conv2D1，
   scale=0.5521/zp=8，真 in2）+ network.c 的 ARITH_AFFINE 参数（A=20367, B=29785, C=-18655,
   C_shift=4, shift_o=15）重算，输出与板端 `Add_45_out_0` **完全一致**：
   exact=44.60% / MAE=0.709 / max=9 —— 与报告里 E11 输出那一行逐数字吻合。

### 结论与处理（16:55 已升级为生成器级修复）
- **板端推理正确**，8.96% 是测试点误标的假差异，不是权重问题、也不是算子实现问题。
- **根因在生成器判据**：`gen_block_gdb.py` 旧逻辑用「c_info 中 `epochs.end==e` 的非参数 buffer」
  当输入测试点，把同 epoch 内**别的算子**的输入也算进来。DMA 实证：
  - E11 `Conv2D_42_zero_off_out_73` @0x34100000 是 `Conv2D_42` 的输入；
    输出算子 `Add_45` 的真输入 @0x34270000（Dequantize_32_out_0，ARITH 内部直传另一路）。
  - E17 `Conv2D_69_zero_off_out_127` @0x34310000 是 `Conv2D_69` 的输入；
    输出算子 `Add_72` 的真输入 @0x34340000（Dequantize_59_out_0）。
- **已修生成器**：新增 `parse_dma_inputs_by_node()`，按「(epoch, 算子名)」提取 DMA 输入地址；
  输入测试点只保留「产生该 epoch 输出张量的算子」的 DMA 输入。无输出张量的 block（E4-E8）
  退化为取该 epoch 全部 DMA 读地址。buffer 地址 = `.addr_base + .offset_start`（曾因只取基址误删 E4）。
- **manifest 与 GDB 同步**：误标的 `Conv2D_42_zero_off_out_73`、`Conv2D_69_zero_off_out_127`
  已从 manifest 和 `block_dump.gdb` 中移除；张量 74→72，`block_dump.gdb` 两个 Start 断点现在
  各只 dump 一个真输入。`verify_blocks_tflite.py` 里的临时 SKIP 补丁已删除（不再需要）。
- **报告现状**：E11 输入 `Conv2D_30_off_bias_out_52`（NEAR 73.05%）+ 输出 `Add_45_out_0`
  （NEAR 44.60%/MAE 0.709），没有假差异。状态 DIFF 14/EXACT 2/NEAR 19。
- **E17 仍为首个实质分歧**：`Conv2D_57_off_bias_out_106`（2.70%）与 `Add_72_out_0`（2.19%）
  用 affine 复现只得到 2.19%，**未能证明**板端正确，保留为真实待查点。
- 注意：dump 目录里那两个误标 `.bin` 是旧文件，manifest 不再引用；下次重抓不会再生成它们。

## 下一步（真正提升推理质量的方向）

1. **恢复独立输入链路**：找回/重建 `onnx_run.py` 或等价的 pic.bin 前处理，导出
   196608 B 的 uint8 张量，再用 `--input-bin` 指定，才能打破 E0 自喂。
2. **聚焦仍有真实偏差的层**：E2 `Quantize_7_out_0`（a=0.645）、E11 `Add_45_out_0`（14.4%）、
   E68 `Resize_492_out_0`（MAE 110）。这些才是需要查 CUBE-AI 算子实现差异的地方。
3. **权重验证要重抓**：`dumps/board_weights.bin` 时间戳仍是 12-08 21:44（改动前），
   需重新 dump `0x71000000-0x71436821` 并与 raw 逐字节比对，才能定量确认 32 位
   访问是否 100% 修复。

---

## 17:08 复查：E17 不是抓取时机错，是**布局对齐脚本缺候选**

上面的「E17 仍为首个实质分歧」结论作废，原因如下：

1. **时机正确**：`bv_session.log` 里 `LL_ATON_Start_EpochBlock_17` 断点命中 1 次
   （line 284 打印 `BV|input|17|Conv2D_57_off_bias_out_106|0x34340000|32768`），
   随后 `End_EpochBlock_17` 才 dump 输出（line 288-289）。c_info 中该 buffer
   `epochs={start:14, end:17}`，生产节点 `Conv2D_57_off_bias` 在调度 epoch 14，
   消费节点 `Add_72` 在 epoch 17；Start_17 正是输入已就绪、尚未被复用的时刻。

2. **真正原因是比较时没转成 ST 的分块内存序**：network.c 里该张量
   `.batch=16` `.chpos=CHPos_Mixed` `.mem_shape=M16_1_32_32_32 = {1,2,32,32,16}`，
   即内存序 `[N, C/16, H, W, 16]`。`verify_blocks.py::align_candidates()` 原来只有
   `asis[NCHW-blk]`（先 reshape 再分块）和 `NHWC-blk`，**缺 `[N,C/b,H,W,b]` 这一候选**，
   于是拿 tflite 的 NHWC 扁平字节直接比板端分块字节，命中率只有 2.7%，被误判 DIFF。

3. **已修**：在 `align_candidates()` 增加 `C{b}HW{b}(NCHW-blk)`：
   NHWC→NCHW→按 C 切块→`transpose(0,1,3,4,2)`。重跑全量报告后：
   - E17 输入 `Conv2D_57_off_bias_out_106`：37.96% 命中，MAE 0.802 LSB，max 8 → **NEAR**
   - E17 输出 `Add_72_out_0`：31.35% 命中，MAE 1.057 LSB，max 9 → **NEAR**
   - E20/E27/E30/E33/E39/E42/E50/E53 全部由 DIFF 变 NEAR（MAE 均 <1.1 LSB）。
   - 首个实质分歧后移到 **epoch 59 `Resize_428_out_0`**（0.50%，dump 98% 为 0x00，
     疑为 resize 输出布局/写入问题，另查）。
   - 状态分布更新：DIFF 4 / EXACT 2 / NEAR 29 / NO_REF 15 / SKIP 22。

## 前层 NEAR（±1 LSB）为什么是正常现象

「输入一致、scale/zp 一致」只保证**操作数**一致，不保证**算术实现**一致：

- tflite 把 Conv+BN+ReLU6 融合成一个算子，一次 `MultiplyByQuantizedMultiplier` 完成
  累加器的反量化/再量化（四舍五入）。
- X-CUBE-AI 生成代码把同一件事拆成多个节点：如 `Conv2D_14_suboff_9` → `Conv2D_14`
  → `Conv2D_14_mul_scale_13` → `Conv2D_14_off_bias_15`，每步都有自己的 `shift_x` /
  `round_mode_x` / 饱和配置（`network.c` 的 `LL_Arithacc_InitTypeDef`）。分步舍入与
  融合舍入的结果天然差 1 LSB。
- 实测 E4（第一层 conv 输出）差异仅 0.62% 元素、全部 ±1 LSB
  （-1:1951 / +1:1290），边界与内部差异率相同（0.73% vs 0.61%），
  **不是 padding、不是未初始化、不是抓取时机**——就是舍入噪声。E5/E6 再经
  depthwise/project 分步舍入后略增到 MAE 0.10/0.12 LSB，属逐层累积。
- 因此这些 NEAR 行不是「差异待查」，而是两端整数核实现不同的预期结果；
  真正需要查的是 MAE 远超 1~2 LSB、或命中率接近随机的行（如 E59/E68）。

---

## 17:12 复查：E59/E68 也是**抓取时机**问题（SW 算子在 End 回调体内执行）

E59 `Resize_428_out_0` 命中率 0.60%、dump 中 97.7% 为 0x00，根因不是 resize 实现差异：

1. `network.c:29304` 起，`scheduling epoch=59` 里唯一的节点是
   `/* kind=Resize node=Resize_428 */`；真正的计算
   `ll_sw_forward_resize_integer(&resize_integer1_sw_info)` 写在
   `static void LL_ATON_End_EpochBlock_59()` **函数体内部**（line 29402），
   之后才有 `LL_ATON_Cache_MCU_Clean_Range(0x342e0000, 32768)`。
   我们把断点打在 `LL_ATON_End_EpochBlock_59` **入口**，此时 resize 尚未执行，
   抓到的是上一帧残留，所以几乎全 0。
2. 反证：E60 `Add_429_out_0` 读取该 buffer 后的输出与 tflite NEAR
   （MAE 1.63 LSB、a≈1.04）。若 E59 真输出是 98% 0x00，E60 不可能对得上。
   因此板端 resize 结果正确，只是 dump 抓早了。
3. 同类问题共 5 个 epoch：59（Resize_428）、68（Resize_492）、
   129（Dequantize_563）、132（Softmax_547）、133（Dequantize_549）。
   前两个正是报告里的 E59/E68 假 DIFF；后三个此前是 NO_REF，所以没暴露。

### 已修（生成器级）
- `gen_block_gdb.py` 新增 `parse_sw_compute_epochs()`：按函数体切分
  `LL_ATON_End_EpochBlock_N`，体内含 `ll_sw_forward_*` / `LL_SW_` 的 epoch 标记为
  「计算在 End 回调内」。
- 这些 block 的输出 dump 自动延后：优先 `LL_ATON_Start_EpochBlock_{N+1}`，
  该符号不存在时退到 `LL_ATON_End_EpochBlock_{N+1}` 入口。
  实际映射：59→Start_60、68→Start_69、129→Start_130、
  132→End_133（ELF 无 Start_133）、133→Start_134。
- manifest 新增 `dump_deferred` / `dump_reason`；GDB 生成器改为「先收集所有断点动作、
  每个符号只 `break` 一次再统一发射」，避免延迟 dump 与原有输入探针在 Start_60 等
  同址装两个断点（GDB 只命中先装的那个）。
- 已重新生成 `block_dump.gdb` 与 `blocks_manifest.json`（备份后缀 `.bak_20261209_1712`）。
- **现有 dump 全部过期，需要重新 source 新脚本并从复位跑完整推理**。
  重抓前不要把 E59/E68 当作真实分歧；重抓后预期 E59/E68 转为 NEAR。

## 【E134 结案】float32 字节命中率误判（17:28）
- 用户报告 E134 `Transpose_564_out_0` 命中率 39.24%。核对结论：**抓取时机和布局都正确**。
- 证据 1：`board134 == board129.reshape(4,6820).T.reshape(-1)` 100% 逐字节一致，
  转置输出与其源 buffer 完全自洽，且 `bv_session.log` 中 Start_130→End_134 顺序正常。
- 证据 2：board − tflite(ref idx475 / idx474 按 zp=-9 反量化) 的差值全部是
  `0.0114423`（tflite scale）的整数倍，残差 < 3e-5；量化码差分布 0 占 20.7%、
  ±1 占 33.5%、±2 占 21.4%，75.6% 在 ±2 内，corr=0.985、MAE=0.01996。
  即同一张特征图的两端整数核舍入差异，与 E4/E5/E6 同类。
- 脚本问题：`verify_blocks.py` 对 float32 只按字节完全相同判 EXACT/NEAR，
  反量化后的浮点字节命中率天然只有 ~39%，因此误判 DIFF。
  已新增 float32 专用判据：`corr ≥ 0.98` 且 `MAE ≤ 3% 幅值跨度` 且无 NaN/Inf → NEAR。
- 重跑后 E134 为 NEAR（note 标注 MAE 占幅值跨度 1.42%），
  报告首个实质分歧后移到 E135 `Transpose_550_out_0`（1.59%、99% 0x00、corr≈0）。
  E135 是最后一个 epoch，ELF 无 Start_136，不能沿用「延后到下一 Start」方案，
  需要另找 epoch 完成后的采数点。

## 【E135 结案】不是抓取时机，是 float32 参考映射错误（17:36）
- 用户怀疑脚本停太早没抓到 E135 bin。核对否定：`bv_session.log` line 589-592 有
  `BV|start|135` → `BV|dump|135|Transpose_550_out_0|0x9021B790` → `BV|core|135` →
  `BV|finished|135|dumps=58`，文件 2,209,680 B 完整。
- core 快照交叉验证：`epoch135_Transpose_550_out_0.bin` 与
  `core_epoch135_hyperram.bin[0x21B790:]` **逐字节相同**；
  且 `bin == core[0x90000000:0x9021B790].reshape(81,6820).T` **100% 逐字节一致**
  （DMA Identity_inserted_id2239 的 `frame_offset=27280→4`、`batch_offset=324`），
  证明 End_135 入口时转置已完成，bin 正确。
- 真正原因：`verify_blocks_tflite.py::_find()` 对板端 `STAI_FORMAT_FLOAT` 只匹配
  tflite 的 int8 张量反量化，忽略 tflite 真实 float32 张量。同 shape [1,6820,81]
  有三个候选：idx465 `classes_contract/concat`(int8 scale .537 zp -64)、
  idx466 softmax(int8)、idx467 `StatefulPartitionedCall:2`(float32)。
  旧逻辑选中 idx465 → 1.59% 命中、corr≈0、MAE 5.6e32，误判 DIFF；
  正确参考 idx467 与 bin 命中 99.84%。
- 另外 tflite idx466(softmax int8) 的 0x80 占比 98.35%，板端 E132 dump 98.37%，
  说明上游 Softmax 抓取与数值都正确；E135 源 Dequantize_549 的 99% 0x00 属真实稀疏。
- 已修：①`_find()` 的 FLOAT 分支改为优先匹配 tflite 真实 float32（rank 0），
  再退回 int8 反量化（rank 2）；②`_stats_float` 新增 `outlier_elems`，
  float32 判据增加「字节一致 ≥99% 且离群 ≤0.1%」优先判 NEAR，
  避免 20 个 1e38 级异常值污染 MAE/corr。
- 重跑后 E134/E135 均 NEAR。当前无 DIFF：**EXACT 2 / NEAR 33 / NO_REF 15 / SKIP 22**
  （共 72 张量），first_divergence = None。无需重抓板端。
