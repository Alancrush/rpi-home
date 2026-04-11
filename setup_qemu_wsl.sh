#!/bin/bash
# QEMU ARM 嵌入式学习环境安装脚本 (WSL/Ubuntu)

set -e

echo "=== 安装 QEMU ARM 开发环境 ==="

# 1. 更新包列表
echo "[1/5] 更新包列表..."
sudo apt update

# 2. 安装 QEMU
echo "[2/5] 安装 QEMU..."
sudo apt install -y qemu-system-arm qemu-user-static

# 3. 安装 ARM 交叉编译工具链
echo "[3/5] 安装 ARM 交叉编译工具链..."
sudo apt install -y gcc-arm-linux-gnueabihf g++-arm-linux-gnueabihf

# 4. 安装额外开发工具
echo "[4/5] 安装开发工具..."
sudo apt install -y gdb-multiarch binutils-arm-linux-gnueabihf

# 5. 验证安装
echo "[5/5] 验证安装..."
echo ""
echo "=== 版本信息 ==="
qemu-system-arm --version | head -1
qemu-arm-static --version | head -1
arm-linux-gnueabihf-gcc --version | head -1

echo ""
echo "=== 安装完成! ==="
echo ""
echo "示例 ARM 程序编译和运行:"
echo "  cd examples/"
echo "  ./build_and_run.sh"
