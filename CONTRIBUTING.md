# 团队协作与合入规范（第 6 组）

> 适用仓库：BK7258 DevKit openVela 课程综合实验协作仓  
> 组长 / 联调负责人：杜金泽

## 1. 分支与提交流程

- **主分支**：`main`（仅由组长审核合入，保持可复现、可追踪）
- **个人功能分支**：`feature/g06-<模块>-<简述>`
  - 许世浩示例：`feature/g06-irq-tick-heap`、`feature/g06-xts-baseline`
  - 姜博然示例：`feature/g06-spi-gc9d01-lcd`
  - 李宏博示例：`feature/g06-dvp-gc2145-v4l2`
- **提交信息格式**：`[模块] 简述`（例如 `[gc9d01] 添加单屏色块与棋盘格测试`）
- **每次提交须可独立说明**：涉及公共目录（`nuttx/drivers/`、`arch/`）修改时，须在提交说明里写明影响范围与回归结果。

## 2. 目录归属（避免合并冲突）

| 成员 | 专属目录 | 补丁与日志 |
| :--- | :--- | :--- |
| 杜金泽（组长） | `preview_test/`、`records/`、`patches/` | `records/logs/` |
| 许世浩 | `modules/xushihao_kernel_xts/` | 本目录下 `logs/` + 对应 `patches/` |
| 姜博然 | `modules/jiangboran_display/` | 本目录下 `logs/` + 对应 `patches/` |
| 李宏博 | `modules/lihongbo_camera/` | 本目录下 `logs/` + 对应 `patches/` |

> **合入联调约定**：
> 1. 源码改动请从 `vendor/beken`（或对应仓）用 `git format-patch` 导出补丁放到 `patches/` 或本模块 `patches/` 下；
> 2. **严禁**提交编译产物（`*.elf/*.bin/*.hex/*.map/*.o`）、本机绝对路径、密钥或账号；
> 3. **严禁**提交未在真机/本机跑通的假日志，结果严格区分「通过 / 失败 / 未测试 / 不适用」；
> 4. AI 辅助生成的代码须由本人逐行核验，并标注：`// AI-assisted: <用途>，已人工校验`。

## 3. 提请组长联调前自查

- [ ] 对应 `modules/<成员目录>/README.md` 中的交付清单已勾选
- [ ] 已附上 Git 提交号、`defconfig` 名称、复现步骤与原始日志
- [ ] 已写清「本模块未覆盖的边界/已知问题」
- [ ] `git status` 干净，无多余二进制或临时文件
