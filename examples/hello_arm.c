#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("===========================================\n");
    printf("  Hello from ARM Embedded Linux!\n");
    printf("===========================================\n");
    printf("\n");
    printf("运行在 QEMU ARM 模拟器上\n");
    printf("这是一个交叉编译的 ARM 程序\n");
    printf("\n");

    // 演示简单的内存操作
    int numbers[5] = {1, 2, 3, 4, 5};
    printf("数组内容：");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    // 演示字符串处理
    char *message = "嵌入式开发学习的第一步!";
    printf("消息：%s\n", message);

    return 0;
}
