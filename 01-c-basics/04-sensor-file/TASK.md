# 练习 04：文件读取

本目录 main.c 是已完成函数拆分版的副本。本轮只改新目录 main，旧练习保留。
data.txt 是教学模拟数据，不是真实设备协议。

## 当前唯一任务：04A 打开、逐行显示、关闭

先不做字符串解析、数组存储或统计，保留已有类型和函数用于下一步。
自己重写 main：以只读方式打开 data.txt，检查是否成功；用 char line[256] 接收每次读取的一行，循环显示；处理读取错误并关闭文件。

新接口与必要含义：

    FILE *fp = fopen("data.txt", "r");

FILE 是标准库文件流类型，不需要理解内部结构。r 表示只读，成功返回流指针，失败返回 NULL。失败时可用 perror("data.txt") 输出原因，再 return 1；不能继续使用 NULL。

    char line[256];
    fgets(line, sizeof(line), fp)

fgets 最多读取缓冲区容量减一的字符，成功时补字符串结束符并返回 line，没读到字符而到达结尾或出错时返回 NULL。读到换行通常保留它，因此显示用 printf("%s", line)，不要再额外加换行。
循环可以用 fgets(...) != NULL 作条件；读完用 ferror(fp) 区分读取错误与正常结尾（不为 0 表示读取错误），关闭用 fclose(fp)。先保存读取错误状态再关闭，关闭后不要访问 fp。
本阶段使用短行样例，任意长行的分段检测以后再加，不声称已支持任意长度输入。

重要：data.txt 的相对路径取决于运行时终端工作目录，不取决于 main.c 的位置。先在 PowerShell cd 到本练习目录再运行。VS Code 调试默认目录可能是学习根目录。

预期：逐行原样输出 data.txt 中五行；文件打不开时显示错误并退出。不能靠把五行写死在 printf 中实现。

编译运行：

    cd D:\work\xs-learning\01-c-basics\04-sensor-file
    gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -g main.c -o sensor_file.exe
    .\sensor_file.exe

## 后续任务（现在不同时做）

04B：用 sscanf 从 line 解析四个字段，区分格式错误与字段值无效。
04C：存入有容量上限的结构体数组，检查越界，再复用 calculate_stats。
逐步补全空文件、坏行、容量耗尽和超长行处理，不直接把所有功能交给 AI 生成。

## 当前任务已推进到 04B：解析一行

04A 已编译运行确认，输出与原数据五行相同。继续编辑同目录 main.c。

自行实现函数：

    int parse_reading(const char *line, SensorReading *out)

用 sscanf 从 line 中按 %lf %d %d %d 解析，目标地址为 out 各成员的地址；四项赋值成功返回 1，否则返回 0。
const char *line 为只读输入；SensorReading *out 为可写输出，允许写入调用者的结构体。
main 在每次 fgets 成功后准备 SensorReading reading = {0}，调用 parse_reading(line, &reading)。成功则调用 judge_sensor(&reading) 输出状态，失败则提示格式错误，继续读下一行；失败后不能使用部分解析结果。
不要在 parse_reading 里打印，也不要在解析函数中判断负风速等业务规则。

注意区分：3.5 90 200 1 是解析成功且 OK；-1 90 200 1 是解析成功但 INVALID；abc 90 200 1 是解析失败。
本阶段只要求成功解析前四项；尾随额外内容检测、数值溢出、超长行留给后续，不把该版本称为严格通用解析器。
先不保存数组、不做统计。核心实现由用户完成。
