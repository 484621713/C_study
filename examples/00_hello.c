/*
 * 00_hello.c —— 第一个 C 程序
 *
 * 逐行拆解见教程第 3 节。编译运行：
 *   gcc 00_hello.c -o hello && ./hello          (Linux / macOS / MinGW)
 *   cl 00_hello.c                                (Windows MSVC，生成 00_hello.exe)
 */
#include <stdio.h>   /* 预处理指令：把标准输入输出头文件的内容插入到这里 */

int main(void)       /* main 是程序入口；int 表示返回整数；void 表示不接收参数 */
{
    printf("Hello, World!\n");   /* printf 向标准输出打印；\n 是换行符 */
    return 0;                    /* 返回 0 告诉操作系统：程序正常结束 */
}
