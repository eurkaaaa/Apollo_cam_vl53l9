# W8A16 模型部署到 Apollo_2（STM32N6）— 已完成的改造与烧录指南

> 生成时间：2026-12-08
> 目标：把 `ssd_mobilenet_v2_fpnlite_100_256_w8a16.onnx`（权重 int8 / 激活 int16）
> 部署到 Apollo_2 板，并**顺带修复板端输出垃圾的权重错配根因**。

---

## 一、为什么换了模型还要改应用层

原工程（int8 TFLite）用的是 **LL_ATON 底层 API**（`LL_ATON_RT_RunEpochBlock` 等）。
w8a16 是 ONNX QDQ 模型，X-CUBE-AI 的命令行工具只能生成 **ST Edge AI C-API**
（`ai_network_create_and_init` / `ai_network_run`）——两套 API 不兼容。
所以应用层 `app_x-cube-ai.c` 已从 LL_ATON 改写为 C-API（保留全部诊断/性能统计/DCMIPP/SSD 后处理）。

### 数据流改动（关键）

| 环节 | 旧（int8 LL_ATON） | 新（w8a16 C-API） |
|------|-------------------|------------------|
| 输入 | uint8 原始像素 0..255 | **S16 = px × 128**（输入 scale=1/128, zp=0，模型内部做 `/127.5-1`） |
| 输出 scores | float32 | **S16 × 1/32768** 反量化成 float32 |
| 输出 boxes | float32 | **S16 × 1/32768** 反量化成 float32 |
| 输出 anchors | float32 | float32（无需转换） |

---

## 二、权重错配根因（已修复）

### 旧问题
- 旧 `Apollo_2_Weights.bin` = **3,291,448 B**（缩水版）
- 但 `network.c` 里 242/243 个权重 buffer 地址超出该文件末尾（按 4.4MB 布局寻址）
- 结果：NPU 读到未初始化/错误权重 → 输出垃圾（scores 呈固定字节模式）
- 这才是板端输出垃圾的**首要根因**，不是激活量化精度

### 修复后
- 新 `Apollo_2_Weights.bin` = **12,514,560 B**（12.5MB，与 ELF `.ai_weights` 段 SHA256 完全一致）
- ELF 权重段 `@0x71000000`，长度 `0x00bef500`
- 权重数组加回了 `__attribute__((section(".ai_weights")))`（C-API 生成器默认不加，会撑爆内部 flash）

---

## 三、内存布局改动

- **权重** 12.5MB → `.ai_weights` 段 → 0x71000000（XSPI2 NOR，memory-mapped）
- **激活** 7.47MB + 临时数组共约 10.1MB → `.ai_activations` 段 → **0x90000000（XSPI1 HyperRAM）**
  - 链接脚本 `STM32N657B0HXQ_LRUN_RAMxspi2.ld` 的 `.ai_activations` 段已从 `RAM` 改到 `HYPERRAM`
  - 老 int8 版激活只有 16 字节段（运行时从内存池分配），新 C-API 需应用自己分配 7.47MB
- 内部 RAM `.bss` 仅剩 8.8KB，无溢出

---

## 四、改动的文件清单

### 代码（Appli/X-CUBE-AI/App/）
- `app_x-cube-ai.c` — **改写**：LL_ATON → C-API，输入 S16 转换、输出 S16→float 反量化
- `network.c/.h` — 18:32 生成的 w8a16 C-API 代码
- `network_data.c/.h`, `network_data_params.c/.h` — w8a16 权重/激活描述（weights 12.5MB）
  - `network_data_params.c` 权重数组加了 `.ai_weights` section 属性
- 备份：原 int8 代码在 `App_int8_backup_20261208_185537/`，原应用层在 `app_x-cube-ai.c.llaton_backup_*`

### 链接脚本
- `STM32CubeIDE/Appli/STM32N657B0HXQ_LRUN_RAMxspi2.ld` — `.ai_activations` 段 RAM → HYPERRAM（已备份 `.bak_*`）

### 生成镜像（STM32CubeIDE/Appli/Debug/）
- `Apollo_2_Appli.elf` — 28MB，链接通过
- `Apollo_2_Appli_LRUN.bin` — 253,248 B → 烧到 **0x70100000**
- `Apollo_2_Weights.bin` — 12,514,560 B → 烧到 **0x71000000**

---

## 五、编译验证结果

```
make Apollo_2_Appli.elf   → EXIT=0
.ai_weights    0x00bef500  @ 0x71000000   (12.5MB)
.ai_activations 0x009a1820  @ 0x90000000   (10.1MB)
.bss           0x00002260  @ 0x34091bc8   (8.8KB, 无溢出)
postbuild_lrun.sh → EXIT=0
```

符号绑定：
- `ai_network_create_and_init`/`ai_network_run` 来自 `libnpu_full.a`（C-API runtime，已验证工程内可用）
- `s_network_weights_array_u64` @ 0x71000000 ✓
- `g_network_weights_table` → `s_network_weights_array_u64` ✓
- 无重复定义/未解析符号

---

## 六、烧录步骤（需要你在 CubeProgrammer 里操作）

1. 烧 `FSBL` 的 LRUN 镜像（如已烧过可跳过）
2. 烧 `Apollo_2_Appli_LRUN.bin` → **0x70100000**
3. **烧 `Apollo_2_Weights.bin` → 0x71000000**（12.5MB，这一步是修复权重错配的关键！）
4. 复位运行，串口应看到：
   ```
   NPU network initialization (W8A16 / C-API)
   AI in[0] @ ... (393216 B, fmt=...)
   [PP] scores min/max ...
   N detection(s)
   ```

---

## 七、CubeMX 打不开的原因与修复

### 根因（两个独立问题）
1. **`.ioc` 半更新**：18:41 导入 w8a16 时内存池调整中途崩溃，
   10 个 `memoryPoolN*` 键的"新值"与 hash 后缀"旧值"不一致 → CubeMX 加载时空指针 NPE。
   → **已修复**：回退这 10 处到一致值（备份 `Apollo_2.ioc.bak_20261208_185913`）。
2. **JXBrowser 类缺失**：CubeMX 今天 17:30 升级到 6.19.0，
   而 `.ioc` 引用的 X-CUBE-AI **10.2.0** 插件 jar 自带 156 个旧版 jxbrowser 类
   （含 `com.teamdev.jxbrowser.callback.Callback`），与新版冲突 → AI 面板崩溃。
   X-CUBE-AI **10.2.1** 的 jar 已不含这些类（适配 6.19）。
   → **已尝试修复**：把 `.ioc` 里 176 处 `X-CUBE-AI.10.2.0` 替换为 `10.2.1`
   （备份 `Apollo_2.ioc.bak_before_ver_*`），启动验证见工作日志。

### 若 GUI 仍异常
在 CubeMX 里手动：Help → Manage Embedded Software Packages → 卸载 X-CUBE-AI 10.2.0，
只保留 10.2.1；或回退 CubeMX 到升级前的版本。

---

## 八、重要提醒

- w8a16 未验证能解决板端输出垃圾——首要根因是权重错配，已随本次重新编译生成完整权重修复。
  如果烧录后输出正常，说明根因确实是权重；如果仍垃圾，再回头查输入预处理/DCMIPP。
- 应用层输入转换 `px * 128` 依赖 w8a16 模型输入 scale=1/128；
  若重新量化模型导致 scale 变化，需同步改 `W8A16_INPUT_SCALE`。
- 所有被改动文件都保留了 `.bak_*` / `*_backup_*` 备份，可随时回退。
