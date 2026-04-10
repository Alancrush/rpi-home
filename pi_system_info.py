#!/usr/bin/env python3
"""
树莓派系统信息测试脚本
用于验证 Python 环境和系统访问
"""

import os
import platform
import subprocess
import re

def get_cpu_temperature():
    """获取 CPU 温度"""
    try:
        with open('/sys/class/thermal/thermal_zone0/temp', 'r') as f:
            temp = float(f.read()) / 1000
            return f"{temp:.1f}°C"
    except:
        return "N/A"

def get_cpu_usage():
    """获取 CPU 使用率"""
    try:
        result = subprocess.run(['top', '-bn1'], capture_output=True, text=True)
        for line in result.stdout.split('\n'):
            if 'Cpu(s)' in line:
                cpu = line.split(',')[0].split(':')[1].strip().split()[0]
                return f"{cpu}%"
    except:
        return "N/A"
    return "N/A"

def get_memory_usage():
    """获取内存使用情况"""
    try:
        with open('/proc/meminfo', 'r') as f:
            lines = f.readlines()
        total = int(lines[0].split()[1]) / 1024
        available = int(lines[2].split()[1]) / 1024
        used = total - available
        percent = (used / total) * 100
        return f"{used:.0f}MB / {total:.0f}MB ({percent:.1f}%)"
    except:
        return "N/A"

def get_disk_usage():
    """获取磁盘使用情况"""
    try:
        result = subprocess.run(['df', '-h', '/'], capture_output=True, text=True)
        lines = result.stdout.strip().split('\n')
        if len(lines) > 1:
            parts = lines[1].split()
            return f"{parts[2]} / {parts[1]} ({parts[4]})"
    except:
        return "N/A"

def get_network_info():
    """获取网络信息"""
    ip_address = "N/A"
    try:
        result = subprocess.run(['hostname', '-I'], capture_output=True, text=True)
        ip_address = result.stdout.strip().split()[0]
    except:
        pass
    return ip_address

def main():
    print("=" * 50)
    print("       树莓派系统信息测试")
    print("=" * 50)

    # 基本信息
    print(f"\n📦 设备信息:")
    print(f"   主机名：{platform.node()}")
    print(f"   系统：{platform.system()} {platform.release()}")
    print(f"   架构：{platform.machine()}")
    print(f"   Python: {platform.python_version()}")

    # 硬件信息
    print(f"\n🔧 硬件信息:")
    print(f"   CPU 温度：{get_cpu_temperature()}")
    print(f"   CPU 使用率：{get_cpu_usage()}")
    print(f"   内存使用：{get_memory_usage()}")
    print(f"   磁盘使用：{get_disk_usage()}")

    # 网络信息
    print(f"\n🌐 网络信息:")
    print(f"   IP 地址：{get_network_info()}")

    print("\n" + "=" * 50)
    print("✅ 测试完成！")
    print("=" * 50)

if __name__ == "__main__":
    main()
