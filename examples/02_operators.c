/*
 * 02_operators.c —— 运算符
 */
#include <stdio.h>

int main(void)
{
    /* ---------- 1. 算术运算符 + - * / % ---------- */
    int a = 17, b = 5;
    printf("a=%d, b=%d\n", a, b);
    printf("a+b=%d  a-b=%d  a*b=%d  a/b=%d  a%%b=%d\n",
           a + b, a - b, a * b, a / b, a % b);
    /* 负数取余：结果的符号跟"被除数"一致（C99 起） */
    printf("-17 %% 5 = %d, 17 %% -5 = %d\n", -17 % 5, 17 % -5);
    /* 整数除法向零取整 */
    printf("-17 / 5 = %d\n", -17 / 5);

    /* ---------- 2. 自增自减 ---------- */
    int i = 5;
    int r1 = i++;             /* 后置：先把旧值 5 给 r1，再 i 加 1 */
    printf("i++ gives %d, then i=%d\n", r1, i);
    int r2 = ++i;             /* 前置：先 i 加 1 变成 7，再把新值给 r2 */
    printf("++i gives %d, then i=%d\n", r2, i);
    /* 教训：不要在同一个表达式里对同一个变量多次使用 ++/--，结果是未定义的 */

    /* ---------- 3. 复合赋值 ---------- */
    int x = 10;
    x += 5;  printf("x += 5  -> %d\n", x);
    x -= 3;  printf("x -= 3  -> %d\n", x);
    x *= 2;  printf("x *= 2  -> %d\n", x);
    x /= 4;  printf("x /= 4  -> %d\n", x);
    x %= 4;  printf("x %%= 4  -> %d\n", x);

    /* ---------- 4. 关系运算符：结果只有 1(真) 或 0(假) ---------- */
    printf("3 > 2 -> %d, 3 == 2 -> %d, 3 != 2 -> %d\n", 3 > 2, 3 == 2, 3 != 2);
    /* 经典陷阱：if (x = 0) 是赋值而不是比较，永远为假。写 if (0 == x) 可让编译器帮你查错 */

    /* ---------- 5. 逻辑运算符 && || ! 与短路求值 ---------- */
    int score = 85;
    printf("80<=score<90 ? %d\n", score >= 80 && score < 90);
    printf("!(score==100) -> %d\n", !(score == 100));

    int n = 0;
    /* 短路：&& 左边为假时右边不再执行，所以不会发生除零 */
    if (n != 0 && 10 / n > 1)
        printf("never printed\n");
    else
        printf("short-circuit protected the division\n");

    /* ---------- 6. 位运算符（把整数当成二进制位来操作） ---------- */
    unsigned int m = 12, k = 10;   /* 二进制：m = 1100, k = 1010 */
    printf("m & k = %u (AND)\n", m & k);   /* 8  */
    printf("m | k = %u (OR)\n",  m | k);   /* 14 */
    printf("m ^ k = %u (XOR)\n", m ^ k);   /* 6  */
    printf("~m    = %u (NOT)\n", ~m);      /* 按位取反，32 位全是 1 除了低 4 位 */
    printf("m << 2 = %u (left shift = *4)\n",  m << 2);   /* 48 */
    printf("m >> 2 = %u (right shift = /4)\n", m >> 2);   /* 3  */
    /* 常用技巧：判断第 i 位是否为 1 */
    for (int bit = 3; bit >= 0; bit--)
        printf("%d", (m >> bit) & 1);
    printf(" <- bits of m\n");

    /* ---------- 7. 条件运算符（三目） ---------- */
    int big = (a > b) ? a : b;
    printf("max(%d, %d) = %d\n", a, b, big);

    /* ---------- 8. 优先级速记 ---------- */
    printf("2 + 3 * 4 = %d\n", 2 + 3 * 4);         /* 先乘除后加减 */
    printf("(2 + 3) * 4 = %d\n", (2 + 3) * 4);
    printf("1 + 2 == 3 -> %d\n", 1 + 2 == 3);      /* 算术高于关系 */
    printf("1 || 1 && 0 -> %d\n", 1 || 1 && 0);    /* && 高于 ||，等价于 1 || (1 && 0) */
    /* 拿不准就加括号——括号不要钱 */

    return 0;
}
