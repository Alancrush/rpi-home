# QEMU ARM 嵌入式学习环境

## 快速开始

### 第一步：安装 WSL2 (如果你还没有)

在 PowerShell (管理员) 中运行：
```powershell
wsl --install
```

然后从 Microsoft Store 安装 Ubuntu 22.04 LTS

### 第二步：安装开发环境

在 WSL 终端中运行：
```bash
# 进入项目目录
cd /mnt/d/claude-project/rpi-home

# 运行安装脚本
bash setup_qemu_wsl.sh
```

### 第三步：运行示例程序

```bash
# 进入示例目录
cd examples

# 编译并运行
bash build_and_run.sh
```

## 文件说明

| 文件 | 描述 |
|------|------|
| `setup_qemu_wsl.sh` | 环境安装脚本 |
| `examples/hello_arm.c` | Hello World 示例 |
| `examples/gpio_sim.c` | GPIO 模拟示例 |
| `examples/build_and_run.sh` | 编译和运行脚本 |

## 学习路径建议

### 阶段 1: Linux 系统编程基础
- [ ] 在 QEMU 中运行 `hello_arm.c`
- [ ] 学习文件 I/O、进程控制
- [ ] 理解交叉编译原理

### 阶段 2: 硬件模拟编程
- [ ] 学习 `gpio_sim.c` 的寄存器模拟
- [ ] 理解内存映射 I/O 概念
- [ ] 尝试添加更多 GPIO 功能

### 阶段 3: 进阶 QEMU
- [ ] 运行完整的 Linux 内核镜像
- [ ] 使用 GDB 进行远程调试
- [ ] 模拟自定义外设

## 常用命令

```bash
# 查看 ARM 可执行文件信息
file your_program

# 单独运行 ARM 程序
qemu-arm-static your_program

# 使用 GDB 调试
gdb-multiarch your_program
(gdb) target remote | qemu-arm-static -g 1234 your_program

# 查看系统调用跟踪
qemu-arm-static -strace your_program
```

## 参考资源

- [QEMU 官方文档](https://www.qemu.org/docs/)
- [ARM 交叉编译指南](https://developer.arm.com/documentation/)
- [Raspberry Pi GPIO 映射](https://www.raspberrypi.org/documentation/hardware/raspberrypi/gpio/)
