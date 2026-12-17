/*
 * 01_types_variables.c —— 变量、常量、数据类型
 */
#include <stdio.h>
#include <limits.h>    /* INT_MAX、CHAR_MIN 等整数范围常量 */
#include <float.h>     /* FLT_DIG、DBL_DIG 等浮点精度常量 */

#define PI 3.14159265358979   /* 宏常量：预处理阶段做纯文本替换 */

int main(void)
{
    /* ---------- 1. 变量的声明与初始化 ---------- */
    int    age    = 25;        /* 整数 */
    float  height = 1.75f;     /* 单精度浮点，字面量后缀 f */
    double weight = 62.5;      /* 双精度浮点（默认的小数字面量类型） */
    char   grade  = 'A';       /* 单个字符，本质是一个字节的整数 */

    printf("age=%d height=%.2f weight=%.1f grade=%c\n",
           age, height, weight, grade);

    /* ---------- 2. 常量：const 与 #define ---------- */
    const int MAX_SCORE = 100; /* const 常量：有类型，运行期不可修改 */
    /* MAX_SCORE = 200;          取消注释会编译报错 */
    printf("MAX_SCORE=%d, PI=%.5f\n", MAX_SCORE, PI);

    /* ---------- 3. 各类型占多少字节 ---------- */
    /* sizeof 是编译期运算符，返回类型/变量占用的字节数 */
    printf("sizeof(char)=%zu, short=%zu, int=%zu, long=%zu, long long=%zu\n",
           sizeof(char), sizeof(short), sizeof(int), sizeof(long), sizeof(long long));
    printf("sizeof(float)=%zu, double=%zu\n", sizeof(float), sizeof(double));

    /* ---------- 4. 整数的表示范围与溢出 ---------- */
    printf("int range: [%d, %d]\n", INT_MIN, INT_MAX);
    unsigned int u = UINT_MAX;
    printf("UINT_MAX=%u, UINT_MAX + 1 = %u\n", u, u + 1);   /* 无符号溢出：回绕到 0（有定义） */
    /* 注意：有符号整数溢出（如 INT_MAX + 1）在 C 语言里是"未定义行为"，绝不能依赖 */

    /* ---------- 5. 浮点数的精度 ---------- */
    printf("float 精确到约 %d 位十进制，double 约 %d 位\n", FLT_DIG, DBL_DIG);
    float  f = 0.1f;
    double d = 0.1;
    printf("0.1f  = %.20f\n", f);    /* 后面开始"跑偏"，float 只有约 7 位有效数字 */
    printf("0.1   = %.20f\n", d);    /* double 约 15 位有效数字 */
    /* 结论：浮点数不能直接用 == 比较；应判断差的绝对值是否小于一个极小值 */

    /* ---------- 6. 类型转换 ---------- */
    int a = 7, b = 2;
    printf("7 / 2 = %d\n", a / b);                 /* 整数除法：直接舍弃小数，得 3 */
    printf("(double)7 / 2 = %.1f\n", (double)a / b); /* 强制转换：先转再除，得 3.5 */
    printf("7 %% 2 = %d\n", a % b);                /* %% 用于打印百分号 */

    /* char 参与算术运算：按它的 ASCII 码值计算 */
    char c = 'A';
    printf("'%c' + 1 = '%c' (ASCII %d -> %d)\n", c, c + 1, c, c + 1);

    /* 隐式转换：int 与 double 运算，int 被自动提升为 double */
    double avg = (a + b) / 2.0;
    printf("avg = %.2f\n", avg);

    /* ---------- 7. 未初始化变量的风险 ---------- */
    int lucky;                  /* 未初始化：值是内存里的"垃圾值" */
    (void)lucky;                /* 仅用于消除编译器的"未使用变量"警告 */
    /* printf("lucky=%d\n", lucky);   取消注释：MSVC 会报运行时错误，gcc 打印随机值 */

    return 0;
}
