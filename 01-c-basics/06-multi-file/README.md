# 06｜头文件、分别编译与链接

状态：主要任务已在辅导下完成；本页为自学过程整理，不表示所有知识都已独立熟练。

## 学习目标

把完整工具拆成 sensor.h、sensor.c、main.c，保持原有输出。

## 本节接触的知识

函数声明与定义；头文件保护；类型共享；翻译单元；目标文件与链接。

## 实现与规则

sensor.h 放两种类型及五个声明；sensor.c 放实现；main.c 放入口。

## 实际出现过的问题

SENSOR.H 不是合法保护宏写法；sensor.h 拼成 sensors.h；.c 内保留重复类型定义。

修正过程可对照 [阶段学习记录](../../notes/学习记录.md) 和 [问题与排错记录](../../notes/问题与排错记录.md)。

## 代码与任务

- [本节 main.c](main.c)
- [练习要求](TASK.md)
- [验证或当时输出证据](../../notes/练习06多文件验证.md)

早期目录中的源码可能经过后续辅导继续迭代，不能机械地把当前文件内容当成本节最初状态。最新完整工具见 [练习 06](../06-multi-file/README.md)。

## 我还需要巩固

能看懂现有实现后，还要在后续新需求中独立选择参数、检查边界和解释生命周期；通过几个样例不代表通用输入都能正确处理。

## 三个文件的分工

| 文件 | 内容 |
| --- | --- |
| [sensor.h](sensor.h) | SensorReading、SensorStats 与五个函数声明 |
| [sensor.c](sensor.c) | 判断、统计、解析、加载和写报告的实现 |
| [main.c](main.c) | 参数检查、组织调用和处理返回状态 |

## 编译与运行

在本目录运行：

```powershell
gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -finput-charset=UTF-8 -fexec-charset=UTF-8 -g main.c sensor.c -o sensor_report.exe
.\sensor_report.exe data.txt report.txt
```

[data.txt](data.txt) 中原五条数据的统计结果是可用 3 条、平均 7.17、最大 10.00。报告由运行生成，不依赖仓库预放的 report.txt。

当前边界：未完整处理长行、额外尾随字段与数值溢出；关闭失败等真实 I/O 场景没有模拟。当前只验证 Windows/MinGW 环境。
