# C 基础知识笔记

本笔记整理练习中已经讲解和使用的概念。能查阅和看懂不代表已经独立熟练。

## 结构体、变量与指针

SensorReading 是一个类型名，SensorReading reading 创建一个对象。结构体把一次读数的相关字段放在一起。

```c
reading.valid      // 对象的成员
&reading           // 对象地址
p->valid           // 指针指向的对象的成员
(*p).valid         // 与 p->valid 等价
```

声明中的 `SensorReading *p` 表示 p 是指针；表达式中的 `*p` 是解引用。不能只凭出现星号就解释为“读取内容”。

`const SensorReading *p` 表示不能通过 p 修改所指对象，不是令整个对象永远不可修改。`const char *` 可用于接收只读状态字符串地址。

## 函数与返回值

函数声明告诉编译器参数和返回值类型，末尾分号；函数定义提供实际执行代码。

```c
int parse_reading(const char *line, SensorReading *out);
```

输入 line 不应被改动，输出 out 用来写入调用者对象。调用时传 `&reading`，函数内向 `out->成员` 赋值。

`return` 立刻结束当前函数，不只是离开最近的 if。`break` 只跳出最近一层循环或 switch。

当前约定不能混用：parse_reading 返回 sscanf 的转换项数，调用处检查 4；load_readings 和 write_stats 成功为 0、失败非零。比较表达式 `n == 4` 才是 0/1 结果。

局部结构体可按值返回，调用者获得其值；不能返回已经失效的局部对象地址。后者会在生命周期学习中继续展开。

## 数组、长度与容量

```c
SensorReading readings[100];
size_t capacity = sizeof(readings) / sizeof(readings[0]);
size_t count = 0;
```

capacity 是存储上限，count 是实际读入量。先验证 count < capacity，再写 readings[count]。数组元素进行结构体赋值会复制值。

数组表达式在多数场景会转换成首元素指针。参数 `const SensorReading *readings` 接收指针，函数里 sizeof(readings) 是指针大小，不是调用者数组总大小。数组长度/容量要另传。

size_t 常用于大小和数量，printf 对应 `%zu`。不要把未初始化的容量位置一起传给统计函数。

## 字符串与比较

C 字符串以 `\0` 结束。`\n` 表示换行；二者作用不同。

```c
strcmp(status, "OK") == 0
```

表示字符串内容相同。strcmp 返回 0 表示相同，不相同的返回值可能为正或负；不是所有函数都用非零表示成功。字符串的 `==` 比较指针值，不能替代内容比较。

## 读取、解析、判断是三个步骤

```text
fgets：文件文字 → line 数组
sscanf：line 字符串 → 数字字段
judge_sensor：数字字段 → 业务状态
```

fgets 最多读取容量减一个字符并补 `\0`，遇到换行通常连同换行一起存入。无内容可读且遇到末尾或错误时返回 NULL。长行可能分段，不能把每次成功都自动视为完整的一行。

sscanf 成功赋值了几项，就返回几；不是字符数。`3.5 abc` 在第一个浮点数后失败，通常返回 1。当前仅检查四项转换，不额外排除四项后的多余内容；因此不声称严格验证整行格式。

## 文件流与错误处理

FILE * 是标准库文件流操作入口，不是文件内容。fopen 的 r 模式用于读取，w 模式创建或清空输出文件，a 用于追加。

- fopen 失败返回 NULL，不能继续读取或关闭这个空指针。
- fgets 循环退出后、关闭前检查 ferror，区分文件流错误与正常结束。
- fprintf 将格式化内容写到指定流，printf 默认写标准输出。
- fclose 返回 0 表示成功，EOF 表示失败；不论结果如何都不能再次使用或重复关闭该流。
- 错误路径也要安排释放已打开的文件流，同一条实际执行路径关闭一次。

perror 根据 errno 输出原因，不会自行检测操作成败；ferror 查询流错误标记，不打印原因。两者状态不保证一直对应，错误信息应及时报告。

## 命令行参数与路径

`main(int argc, char *argv[])` 接收参数，argv 的每项指向一个参数字符串。argv[0] 是启动名或路径，输入与输出两个路径对应 argc 为 3。

必须检查数量再使用 argv[1]、argv[2]。参数是文字，不自动变成数字。含空格路径用命令行引号包住。

相对路径取决于运行工作目录，不是 main.c 的位置。绝对路径能指定固定文件，但跨目录或机器复用不方便，所以通过 argv 传路径。

## 预处理、编译和链接

```text
#include 展开与宏处理
    ↓
main.c → main.o
sensor.c → sensor.o
    ↓ 链接
sensor_report.exe
```

sensor.h 定义类型和声明接口，两个 .c 分别包含它。保护宏使用合法标识符 SENSOR_H，不写成 SENSOR.H。

有声明不代表实现已经加入程序；GCC 命令必须包含 main.c 和 sensor.c。只编译 main.c 后链接，可能出现 undefined reference。

修改源码后要保存并重新编译；只改数据文件可以直接再次运行。当前学习环境已遇到“标签页改错、源码未保存、exe 名字不一致”等问题，排错时先核对实际文件与命令。
