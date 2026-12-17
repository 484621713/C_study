/*
 * 04_control_flow.c —— 控制流：if / switch / for / while / do-while / break / continue
 */
#include <stdio.h>

int main(void)
{
    /* ---------- 1. if - else if - else：成绩等级 ---------- */
    int score = 86;
    if (score >= 90) {
        printf("A\n");
    } else if (score >= 80) {
        printf("B\n");           /* 命中这里 */
    } else if (score >= 60) {
        printf("C\n");
    } else {
        printf("D\n");
    }

    /* ---------- 2. switch：菜单选择 ---------- */
    int choice = 2;
    switch (choice) {
        case 1:
            printf("Start game\n");
            break;                  /* 没有 break 会"穿透"到下一个 case */
        case 2:
            printf("Load game\n");  /* 命中这里 */
            break;
        case 0:
            printf("Exit\n");
            break;
        default:
            printf("Unknown option\n");
    }

    /* 合并多个 case：判断月份天数（2 月按 28 天算） */
    int month = 2, days;
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            days = 31; break;
        case 4: case 6: case 9: case 11:
            days = 30; break;
        case 2:
            days = 28; break;
        default:
            days = -1;
    }
    printf("month %d has %d days\n", month, days);

    /* ---------- 3. for：求 1 + 2 + ... + 100 ---------- */
    int sum = 0;
    for (int i = 1; i <= 100; i++) {
        sum += i;
    }
    printf("sum 1..100 = %d\n", sum);

    /* ---------- 4. while：未知循环次数——数一个数有几位 ---------- */
    int n = 90210, digits = 0;
    while (n != 0) {
        n /= 10;
        digits++;
    }
    printf("digits = %d\n", digits);

    /* ---------- 5. do-while：至少执行一次——输入校验菜单 ---------- */
    int option;
    do {
        printf("menu: 1) hello  0) quit > ");
        scanf("%d", &option);
        if (option == 1) printf("hello!\n");
    } while (option != 0);
    printf("bye\n");

    /* ---------- 6. break 与 continue ---------- */
    int odd_sum = 0;
    for (int i = 1; i <= 20; i++) {
        if (i % 2 == 0)
            continue;               /* 跳过本次循环剩余部分 */
        if (i > 15)
            break;                  /* 直接结束整个循环 */
        odd_sum += i;               /* 1+3+5+7+9+11+13+15 = 64 */
    }
    printf("odd_sum = %d\n", odd_sum);

    /* ---------- 7. 嵌套循环：九九乘法表 ---------- */
    for (int r = 1; r <= 9; r++) {
        for (int c = 1; c <= r; c++) {
            printf("%d*%d=%-3d", c, r, r * c);
        }
        printf("\n");
    }

    /* ---------- 8. 综合案例：判断素数 ---------- */
    int num = 97, is_prime = 1;
    if (num < 2) is_prime = 0;
    for (int i = 2; i * i <= num; i++) {   /* 只需试到 sqrt(num) */
        if (num % i == 0) {
            is_prime = 0;
            break;
        }
    }
    printf("%d is %sprime\n", num, is_prime ? "" : "not ");

    return 0;
}
