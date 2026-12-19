# 许世浩：内核适配、稳定性与 xTS 回归

> **分支建议**：`feature/g06-irq-tick-heap` / `feature/g06-xts-regression`  
> **提交格式**：`[bk7258_irq]`、`[xts]`、`[skill]`

## 1. 需要交付的文件与补丁
- `patches/`：基于 `vendor/beken` 分支 `feature/g06-bk7258-p0-skeleton` 新增：
  - `beken_irq.c`（对照 `cp/middleware/soc/bk7258/soc/icu_map.h`）
  - `beken_timerisr.c`（Timer0/SysTick 初始化与 tick 中断）
  - `beken_allocateheap.c`（安全划堆，**上限严禁越过 `0x2809f700` `PWR_MNG`**）
- `logs/`：
  - 真机 `nsh>` 启动与 `help` / `uname -a` / `ps` / `free` / `uptime` / `sleep 1` 日志
  - 10 次冷启动日志与 ≥ 30 分钟连续运行日志
  - 必测 xTS 原始日志
- `xts_results.md`：按下面模板填写（通过 / 失败 / 未测试 / 不适用）

## 2. xTS 必测结果表（模板）

| 编号 | 测试项 | Kconfig / 命令 | 结果 | 原始日志 | 备注 / 失败原因 |
| :---: | :--- | :--- | :---: | :--- | :--- |
| 1.1.1 | 系统内存管理（`cmocka_mm_test`） | 待填 | 未测试 | 待补 | |
| 1.1.2 | 系统调度（`cmocka_sched_test`） | 待填 | 未测试 | 待补 | |
| 1.1.3 | 系统调用（`cmocka_syscall_test`） | 待填 | 未测试 | 待补 | |
| 1.1.4 | 内核 `ostest` | `CONFIG_TESTING_OSTEST=y` | 未测试 | 待补 | |
| 1.1.6 | 内核内存测试 | 待填 | 未测试 | 待补 | |
| 2.1.x | 性能测试（按课题相关项） | 待填 | 未测试 | 待补 | |
| 3.1.x | 稳定性测试 | 待填 | 未测试 | 待补 | |

## 3. Skill 交叉验证（课程必做）
与杜金泽共同整理 `skills/bk7258-boot-debug/` 后，在**全新无上下文 AI 会话**或由未参与原调试的成员实际复现 **1 个正常排障场景 + 1 个失败/条件变化场景**，把记录放到 `logs/skill_validation_*.md`。
