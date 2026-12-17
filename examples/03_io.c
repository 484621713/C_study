/*
 * 03_io.c —— 输入输出：printf / scanf / getchar / putchar
 *
 * 本程序需要键盘输入，请按提示依次输入。
 * 也可以用重定向跳过手动输入：
 *   ./io < input.txt
 */
#include <stdio.h>

int main(void)
{
    /* ---------- 1. printf 的格式化输出 ---------- */
    printf("== printf formats ==\n");
    printf("[%d] [%5d] [%-5d] [%05d]\n", 42, 42, 42, 42);   /* 宽度、左对齐、补零 */
    printf("[%f] [%.2f] [%10.3f]\n", 3.14159, 3.14159, 3.14159);
    printf("[%s] [%10s] [%-10s]\n", "abc", "abc", "abc");
    printf("[%c] [%x] [%o] [%%]\n", 'Z', 255, 8);
    double big = 123456789.0;
    printf("[%e] [%g]\n", big, big);

    /* ---------- 2. scanf 读取基本类型：变量前必须加 & ---------- */
    int age;
    double score;
    printf("\nInput your age and score (e.g. 20 95.5): ");
    scanf("%d %lf", &age, &score);        /* double 在 printf 用 %f，在 scanf 必须用 %lf */
    printf("age=%d, score=%.1f\n", age, score);

    /* ---------- 3. scanf 读取多个数字与返回值 ---------- */
    int a, b, c;
    printf("Input three ints separated by spaces: ");
    int count = scanf("%d %d %d", &a, &b, &c);   /* 返回成功读取的项数 */
    printf("read %d items: sum=%d\n", count, a + b + c);

    /* ---------- 4. 经典陷阱：数字后面跟字符 ---------- */
    int num;
    char ch;
    printf("Input a number then a char (e.g. 7 X): ");
    scanf("%d", &num);
    scanf(" %c", &ch);        /* %c 前加一个空格：跳过所有空白字符（包括回车） */
    printf("num=%d, ch=%c\n", num, ch);
    /* 如果写成 scanf("%c", &ch)，读到的将是数字后面的换行符 '\n' */

    /* ---------- 5. 读取字符串（不带空格） ---------- */
    char name[20];
    printf("Input one word (no spaces): ");
    scanf("%19s", name);      /* 数组名本身就是地址，不加 &；%19s 限制最多 19 个字符防止越界 */
    printf("hello, %s!\n", name);

    /* ---------- 6. getchar / putchar：一次处理一个字符 ---------- */
    int ch2;                  /* 用 int 而不是 char：getchar 返回 int，失败时返回 EOF(-1) */
    printf("Type a line, I will UPPER it: ");
    while ((ch2 = getchar()) != '\n')      /* 先清掉上一行残留的换行 */
        ;
    while ((ch2 = getchar()) != '\n' && ch2 != EOF) {
        if (ch2 >= 'a' && ch2 <= 'z')
            ch2 = ch2 - 'a' + 'A';         /* 小写转大写 */
        putchar(ch2);
    }
    putchar('\n');

    return 0;
}
