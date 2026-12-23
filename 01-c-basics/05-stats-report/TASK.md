# 练习 05：统计报告写入文件

只修改本目录 main.c，练习 04 保留。当前 main.c 是用户已完成版的副本，写报告核心逻辑尚未实现。

## 目标

运行 sensor_report.exe data.txt report.txt，读取数据并将统计结果写入 report.txt。保留原有统计规则和终端输出即可。
argc 应为 3，argv[1] 为输入路径，argv[2] 为输出路径；参数错误提示更新为两个文件路径。

自行实现：

    int write_stats(const char *path, const SensorStats *stats)

函数职责：只负责打开报告文件、写统计结果、关闭并返回状态；不重新加载原数据或重新统计。
成功返回 0，失败返回非零，main 检查返回值后才提示写入成功。

新语法：

    FILE *fp = fopen(path, "w");
    fprintf(fp, "可用条数: %d\n", stats->ok_count);

w 为写入模式，文件不存在时创建，存在时清空原内容。本练习输入 data.txt 与输出 report.txt 使用不同文件。
fprintf 与 printf 格式规则相同，新增的第一个参数指定目标文件流；返回负数表示输出错误。
stats 是 const 结构体指针，用 -> 读取成员，不修改统计数据。

流程由用户组织：
1. fopen 检查 NULL。
2. stats->ok_count 大于 0 时写条数、平均、最大；否则写“无可用数据”，不除零。
3. 检查写入错误。可以检查各次 fprintf 的返回值，也可以在写完后、关闭前检查 ferror；检测到错误仍要关闭文件。
4. fclose 也可能因缓冲区内容写出失败而失败，必须检查其返回值（成功 0，失败 EOF）。调用过 fclose 后不再使用或重复关闭该流。
5. 确认没有写入或关闭错误才返回 0。

当前样例报告：

    可用条数: 3
    平均风速: 7.17
    最大风速: 10.00

注意：成功执行 fopen 不代表后面写入一定成功；返回“成功”需考虑写出与关闭。

编译：

    gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -finput-charset=UTF-8 -fexec-charset=UTF-8 -g main.c -o sensor_report.exe

在当前练习目录运行：

    .\sensor_report.exe data.txt report.txt

用 VS Code 打开 report.txt，文件编码按 UTF-8 读取。
终端中文已通过 [Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false) 修复，必要时只在对应会话设置，不更改系统全局配置。

完成标准：报告内容正确；无可用数据有说明；输出路径打不开时失败退出；main 不误报成功。用户实现后由助手验证。
