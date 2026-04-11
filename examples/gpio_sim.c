/**
 * GPIO 模拟示例
 *
 * 演示如何在没有真实硬件的情况下模拟 GPIO 操作
 * 这是学习嵌入式 GPIO 编程的基础
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

/* 模拟 GPIO 寄存器结构 */
typedef struct {
    unsigned int data;      // 数据寄存器
    unsigned int direction; // 方向寄存器 (0=input, 1=output)
    unsigned int pullup;    // 上拉电阻配置
} GPIO_Regs;

/* 模拟的 GPIO 基地址 (实际硬件上有具体地址) */
#define GPIO_BASE 0x20200000

/* LED 连接到 GPIO 引脚 */
#define LED_PIN 18
#define BUTTON_PIN 17

/* GPIO 操作函数 */
void gpio_init(GPIO_Regs *gpio) {
    gpio->data = 0;
    gpio->direction = 0;
    gpio->pullup = 0;
    printf("[GPIO] 初始化完成，基地址：0x%08X\n", (unsigned int)gpio);
}

void gpio_set_output(GPIO_Regs *gpio, int pin) {
    gpio->direction |= (1 << pin);
    printf("[GPIO] 引脚 %d 设置为输出\n", pin);
}

void gpio_set_input(GPIO_Regs *gpio, int pin) {
    gpio->direction &= ~(1 << pin);
    printf("[GPIO] 引脚 %d 设置为输入\n", pin);
}

void gpio_write(GPIO_Regs *gpio, int pin, int value) {
    if (value)
        gpio->data |= (1 << pin);
    else
        gpio->data &= ~(1 << pin);
    printf("[GPIO] 引脚 %d 输出：%s\n", pin, value ? "HIGH" : "LOW");
}

int gpio_read(GPIO_Regs *gpio, int pin) {
    return (gpio->data >> pin) & 1;
}

/* 模拟 LED 闪烁 */
void led_blink(GPIO_Regs *gpio, int pin, int times) {
    printf("\n=== LED 闪烁 %d 次 ===\n", times);
    for (int i = 0; i < times; i++) {
        gpio_write(gpio, pin, 1);  // ON
        usleep(100000);            // 模拟延时 (100ms)
        gpio_write(gpio, pin, 0);  // OFF
        usleep(100000);
    }
    printf("=== LED 闪烁完成 ===\n\n");
}

int main() {
    printf("===========================================\n");
    printf("  GPIO 模拟示例 - 嵌入式学习\n");
    printf("===========================================\n\n");

    /* 创建模拟的 GPIO 寄存器 */
    GPIO_Regs gpio;

    /* 初始化 GPIO */
    gpio_init(&gpio);

    /* 配置 LED 为输出 */
    gpio_set_output(&gpio, LED_PIN);

    /* 配置按钮为输入 */
    gpio_set_input(&gpio, BUTTON_PIN);

    /* 模拟 LED 闪烁 */
    led_blink(&gpio, LED_PIN, 3);

    /* 模拟读取按钮状态 */
    printf("模拟按钮测试:\n");
    printf("  按下按钮前的状态：%d\n", gpio_read(&gpio, BUTTON_PIN));

    /* 模拟按钮按下 */
    gpio.data |= (1 << BUTTON_PIN);
    printf("  按下按钮后的状态：%d\n", gpio_read(&gpio, BUTTON_PIN));

    printf("\n=== 示例完成 ===\n");
    printf("\n提示：在真实硬件上，GPIO 寄存器会映射到具体的内存地址\n");
    printf("如 Raspberry Pi 的 GPIO 基地址是 0x20200000\n");

    return 0;
}
