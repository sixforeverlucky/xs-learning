# 练习 01：传感器数据状态判断

教学模拟输入，不是真实设备协议；不需要连接 Nano。

## 先做的事

环境通过后，自己补全 main.c 的 judge_sensor。第一天先实现正常与无效两类，之后再补其他规则。
函数、结构体或指针看不懂时先问对应概念，不要求 AI 直接补完全部代码。

输入四个字段：wind_speed direction age_ms valid，分别为风速（米/秒）、风向（度）、数据距今时间（毫秒）和有效标记（0/1）。
例如：3.5 90 200 1。

## 最终判断规则（从上到下优先）

1. valid 不为 0/1，风速小于 0，方向不在 [0,360)，或时间小于 0：INVALID。
2. valid 为 0：INVALID。
3. age_ms 大于 1000：STALE（等于 1000 不过期）。
4. wind_speed 大于等于 10：HIGH_WIND。
5. 其余：OK。

只要求有限数值输入；NaN、无穷大与整数溢出暂不处理。

## 编译与运行

终端先进入本练习目录：

    cd D:\work\xs-learning\01-c-basics\01-sensor-status
    gcc -std=c11 -Wall -Wextra -g main.c -o sensor_status.exe
    .\sensor_status.exe

逐条执行。若 gcc 无法启动，先处理环境，不反复修改源码。
运行后输入一行数据按回车；骨架输出 TODO 表示函数未完成。

| 输入 | 预期 |
| --- | --- |
| 3.5 90 200 1 | OK |
| 3.5 90 200 0 | INVALID |
| 3.5 90 1001 1 | STALE |
| 10 90 200 1 | HIGH_WIND |
| 10 90 1001 1 | STALE |
| 3.5 90 1000 1 | OK |
| -1 90 200 1 | INVALID |
| 3.5 360 200 1 | INVALID |

## 完成标准

全部样例符合规则；能解释判断顺序、scanf 返回值与取地址、结构体和指针参数。
隔天不看答案重写核心函数，再把过期阈值改为 2000，解释边界变化。
