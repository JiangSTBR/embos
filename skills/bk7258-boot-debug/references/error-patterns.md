# 已验证错误模式沉淀（按需载入）

> 记录原则：只收录**经本机/真机验证**的故障，每条必须含证据、根因与验证命令。

## E001：CH340 枚举成功但 `/dev/ttyUSB0` 被秒断开（Ubuntu 22.04）
- **现象**：`lsusb` 可见 `1a86:7523 QinHeng Electronics CH340 serial converter`，但 `/dev/ttyUSB0` 不存在。
- **证据**：`journalctl -k` 出现 `usbfs: interface 0 claimed by ch341 while 'brltty' sets config #1` 及 `ch341-uart ttyUSB0: ch341-uart converter now disconnected from ttyUSB0`。
- **根因**：系统预装的 `brltty` 通过 udev 误抢占 `1a86:7523` 串口设备。
- **修复**：`sudo apt remove -y brltty`，然后重新插拔开发板 USB。
- **验证**：`ls -la /dev/ttyUSB0 /dev/serial/by-id/` 应稳定出现对应节点。

## E002：`/dev/ttyUSB0` 存在但提示 `Permission denied`
- **现象**：普通用户打开串口失败。
- **证据**：`id` 输出中不含 `dialout`，或 `getent group dialout` 无当前用户名。
- **修复**：`sudo usermod -aG dialout "$USER"`，重新登录或执行 `newgrp dialout` 使组权限生效。
- **验证**：`id -nG | grep -w dialout` 返回匹配行。

## E003：`vendor/beken` 拉取后目录为空
- **现象**：`repo sync` 后 `vendor/beken/` 仅含 `.gitee`、`.github`。
- **根因**：`dev-ai-contest-2026` 分支上该仓库为空，BK7236N 参考代码位于 `trunk` 分支。
- **修复**：在 `$OPENVELA_DIR/vendor/beken` 下执行 `git fetch origin trunk && git checkout -b reference/trunk c5a79f67211b12837985786a8cca0d2ac4d40caf`。
- **验证**：`ls vendor/beken/chips/ vendor/beken/boards/` 存在目录。

## E004：厂商示例编译失败或 API 不匹配
- **现象**：`bk_solution_ai` 编译报符号/头文件缺失或 SDK 宏不匹配。
- **根因**：`bk_avdk_smp` 与 `bk_solution_ai` 标签不一致。
- **修复**：确认两个仓库使用完全相同的 release 标签（如 `release/v3.1.1.10`）。
- **验证**：两仓库 `git describe --tags --exact-match` 或 `git rev-parse --abbrev-ref HEAD` 一致。
