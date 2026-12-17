/*
 * 06_arrays.c —— 一维数组、二维数组、字符数组与字符串、数组作为函数参数
 */
#include <stdio.h>
#include <string.h>     /* strlen、strcpy、strcmp、strcat */

/* ---------- 数组作为函数参数 ---------- */
/* 数组名传参时"退化"为指向首元素的指针，所以必须额外传长度 */
int sum_array(int arr[], int len)
{
    int total = 0;
    for (int i = 0; i < len; i++)
        total += arr[i];
    return total;
}

/* 形参拿到的是原数组的首地址，所以在函数里修改会"真的"改掉原数组 */
void bubble_sort(int arr[], int len)
{
    for (int i = 0; i < len - 1; i++) {
        for (int j = 0; j < len - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

/* 自己实现 strlen：数到 '\0' 为止 */
int my_strlen(const char *s)      /* const 表示承诺不修改字符串 */
{
    int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

/* 二维数组传参：第一维可以省略，第二维（列数）必须写，编译器要靠它计算地址 */
int matrix_sum(int m[][4], int rows)
{
    int total = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < 4; j++)
            total += m[i][j];
    return total;
}

int main(void)
{
    /* ---------- 1. 一维数组 ---------- */
    int scores[5] = {90, 85, 77, 100, 68};   /* 下标从 0 到 4 */
    printf("sizeof(scores)=%zu, count=%zu\n",
           sizeof(scores), sizeof(scores) / sizeof(scores[0]));   /* 20 / 4 = 5 */

    int max = scores[0];
    for (int i = 1; i < 5; i++)
        if (scores[i] > max) max = scores[i];
    printf("max=%d, avg=%.2f\n", max, sum_array(scores, 5) / 5.0);

    /* 部分初始化：剩余元素自动补 0 */
    int zeros[5] = {1, 2};
    printf("zeros: %d %d %d %d %d\n", zeros[0], zeros[1], zeros[2], zeros[3], zeros[4]);

    /* ---------- 2. 数组排序：在函数里被真正修改 ---------- */
    bubble_sort(scores, 5);
    printf("sorted: ");
    for (int i = 0; i < 5; i++)
        printf("%d ", scores[i]);
    printf("\n");

    /* ---------- 3. 越界访问：C 语言不做检查，是 bug 和安全漏洞的常见来源 ---------- */
    /* scores[5] = 0;   合法下标只有 0~4，这行会写到数组外面的内存，可能直接崩溃 */

    /* ---------- 4. 二维数组 ---------- */
    int matrix[3][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12}
    };
    printf("matrix_sum = %d\n", matrix_sum(matrix, 3));

    /* 打印转置：行列互换 */
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 3; i++)
            printf("%4d", matrix[i][j]);
        printf("\n");
    }

    /* ---------- 5. 字符数组与字符串 ---------- */
    char s1[] = "hello";                 /* 自动在末尾补 '\0'，共占 6 个字节 */
    char s2[10] = {'h', 'i', '\0'};      /* 手动写法，必须自己加 '\0' */
    printf("s1=%s, sizeof=%zu, strlen=%zu\n", s1, sizeof(s1), strlen(s1));
    printf("s2=%s, my_strlen=%d\n", s2, my_strlen(s2));

    /* 字符串不能直接用 = 赋值或用 == 比较，必须用库函数 */
    char dst[20];
    strcpy(dst, s1);                     /* 拷贝 */
    strcat(dst, " world");               /* 拼接：注意目标空间要够大 */
    printf("dst=%s\n", dst);

    printf("strcmp(\"apple\",\"banana\") = %d  (<0 表示前者小)\n", strcmp("apple", "banana"));
    printf("equal? %s\n", strcmp(s1, "hello") == 0 ? "yes" : "no");

    return 0;
}
