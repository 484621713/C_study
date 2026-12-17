/*
 * 07_project.c —— 综合案例：学生成绩管理小程序
 *
 * 把前面所有知识点串起来：变量、循环、分支、函数、一维数组、输入输出。
 * 菜单循环运行，直到用户选择退出。
 */
#include <stdio.h>

#define MAX_STUDENTS 100        /* 宏常量：数组容量 */

/* ---------- 函数声明 ---------- */
int  input_scores(int scores[]);
void print_scores(const int scores[], int n);
double average(const int scores[], int n);
void sort_desc(int scores[], int n);
int  search(const int scores[], int n, int key);
void grade_report(const int scores[], int n);

int main(void)
{
    int scores[MAX_STUDENTS];
    int n = 0;                  /* 当前实际人数 */
    int choice;

    do {
        printf("\n===== Student Score Manager =====\n");
        printf("1) Input scores\n");
        printf("2) Show scores\n");
        printf("3) Average / Max / Min\n");
        printf("4) Sort (descending)\n");
        printf("5) Search a score\n");
        printf("6) Grade report\n");
        printf("0) Quit\n");
        printf("choice> ");

        /* 防御式编程：读不到整数就清空输入缓冲区，避免死循环 */
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Please enter a number.\n");
            continue;
        }

        if (choice != 0 && choice != 1 && n == 0) {
            printf("No data yet. Choose 1 first.\n");
            continue;
        }

        switch (choice) {
            case 1:
                n = input_scores(scores);
                break;
            case 2:
                print_scores(scores, n);
                break;
            case 3: {
                int max = scores[0], min = scores[0];
                for (int i = 1; i < n; i++) {
                    if (scores[i] > max) max = scores[i];
                    if (scores[i] < min) min = scores[i];
                }
                printf("avg=%.2f, max=%d, min=%d\n", average(scores, n), max, min);
                break;
            }
            case 4:
                sort_desc(scores, n);
                printf("sorted.\n");
                break;
            case 5: {
                int key;
                printf("score to find> ");
                if (scanf("%d", &key) == 1) {
                    int idx = search(scores, n, key);
                    if (idx >= 0)
                        printf("found at index %d\n", idx);
                    else
                        printf("not found\n");
                }
                break;
            }
            case 6:
                grade_report(scores, n);
                break;
            case 0:
                printf("bye\n");
                break;
            default:
                printf("invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}

/* 录入成绩，返回录入的人数；越界成绩被拒绝并要求重输 */
int input_scores(int scores[])
{
    int n;
    printf("how many students (1-%d)> ", MAX_STUDENTS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_STUDENTS) {
        printf("invalid count\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        do {
            printf("score #%d (0-100)> ", i + 1);
            if (scanf("%d", &scores[i]) != 1)      /* 输入了非数字 */
                return i;
        } while (scores[i] < 0 || scores[i] > 100);
    }
    return n;
}

void print_scores(const int scores[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", scores[i]);
    printf("\n");
}

double average(const int scores[], int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += scores[i];
    return (double)sum / n;     /* 先转 double 再除，否则是整数除法 */
}

/* 选择排序：每一轮从剩余元素里挑最大的放到前面 */
void sort_desc(int scores[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++)
            if (scores[j] > scores[max_idx])
                max_idx = j;
        if (max_idx != i) {
            int tmp = scores[i];
            scores[i] = scores[max_idx];
            scores[max_idx] = tmp;
        }
    }
}

/* 线性查找：找到返回下标，找不到返回 -1 */
int search(const int scores[], int n, int key)
{
    for (int i = 0; i < n; i++)
        if (scores[i] == key)
            return i;
    return -1;
}

/* 统计各等级人数 */
void grade_report(const int scores[], int n)
{
    int a = 0, b = 0, c = 0, d = 0;
    for (int i = 0; i < n; i++) {
        if      (scores[i] >= 90) a++;
        else if (scores[i] >= 80) b++;
        else if (scores[i] >= 60) c++;
        else                      d++;
    }
    printf("A:%d  B:%d  C:%d  D:%d\n", a, b, c, d);
}
