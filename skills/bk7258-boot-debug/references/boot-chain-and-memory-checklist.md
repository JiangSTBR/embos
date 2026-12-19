# 启动链与内存检查清单（按需载入）

> 适用场景：排查上电无输出、规划链接脚本、核对 BK7236N → BK7258 迁移边界。

## 1. BK7236N 参考结构 vs BK7258 迁移边界

可借鉴的目录职责（来自 `vendor_beken` `trunk` 分支）：
- `chips/bk7258/`：`beken_head.S`、`beken_start.c`、`beken_allocateheap.c`、`beken_irq.c`、`beken_timerisr.c`、`beken_lowputc.c`、`beken_uart.c`、`beken_os_adapt.c`
- `boards/bk7258/bk7258-devkit/`：`configs/nsh/`、`scripts/`、`include/`、`src/`

| 项 | 可复用结构 | 必须按 BK7258 实板/同标签 SDK 重写 |
| :--- | :---: | :---: |
| 目录划分与 NuttX 接口签名 | ✅ | 仍需对照当前 `dev-ai-contest-2026` 接口校验 |
| 启动核编号与双核/多核启动顺序 | — | ✅ |
| 入口地址、向量表与镜像封装格式 | — | ✅ |
| Flash / SRAM / PSRAM 基址、大小与保留区 | — | ✅ |
| 寄存器基址、IRQ 编号与时钟树 | — | ✅ |
| UART 引脚、时钟源与波特率分频 | — | ✅ |
| Bootloader、通信核固件与预编译库 | — | ✅ |

## 2. 上电无输出 5 步检查表

1. **烧录偏移**：镜像是否写入 Bootloader 预期的分区偏移？是否误覆盖 Bootloader 或 RF 校准区？
2. **跳转入口**：链接脚本 `ENTRY(...)` 与 `.map` 入口地址是否与镜像头一致？
3. **运行核号**：当前代码实际跑在 CPU0 还是 CPU1/CPU2？是否误用它核外设基址或未拉起从核？
4. **栈与 RAM**：`.bss`/`.data` 结束地址、idle 栈顶与 heap 边界是否合法且落在已初始化 RAM 内？
5. **底层 UART**：在 `nx_start()` 前输出 `A`/`B`/`C` 标记时，是否绕开了堆、中断和任务调度？波特率与引脚复用是否正确？

## 3. 最小 NSH 验收命令集

出现 `nsh>` 后依次执行并保存原始日志：
```text
help
uname -a
ps
free
uptime
sleep 1
```
