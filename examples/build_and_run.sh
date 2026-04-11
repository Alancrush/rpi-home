#!/bin/bash
# ARM 程序编译和 QEMU 运行脚本

set -e

echo "=== ARM 交叉编译示例 ==="
echo ""

# 1. 交叉编译 Hello ARM 程序
echo "[1/4] 交叉编译 Hello ARM 程序..."
arm-linux-gnueabihf-gcc -o hello_arm hello_arm.c -static
echo "  -> 生成 hello_arm (ARM 可执行文件)"

# 2. 交叉编译 GPIO 模拟程序
echo "[2/4] 交叉编译 GPIO 模拟程序..."
arm-linux-gnueabihf-gcc -o gpio_sim gpio_sim.c -static
echo "  -> 生成 gpio_sim (ARM 可执行文件)"

# 3. 验证文件架构
echo ""
echo "[3/4] 验证文件架构..."
echo "hello_arm:"
file hello_arm
echo "gpio_sim:"
file gpio_sim

# 4. 使用 QEMU 运行
echo ""
echo "[4/4] 使用 QEMU 运行 ARM 程序..."
echo ""
echo ">>> 运行 Hello ARM <<<"
echo "--- 输出 ---"
qemu-arm-static hello_arm
echo "--- 结束 ---"
echo ""
echo ">>> 运行 GPIO 模拟 <<<"
echo "--- 输出 ---"
qemu-arm-static gpio_sim
echo "--- 结束 ---"

echo ""
echo "=== 运行完成 ==="
