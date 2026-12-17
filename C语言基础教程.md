# C 语言基础教程（含全部案例）

> 配套代码：`examples/` 目录下 8 个 `.c` 源文件，全部已在本机用 MSVC 编译器编译、运行验证通过。
> 建议读法：**先看知识点 → 打开对应 `.c` 文件 → 自己敲一遍 → 改数字/条件再跑一遍 → 做文末练习**。

### 怎么打开这套材料

- **看教程**：用 VSCode 打开 `C语言基础教程.md`，按 `Ctrl+K V` 打开 Markdown 预览（右侧实时渲染，练习答案的折叠块在预览里可点开）。
- **看代码**：同一个 VSCode 窗口里直接打开 `examples/` 下的 `.c` 文件，中文注释都能正常显示。
- **直接运行**：双击 `build/` 里的 `.exe` 就能看运行结果（`03_io.exe`、`04_control_flow.exe`、`07_project.exe` 需要键盘输入，按提示输入即可）。
- **想自己编译**：在本机 VSCode 装 C/C++ 插件，或打开 Developer Command Prompt for VS 执行 `cl /utf-8 文件名.c`；也可以用 Dev-C++ / Code::Blocks 打开 `.c` 文件按 F11 一键编译运行。

---

## 0. 怎么用这套材料

| 文件 | 对应章节 | 练什么 |
|---|---|---|
| `examples/00_hello.c` | 第 3 章 | 编译运行第一个程序 |
| `examples/01_types_variables.c` | 第 5.1–5.2 节 | 变量、常量、数据类型、sizeof |
| `examples/02_operators.c` | 第 5.3 节 | 算术 / 关系 / 逻辑 / 位运算 |
| `examples/03_io.c` | 第 5.4 节 | printf / scanf / getchar / putchar |
| `examples/04_control_flow.c` | 第 5.5 节 | if / switch / for / while / do-while |
| `examples/05_functions.c` | 第 6 章 | 定义调用、值传递、声明、递归 |
| `examples/06_arrays.c` | 第 7 章 | 一维 / 二维 / 字符串 / 数组传参 |
| `examples/07_project.c` | 第 8 章 | 全部知识点的综合小项目 |

本机已经编译好的 `.exe` 在 `build/` 目录里，可以直接双击运行（`03_io.exe` 和 `04_control_flow.exe` 需要键盘输入）。

---

## 1. C 语言的特点和应用场景【必学】

### 1.1 六个关键词

1. **贴近硬件**：C 常被称为"高级的低级语言"——既有高级语言的结构（函数、循环、数组），又能直接操作内存地址（指针）和位（位运算）。
2. **编译型**：源码必须先翻译成机器码（`.exe`）才能运行，所以执行效率高，但改一行代码要重新编译。
3. **过程式**：程序由一个个函数组成，靠"调用"组织逻辑，不像 Java/Python 那样以对象为中心。
4. **极简而自由**：标准库很小（ISO C 只有几十个标准头文件），语言本身几乎不做安全检查——自由度高，但也意味着**越界、内存泄漏全靠程序员自己负责**。
5. **可移植**：同一份 C 代码在 Windows / macOS / Linux 上稍作修改即可编译运行（但 `long` 等类型的字节数会随平台变，见 5.2）。
6. **长寿且底层通用**：1972 年诞生，至今仍是操作系统、嵌入式领域的主力语言。

### 1.2 典型应用场景

| 领域 | 为什么用 C |
|---|---|
| 操作系统内核 | Linux 内核、Windows 内核大量使用 C：需要直接管理内存、寄存器、中断 |
| 嵌入式 / 单片机 | STM32、Arduino（底层库）、汽车 ECU：内存以 KB 计，不能有垃圾回收和运行时开销 |
| 数据库 / 基础设施 | Redis、SQLite、Nginx、MySQL 核心：追求极致性能和资源可控 |
| 解释器与运行时 | CPython 的解释器、很多语言的虚拟机用 C 写 |
| 性能关键模块 | Python 的 numpy、AI 推理框架的算子层，底层常是 C/C++ |
| 教学 | 学 C 能真正理解内存、栈、指针，再学其他语言会"降维打击" |

> 适合你当前目标的路线：C 基础 → 指针与内存 → 数据结构（链表/树/哈希）→ 再回头看 C++ / Rust / 系统编程。做 AI 应用开发不一定要写 C，但懂 C 能看懂底层库的接口和报错。

---

## 2. 编译和运行流程【必学】

### 2.1 从 `.c` 到可执行的 `.exe`：四个阶段

```
hello.c  ──预处理──>  hello.i  ──编译──>  hello.s  ──汇编──>  hello.obj  ──链接──>  hello.exe
```

| 阶段 | 做什么 | GCC 命令 | 产物 |
|---|---|---|---|
| ① 预处理 | 展开 `#include`、替换 `#define`、处理 `#if` | `gcc -E hello.c -o hello.i` | 纯 C 文本文件 |
| ② 编译 | 把 C 翻译成汇编语言，同时做语法/类型检查 | `gcc -S hello.i -o hello.s` | 汇编文件 |
| ③ 汇编 | 把汇编翻译成机器指令（目标文件） | `gcc -c hello.s -o hello.o` | `.o`（Windows 是 `.obj`） |
| ④ 链接 | 把目标文件和标准库（如 `printf` 的实现）拼成可执行文件 | `gcc hello.o -o hello.exe` | `.exe` |

日常用一条命令搞定：`gcc hello.c -o hello` 然后 `./hello`（Windows 是 `hello.exe`）。

> **编译期错误 vs 运行期错误**
> - 少个分号、类型不匹配 → 编译期报错，最好解决，编译器会告诉你行号。
> - 除零、数组越界 → 常常编译通过，运行时崩溃或结果诡异，这类 bug 更危险。

### 2.2 本机实测环境说明

这台机器上有 **Visual Studio Build Tools（MSVC 14.44）**，我用它编译验证了所有案例。编辑器里点"运行"时，VS / Dev-C++ / Code::Blocks 会自动帮你完成上面四步，你不用手敲命令。想手动编译可以用：

```bash
# 从"Developer Command Prompt for VS"里执行（它自动配好环境变量）：
cl /utf-8 /W4 00_hello.c
```

---

## 3. Hello World 程序【必学】

打开 `examples/00_hello.c`：

```c
#include <stdio.h>          /* ① 包含标准输入输出头文件，printf 的声明在里面 */

int main(void)              /* ② 程序入口：操作系统从这里开始执行 */
{                           /* ③ 函数体开始 */
    printf("Hello, World!\n");  /* ④ 调用库函数输出一行文字；\n 是换行 */
    return 0;               /* ⑤ 返回 0 = 正常结束；非 0 = 异常 */
}                           /* ⑥ 函数体结束 */
```

运行结果：

```
Hello, World!
```

逐条要点：

- `main` 有且只有一个；写法 `int main(void)` 表示不接收参数。
- `#include` 是**预处理指令**，行尾不加分号；`<stdio.h>` 用尖括号表示从系统头文件目录找；自己写的头文件用 `"myhead.h"`。
- `printf` 的双引号里是**字符串字面量**；`\n` 是转义序列（换行），`\t` 是制表符，`\"` 表示输出一个双引号。
- 每条语句必须以分号 `;` 结尾；C 是**区分大小写**的，`Printf`、`MAIN` 都是错的。
- `return 0;` 给操作系统一个"成功"的信号，脚本里可以根据它判断程序是否正常退出。

新手最常犯的 4 个错误：写成 `printf(...)` 漏分号；写成中文引号 `“ ”`；漏掉 `#include <stdio.h>`；把 `main` 写成 `void main()`（非标准）。

---

## 4. 开发环境【必学】

### Windows

| 工具 | 适合谁 | 特点 |
|---|---|---|
| **Visual Studio 2022** | 想长期写 C/C++ 的 | 安装时勾选"使用 C++ 的桌面开发"；新建"空项目"→ 添加 `.cpp/.c` 文件 → 按 Ctrl+F5 运行（不调试）。功能最强，体积也最大。 |
| **Dev-C++** | 只想快速写课堂作业 | 轻量、一键编译运行、自带 MinGW-w64 GCC；缺点是更新慢、IDE 功能弱。 |
| **Code::Blocks** | 想要轻量但功能全一点 | 开源，自带 MinGW 的发行版可直接用；支持多文件工程、断点调试。 |

### macOS

- **Xcode**：App Store 安装 → 新建 Command Line Tool 项目 → 语言选 C → 点运行。自带 Clang 编译器。
- **CLion**：JetBrains 的 IDE，智能补全和重构强，需自己配 CMake + 编译器（可用 Xcode Command Line Tools：`xcode-select --install`），学生可免费申请许可证。

### Linux

- **GCC**：`sudo apt install build-essential`（Debian/Ubuntu），然后 `gcc hello.c -o hello && ./hello`。
- **Vim / Emacs**：终端里的编辑器。最低限度要知道 Vim 的 `i`（进入插入模式）、`Esc`（回普通模式）、`:wq`（保存退出）；Emacs 是 `C-x C-s` 保存、`C-x C-c` 退出。IDE 和编辑器只是工具，编译器才是核心。

### 在线编译器

- **C Playground**（如 [cplayground.com](https://cplayground.com)、[Compiler Explorer](https://godbolt.org)）：打开网页就能写，适合验证一小段语法、查看生成的汇编，不适合写多文件项目。

> 本教程的 `.c` 文件都是 UTF-8 编码、纯 ASCII 输出，在以上任何环境都能直接编译。

---

## 5. 基本语法【必学】

### 5.1 变量和常量

**变量 = 一块有名字、有类型、可改写的内存。**

```c
int age = 25;          /* 定义并初始化 */
float price = 9.9f;    /* float 字面量后建议加 f */
age = 26;              /* 赋值：覆盖旧值 */
```

命名规则：只能含字母、数字、下划线；不能以数字开头；不能和关键字（`int`、`if`、`return` 等）重名；区分大小写。推荐 `snake_case` 或 `camelCase`，名字要见义知意（`student_count` 好于 `n`）。

**常量的三种写法：**

```c
const int MAX_SCORE = 100;    /* 推荐：有类型，编译器会检查 */
#define PI 3.14159            /* 宏：预处理阶段纯文本替换，无类型 */
enum { MON = 1, TUE, WED };   /* 枚举常量：适合一组相关整数 */
```

> 不要写 `double pi = 3.14;` 再指望它是常量——变量就是变量。字面量 `100` 叫整型常量，`'A'` 叫字符常量，`"abc"` 叫字符串常量。

### 5.2 数据类型

| 类型 | 典型大小 | 格式符 | 说明 |
|---|---|---|---|
| `char` | 1 字节 | `%c` | 字符，本质是小整数（`'A'` = 65） |
| `short` | 2 字节 | `%hd` | 短整数 |
| `int` | 4 字节 | `%d` | 最常用整数，范围约 ±21 亿 |
| `long` | Windows 4 字节 / Linux 64 位 8 字节 | `%ld` | 平台相关 |
| `long long` | 8 字节 | `%lld` | 大整数 |
| `float` | 4 字节 | `%f`（scanf 用 `%f`） | 单精度浮点，约 6 位有效数字 |
| `double` | 8 字节 | `%f`（scanf 用 `%lf`） | 双精度浮点，约 15 位有效数字 |
| `_Bool` | 1 字节 | `%d` | 布尔，只有 0 / 1（`<stdbool.h>` 里可用 `bool`） |

**用 `sizeof` 查大小**（`examples/01_types_variables.c` 实测输出）：

```
sizeof(char)=1, short=2, int=4, long=4, long long=8
sizeof(float)=4, double=8
int range: [-2147483648, 2147483647]
```

注意 `long` 在 Windows 上是 4 字节、Linux 64 位上是 8 字节——写跨平台代码时不要假设它一定是 8 字节。

**三个必须记住的细节：**

1. **整数除法截断**：`7 / 2 == 3`，不是 3.5。想要小数，先转成浮点：`(double)7 / 2 == 3.5`。
2. **浮点精度**：`0.1f` 实际存的是 `0.10000000149011611938`，`0.1` 是 `0.10000000000000000555`。**永远不要用 `==` 比较浮点数**，应比较差值是否小于一个很小的阈值（如 `fabs(a-b) < 1e-6`）。
3. **溢出**：无符号数溢出会回绕——`UINT_MAX + 1 == 0`（实测）；有符号整数溢出是未定义行为（UB），编译器可能做奇怪优化，必须用范围检查来避免。

字符和整数可以互换：`'A' + 1 == 66`，`printf("%c", 66)` 输出 `B`。

### 5.3 运算符

| 类别 | 运算符 | 关键点 |
|---|---|---|
| 算术 | `+ - * / %` | `%` 只能用于整数；`-17 % 5 == -2`（符号跟被除数一致） |
| 自增自减 | `++ --` | 前置 `++i` 先加再用；后置 `i++` 先用再加 |
| 关系 | `> >= < <= == !=` | 结果是 `1`（真）或 `0`（假）；**`=` 是赋值，`==` 才是比较** |
| 逻辑 | `&& || !` | 短路求值：`n != 0 && 10/n > 1` 中，左边为假时右边不执行，不会除零 |
| 位运算 | `& | ^ ~ << >>` | 按二进制位操作：`12 & 10 == 8`（`1100 & 1010 = 1000`） |
| 赋值 | `= += -= *= /= %= &= \|= <<=` | `x += 5` 等价于 `x = x + 5` |
| 条件（三目） | `?:` | `int big = a > b ? a : b;` |
| 逗号 | `,` | 依次求值，取最后一个值；常见于 for 循环里写多个表达式 |

位运算实用技巧：

```c
(m >> bit) & 1        /* 取 m 的第 bit 位是 0 还是 1 */
m | (1 << 3)          /* 把第 3 位置 1 */
m & ~(1 << 3)         /* 把第 3 位清 0 */
m << 1                /* 左移一位 = 乘 2（无溢出前提下） */
```

优先级拿不准就**加括号**，不要靠记忆。经典坑：`if (x = 0)` 永远为假，写 `if (0 == x)` 可以让编译器帮你抓住写错等号的情况。

### 5.4 输入输出

**`printf`：把数据格式化输出**

```c
printf("[%d] [%5d] [%-5d] [%05d]\n", 42, 42, 42, 42);
/* 输出：[42] [   42] [42   ] [00042]   —— 5 是宽度，- 左对齐，0 补零 */
printf("%.2f\n", 3.14159);   /* 3.14：小数点后保留 2 位 */
printf("%e\n", 123456789.0); /* 1.234568e+08：科学计数法 */
printf("%%\n");              /* 输出一个百分号本身 */
```

常用格式符：`%d`（int）、`%ld`（long）、`%lld`（long long）、`%c`（char）、`%s`（字符串）、`%f`（float/double）、`%lf`（只在 `scanf` 读 double 时用）、`%x`（十六进制）、`%zu`（sizeof 的结果）。

**`scanf`：从键盘读取——变量前必须加 `&`（取地址）**

```c
scanf("%d %lf", &age, &score);     /* 输入：20 95.5 */
scanf("%19s", name);               /* 数组名本身就是地址，不加 &；限制长度防越界 */
if (scanf("%d", &n) != 1) { ... }  /* 返回成功读取的项数，可以用来做输入校验 */
```

`scanf` 的空白规则：格式串里的空格会吃掉任意数量的空白字符（含回车）；`%d`、`%lf`、`%s` 会自动跳过前导空白，但 **`%c` 不会**。所以读完数字再读字符必须写成 `scanf(" %c", &ch)`（百分号前加空格），否则读到的是上次留下的换行符——这是新手第一大坑。

**`getchar` / `putchar`：一次一个字符**

```c
int ch;                        /* 必须用 int：失败时返回 EOF(-1)，char 装不下 */
while ((ch = getchar()) != '\n' && ch != EOF) {
    if (ch >= 'a' && ch <= 'z') ch -= 'a' - 'A';   /* 小写转大写 */
    putchar(ch);
}
```

`examples/03_io.c` 实测（输入 `20 95.5` / `1 2 3` / `7 X` / `zhang` / `hello work`）：

```
age=20, score=95.5
read 3 items: sum=6
num=7, ch=X
hello, zhang!
HELLO WORK
```

> 字符串读取的坑：`scanf("%s", s)` 遇到空格就停，读不了带空格的整行。进阶做法用 `fgets(s, sizeof(s), stdin)`；**永远不要用 `gets()`**，它不检查长度，是经典缓冲区溢出漏洞。

### 5.5 控制流

**① `if` 分支**（代码见 `examples/04_control_flow.c`）

```c
if (score >= 90)      printf("A\n");
else if (score >= 80) printf("B\n");
else if (score >= 60) printf("C\n");
else                  printf("D\n");
```

条件从上往下判断，命中一个就跳过其余分支。单条语句可以省略 `{}`，但**建议永远加大括号**——以后加第二行语句时不容易出错。

**② `switch` 多分支**

```c
switch (choice) {
    case 1: printf("Start\n"); break;
    case 2: printf("Load\n");  break;
    case 0: printf("Exit\n");  break;
    default: printf("Unknown\n");
}
```

- `switch` 后面只能是**整型/字符型表达式**（不能是浮点数或字符串）。
- 每个 `case` 后通常要 `break`，否则会"穿透"继续执行下一个 case。
- 可以合并 case：`case 1: case 3: case 5: days = 31; break;`

**③ `for`——循环次数已知**

```c
for (int i = 1; i <= 100; i++)   /* 初始化; 继续条件; 每轮结束后执行 */
    sum += i;                    /* sum 1..100 = 5050 */
```

`for (int i = ...)` 里的 `i` 作用域只在循环中。`for(;;)` 是无限循环，用 `break` 退出。

**④ `while`——次数未知，先判断后执行**

```c
while (n != 0) { n /= 10; digits++; }   /* 90210 有 5 位 */
```

**⑤ `do-while`——至少执行一次，后判断**

```c
do {
    printf("menu > ");
    scanf("%d", &option);
} while (option != 0);
```

适合菜单、密码重试等"至少要让用户输一次"的场景。

**⑥ `break` / `continue`**

- `break`：跳出**当前这一层**循环（或 switch）。
- `continue`：跳过本轮剩余语句，直接进入下一轮。

**⑦ 嵌套循环：九九乘法表**

```c
for (int r = 1; r <= 9; r++)
    for (int c = 1; c <= r; c++)
        printf("%d*%d=%-3d", c, r, r * c);
```

外层控制行，内层控制列。`%-3d` 左对齐占 3 列，让表格整齐。

**⑧ 素数判断（把知识点串起来的小例子）**

```c
int is_prime = 1;
for (int i = 2; i * i <= num; i++) {   /* 只试到 sqrt(num) 就够了 */
    if (num % i == 0) { is_prime = 0; break; }
}
```

实测 `97 is prime`；把 `num` 改成 100 会得到 `100 is not prime`。

---

## 6. 函数【必学】（`examples/05_functions.c`）

### 6.1 定义与调用

```c
/* 返回值类型  函数名(形参列表) { 函数体 } */
int add(int a, int b)
{
    return a + b;
}

int s = add(3, 5);   /* 调用：s == 8 */
```

- `void` 函数表示没有返回值（如 `void print_menu(void)`），可以写 `return;` 提前结束，但不能返回值。
- `return` 一旦执行，函数立即结束，后面的语句不会执行。
- 一个 `.c` 文件里函数不能重名；大型项目会把函数声明放 `.h` 头文件、定义放 `.c` 文件。

### 6.2 参数传递：C 语言只有"值传递"

调用 `swap_wrong(x, y)` 时，形参 `a`、`b` 拿到的是 `x`、`y` 的**副本（拷贝）**。函数里交换副本，原变量纹丝不动。实测输出：

```
inside swap_wrong: a=2 b=1
after swap_wrong: x=1 y=2  (unchanged!)
```

> 想在函数里修改外部变量，必须传它的**地址**（指针）：`swap(&x, &y)`。这是下一阶段的核心内容。
> 但注意"数组作参数"是个特殊现象：传进来的虽然是地址（见 7.4），所以函数里改数组元素会真的改到原数组。

### 6.3 函数声明（原型）

编译器是"从上往下"读代码的。如果函数 `f` 定义在 `main` 后面，`main` 里直接调用会报错，因为编译器还没见过它。解决办法：在文件开头写**原型**：

```c
int factorial(int n);        /* 声明：只有签名 + 分号 */
int main(void) { ... factorial(5); ... }
int factorial(int n) { ... } /* 定义：有函数体 */
```

声明要和定义的**返回类型、参数类型、个数**完全一致。头文件（`.h`）里放的就是这些声明。

### 6.4 递归

递归 = 函数调用自己，必须具备两个要素：

1. **终止条件（base case）**：否则无限递归 → 栈溢出崩溃。
2. **规模缩小**：每次调用都用更小的输入，最终走到终止条件。

```c
int factorial(int n)
{
    if (n <= 1) return 1;              /* 终止条件 */
    return n * factorial(n - 1);       /* 规模缩小：n! = n × (n-1)! */
}
```

`factorial(3)` 的展开过程：

```
factorial(3) = 3 * factorial(2)
             = 3 * (2 * factorial(1))
             = 3 * (2 * 1) = 6
```

调用时一层层压栈，返回时一层层弹栈。实测：`5! = 120, 10! = 3628800`。

**递归的代价**：朴素递归斐波那契 `fib(n)` 会指数级重复计算（算 fib(5) 时 fib(3) 被算两次），n 到 40 就很慢——那种场景要改用循环（迭代）。递归适合树/图遍历、分治（快排、归并）这类天然递归结构。

### 6.5 变量的存储：局部 / 全局 / 静态局部

```c
void counter(void)
{
    static int calls = 0;   /* 只在第一次调用时初始化，之后值一直保留 */
    calls++;
    printf("counter called %d times\n", calls);
}
```

实测连续调用三次输出 1、2、3。普通局部变量每次调用函数都会重新创建、函数返回后销毁；全局变量在整个程序期间都存在，但容易被各处代码改乱，能不用就不用。

---

## 7. 数组【必学】（`examples/06_arrays.c`）

### 7.1 一维数组

```c
int scores[5] = {90, 85, 77, 100, 68};  /* 下标 0~4 */
int zeros[5] = {1, 2};                   /* 剩余元素自动补 0：1 2 0 0 0 */
```

要点：

- 长度必须是**常量表达式**：`int a[10];` 可以（C99 起也支持变长数组 `int a[n];`），但定义后长度不能变。
- 下标从 **0** 开始，所以长度为 `n` 的数组最后一个元素是 `a[n-1]`。
- `sizeof(scores) / sizeof(scores[0])` 可以算出元素个数（20 / 4 = 5）。
- **C 不检查越界！** `scores[5] = 0` 会写到数组外的内存，可能崩溃、可能被篡改数据，是安全漏洞的常见来源。
- 数组名在大多数表达式里会**退化成指向首元素的地址**（7.4 详解）。

### 7.2 二维数组

```c
int matrix[3][4] = {
    { 1,  2,  3,  4},
    { 5,  6,  7,  8},
    { 9, 10, 11, 12}
};
printf("%d\n", matrix[2][3]);   /* 12：第 3 行第 4 列 */
```

内存里是**按行连续存放**的：`matrix[i][j]` 的地址 = 基地址 + (i × 列数 + j) × 元素大小。所以遍历时**内层循环走列**（j）对缓存更友好。

转置打印实测输出：

```
   1   5   9
   2   6  10
   3   7  11
   4   8  12
```

### 7.3 字符数组与字符串

C 没有独立的字符串类型——**字符串就是末尾带 `'\0'`（ASCII 0）的字符数组**。

```c
char s1[] = "hello";                 /* sizeof=6：5 个字符 + 1 个 '\0' */
char s2[10] = {'h','i','\0'};        /* 手写时必须自己加 '\0' */
printf("%s\n", s1);                  /* strlen=5，不算 '\0' */
```

**字符串不能直接赋值、不能直接比较**：

```c
char dst[20];
strcpy(dst, s1);                 /* 拷贝（目标空间必须够大！） */
strcat(dst, " world");           /* 拼接 → "hello world" */
if (strcmp(s1, "hello") == 0)    /* 比较：返回 0 表示相等 */
    printf("equal? yes\n");
```

`strcmp("apple", "banana")` 返回 `-1`（负数表示前者按字典序更小）。用 `strcpy`/`strcat` 前必须确认目标数组容量，否则缓冲区溢出；更安全的版本是 `strncpy`/`strncat`（需 `<string.h>`）。

### 7.4 数组作为函数参数

```c
int sum_array(int arr[], int len)   /* arr 实际是指向首元素的指针 */
{
    int total = 0;
    for (int i = 0; i < len; i++) total += arr[i];
    return total;
}
```

三个必须理解的点：

1. **必须额外传长度**：函数里的 `sizeof(arr)` 得到的是**指针的大小**（8 字节），不是数组总字节数，所以算不出元素个数。
2. **函数里修改元素会改到原数组**：因为传的是地址，不是整块数组的拷贝。`bubble_sort(scores, 5)` 之后原数组确实变有序了（实测：`68 77 85 90 100`）。
3. **二维数组传参必须写列数**：`int matrix_sum(int m[][4], int rows)`——第一维可以省略，第二维不能省，因为编译器要靠列数算每个元素的地址。也可以用 `const` 修饰形参表示"我保证不修改"：`void print_scores(const int scores[], int n)`。

### 7.5 排序与查找（案例里用到的两个基础算法）

```c
/* 冒泡排序：相邻元素比较交换，每轮把最大的"浮"到末尾，O(n²) */
for (int i = 0; i < len - 1; i++)
    for (int j = 0; j < len - 1 - i; j++)
        if (arr[j] > arr[j+1]) { int t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t; }

/* 线性查找：从头到尾找，找到返回下标，找不到返回 -1，O(n) */
int search(const int a[], int n, int key) {
    for (int i = 0; i < n; i++) if (a[i] == key) return i;
    return -1;
}
```

---

## 8. 综合案例：学生成绩管理（`examples/07_project.c`）

把菜单（`do-while` + `switch`）、录入（`scanf` 校验）、统计（循环 + 函数）、排序、查找、等级统计串成一个完整小程序。

核心结构：

```c
do {
    打印菜单;
    scanf("%d", &choice);
    switch (choice) {
        case 1: n = input_scores(scores); break;
        case 2: print_scores(scores, n);  break;
        case 3: /* 平均分 / 最高 / 最低 */ break;
        case 4: sort_desc(scores, n);     break;
        case 5: /* 查找 */                 break;
        case 6: grade_report(scores, n);  break;
        case 0: break;
    }
} while (choice != 0);
```

实测一次完整交互（输入 3 个成绩：85、72、96）：

```
choice> how many students (1-100)> score #1 (0-100)> score #2 (0-100)> score #3 (0-100)>
choice> 85 72 96
choice> avg=84.33, max=96, min=72
choice> sorted.
choice> 96 85 72
choice> score to find> found at index 0
choice> A:1  B:1  C:1  D:0
choice> bye
```

值得学习的防御式编程细节：

- `scanf` 返回值不等于 1 时（用户输入了字母），清空输入缓冲区再继续，避免死循环。
- `(double)sum / n` 先转类型再做除法，避免整数除法丢小数。
- 录入时检查成绩范围 0–100，非法就要求重输。
- 用 `#define MAX_STUDENTS 100` 定义容量，改一处就能扩容。

---

## 9. 练习题（先自己做，再看答案）

1. 写程序：输入一个整数，判断它是奇数还是偶数，并判断能否被 3 整除。
2. 写程序：打印 1 到 100 中所有能被 7 整除的数，并求它们的和。
3. 写程序：输入 10 个整数存入数组，输出最大值、最小值、平均值（保留两位小数）。
4. 写函数 `int gcd(int a, int b)`，用欧几里得算法求最大公约数，在 `main` 中调用测试。
5. 写函数 `int count_char(const char *s, char c)`，统计字符 c 在字符串 s 中出现的次数（不用 `strlen`）。
6. 写程序：用二维数组打印 5 行杨辉三角（提示：`a[i][0] = a[i][i] = 1; a[i][j] = a[i-1][j-1] + a[i-1][j]`）。
7. 写递归函数 `int digit_sum(int n)`，求一个正整数各位数字之和（如 123 → 6）。
8. 找出 `examples/03_io.c` 中如果把 `scanf(" %c", &ch)` 改成 `scanf("%c", &ch)` 会发生什么，并解释原因。

<details>
<summary>👉 点击展开参考答案</summary>

**1.**
```c
int n; scanf("%d", &n);
printf("%s\n", n % 2 == 0 ? "even" : "odd");
printf("%s\n", n % 3 == 0 ? "divisible by 3" : "not divisible by 3");
```

**2.**
```c
int sum = 0;
for (int i = 7; i <= 100; i += 7) { printf("%d ", i); sum += i; }
printf("\nsum=%d\n", sum);   /* 7+14+...+98 = 735 */
```

**3.**
```c
int a[10];
for (int i = 0; i < 10; i++) scanf("%d", &a[i]);
int mx = a[0], mn = a[0], sum = 0;
for (int i = 0; i < 10; i++) {
    if (a[i] > mx) mx = a[i];
    if (a[i] < mn) mn = a[i];
    sum += a[i];
}
printf("max=%d min=%d avg=%.2f\n", mx, mn, (double)sum / 10);
```

**4.**
```c
int gcd(int a, int b) {
    while (b != 0) { int t = a % b; a = b; b = t; }
    return a;              /* gcd(12,18) = 6 */
}
```

**5.**
```c
int count_char(const char *s, char c) {
    int n = 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] == c) n++;
    return n;              /* count_char("banana", 'a') = 3 */
}
```

**6.**
```c
int a[5][5] = {0};
for (int i = 0; i < 5; i++) {
    a[i][0] = a[i][i] = 1;
    for (int j = 1; j < i; j++) a[i][j] = a[i-1][j-1] + a[i-1][j];
}
for (int i = 0; i < 5; i++) {
    for (int j = 0; j <= i; j++) printf("%4d", a[i][j]);
    printf("\n");
}
```

**7.**
```c
int digit_sum(int n) {
    if (n < 10) return n;              /* 终止条件 */
    return n % 10 + digit_sum(n / 10); /* 123 -> 3 + digit_sum(12) -> 6 */
}
```

**8.** `%c` 不会跳过空白字符。`scanf("%d", &num)` 读取数字后，输入缓冲区里还留着按下回车产生的 `'\n'`；紧接着的 `scanf("%c", &ch)` 会直接读到这个换行符，导致 `ch == '\n'` 而不是用户输入的字母。写成 `" %c"`（前面有空格）就能让 scanf 先吃掉所有空白字符，再读真正的字符。

</details>

---

## 10. 易错点清单 & 下一步

**易错点 Top 10**

1. `=` 与 `==` 混淆（if 里写 `if (x = 0)`）。
2. `scanf` 漏写 `&`（数组名除外）。
3. `%c` 前漏空格，读到残留的换行符。
4. 读 `double` 时 `printf` 用 `%f`、`scanf` 却写错成 `%f`（应 `%lf`）。
5. 整数除法丢小数：`7/2 == 3`。
6. 数组下标从 0 开始，越界访问 C 不报错。
7. 字符串漏了结尾 `'\0'`，或目标数组太小导致 `strcpy` 溢出。
8. 数组传参后误用 `sizeof(arr)` 求元素个数。
9. 递归忘记终止条件 → 栈溢出。
10. 期望值传递的 `swap` 能交换外部变量 → 必须用指针。

**掌握本教程后，下一步按这个顺序学：**

> 指针与地址 → 动态内存分配（malloc/free）→ 结构体 → 文件读写 → 链表/栈/队列/排序查找 → 多文件工程与 Makefile → 简单项目（通讯录、学生管理系统进阶版）

**自检标准**：不看答案能独立写出第 9 节的 8 道题、能把 `07_project.c` 自己从头敲一遍并跑通，就算真正掌握了这些基础。
