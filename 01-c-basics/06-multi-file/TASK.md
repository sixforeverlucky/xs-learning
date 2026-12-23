# 练习 06：声明、定义与多文件编译

main.c 是用户完成的单文件版副本，旧练习 05 保留。请用户自己搬移已有代码，不重写算法。

## 当前主要任务

将一个 main.c 拆为三个文件：

- sensor.h：SensorReading 和 SensorStats 两个类型定义，五个函数的声明。
- sensor.c：judge_sensor、calculate_stats、parse_reading、load_readings、write_stats 的完整定义；包含 sensor.h、stdio.h、string.h。
- main.c：只保留 main 函数，包含 sensor.h 和 stdio.h。

函数声明是函数头后接分号，没有函数体；函数定义包含大括号和函数体。
类型必须先定义再用于声明。sensor.h 自己包含 stddef.h，以提供 size_t。
两份 .c 都包含 sensor.h，不要在两份 .c 各复制类型定义，也不要 include sensor.c。

头文件防重复包含：

    #ifndef SENSOR_H
    #define SENSOR_H
    /* 类型定义和函数声明放在这里 */
    #endif

每份 .c 经预处理后分别编译，最后由链接器把函数调用和实现连接起来。
头文件提供声明，但不会自动编译 sensor.c；必须把两个 .c 都交给 GCC。

编译命令：

    gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -finput-charset=UTF-8 -fexec-charset=UTF-8 -g main.c sensor.c -o sensor_report.exe

运行：

    .\sensor_report.exe data.txt report.txt

目标：输出和报告保持不变；能解释声明与定义的区别，以及为何只编译 main.c 会出现链接问题。
先完成拆分，再由助手检查编译与运行。暂不引入 CMake、复杂目录层次或新的业务功能。
