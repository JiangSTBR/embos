# BK7258 DevKit openVela 课程综合实验（第 6 组）

> **课程**：嵌入式操作系统 · 课程综合项目实验（课题二：BK7258 DevKit 系统适配与外设扩展）  
> **组长**：杜金泽 ｜ **成员**：许世浩、姜博然、李宏博

## 目录结构

```text
.
├── records/                 # 实测记录、版本锁定、烧录说明、W5 闭环与阻塞清单
│   ├── version-lock.txt     # openVela 250 仓精确提交清单
│   └── logs/                # 真实串口、模拟器、厂商编译与主机测试原始日志
├── patches/                 # 从 vendor/beken 分支 feature/g06-bk7258-p0-skeleton 导出的补丁包
├── preview_test/            # W5 160x160 测试图预览框架（RGB565 裁剪/缩放/字节序/QBUF 闭环）
├── skills/
│   └── bk7258-boot-debug/   # 课程要求的可复用启动排障 Skill（含确定性检查脚本）
└── *.docx / *.pptx / *.md   # 课程实验指导手册、分工方案与开题材料
```

## 复现 `vendor/beken` P0 骨架补丁

基于 `vendor_beken` 的 `trunk` 分支提交 `c5a79f67211b12837985786a8cca0d2ac4d40caf`：

```bash
cd "$OPENVELA_DIR/vendor/beken"
git checkout -b feature/g06-bk7258-p0-skeleton c5a79f67211b12837985786a8cca0d2ac4d40caf
git am /path/to/embos/patches/*.patch
```

## 主机验证脚本

```bash
# 宿主与串口环境检查
bash skills/bk7258-boot-debug/scripts/check_host_env.sh /dev/ttyUSB0

# 串口启动日志判定
python3 skills/bk7258-boot-debug/scripts/check_serial_log.py records/logs/factory_boot_20261219.log

# W5 预览逻辑自测
gcc -O2 -Wall -Werror preview_test/preview_test.c -o preview_test/preview_test
./preview_test/preview_test
```
