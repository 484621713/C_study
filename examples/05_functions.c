/*
 * 05_functions.c —— 函数：定义、调用、值传递、声明、递归
 */
#include <stdio.h>

/* ---------- 函数声明（原型）：告诉编译器"后面有这个函数，长这样" ---------- */
int  add(int a, int b);
int  factorial(int n);
void swap_wrong(int a, int b);
void counter(void);

/* ---------- 函数定义 ---------- */
/* 返回值类型  函数名(参数列表) { 函数体 } */
int add(int a, int b)
{
    return a + b;              /* return 把结果交还给调用者，并结束函数 */
}

/* 递归：函数自己调用自己。必须有两要素——(1) 终止条件 (2) 规模缩小 */
int factorial(int n)
{
    if (n <= 1)                /* (1) 终止条件：没有它就会无限递归直到栈溢出 */
        return 1;
    return n * factorial(n - 1);   /* (2) 问题规模缩小：n! = n * (n-1!) */
}

/* 值传递：形参 a、b 是实参的"复印件"，函数内交换复印件不影响原件 */
void swap_wrong(int a, int b)
{
    int tmp = a;
    a = b;
    b = tmp;
    printf("inside swap_wrong: a=%d b=%d\n", a, b);
}

/* 静态局部变量：只在第一次进入函数时初始化，函数退出后值仍保留 */
void counter(void)
{
    static int calls = 0;      /* 普通局部变量每次都会重新初始化为 0 */
    calls++;
    printf("counter called %d times\n", calls);
}

int main(void)
{
    /* ---------- 1. 调用函数 ---------- */
    int s = add(3, 5);         /* 实参 3、5 被拷贝给形参 a、b */
    printf("add(3, 5) = %d\n", s);

    /* ---------- 2. 值传递的"失效"演示 ---------- */
    int x = 1, y = 2;
    swap_wrong(x, y);
    printf("after swap_wrong: x=%d y=%d  (unchanged!)\n", x, y);
    /* 想真正交换，需要传"地址"：swap(&x, &y)，这是指针章节的内容 */

    /* ---------- 3. 递归 ---------- */
    printf("5! = %d, 10! = %d\n", factorial(5), factorial(10));

    /* 递归展开过程（以 3! 为例）：
     *   factorial(3) = 3 * factorial(2)
     *                = 3 * (2 * factorial(1))
     *                = 3 * (2 * 1)
     *                = 6
     * 调用是"一层层压入栈"，返回时"一层层弹出栈"。
     */

    /* 递归的代价：斐波那契数列的朴素递归有大量重复计算 */
    /* fib(5) 会重复计算 fib(3) 两次、fib(2) 三次……n 稍大就会指数爆炸 */

    /* ---------- 4. 静态局部变量 ---------- */
    counter();
    counter();
    counter();

    return 0;
}
