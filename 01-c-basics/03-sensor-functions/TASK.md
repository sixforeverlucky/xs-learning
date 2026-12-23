# 练习 03：数组作为参数，结构体作为返回值

本目录 main.c 是练习 02 的用户实现副本。保留旧练习，核心改写由用户完成。

目标：将统计逻辑抽为独立函数，计算与打印分开。统计条件仍为 OK 或 HIGH_WIND。

定义统计结果类型（放在使用它的函数之前）：

    typedef struct {
        size_t usable_count;
        double sum_wind_speed;
        double max_wind_speed;
    } SensorStats;

实现接口：

    SensorStats calculate_stats(const SensorReading *readings, size_t count)

readings 指向数组的第一个元素，通过 readings[i] 访问各元素；count 由调用者提供。
不要在这个函数里用 sizeof(readings) 计算原数组长度，因为这里 readings 是指针。

函数内创建 SensorStats stats = {0}，遍历 count 条数据，复用 judge_sensor 与 strcmp；仅累计，不打印；最后 return stats。
与返回局部变量地址不同，返回结构体值是允许的，调用者获得该值，不需要动态分配。

main 中保留逐条显示状态的循环；用 SensorStats stats = calculate_stats(readings, count) 接收统计结果，再统一打印。
usable_count 用 %zu；平均值通过 sum_wind_speed / usable_count 计算，但先判断数量大于 0。没有可用数据时输出说明。

完成标准：原五条状态和统计结果不变（3、7.17、10.00）；统计函数不含 printf；统计变量不使用全局变量；不返回局部变量地址。
后续由助手验证无可用数据与 count 为 0 的边界，不要求用户反复手动执行同类样例。

工具链兼容提示：当前 MinGW 默认格式检查对标准 %zu 给出警告。已验证可使用 gcc -std=c11 -Wall -Wextra -D__USE_MINGW_ANSI_STDIO=1 -g main.c -o sensor_functions.exe，无须把标准格式改为 Windows 专有格式。若用户 IDE 本来没有这个警告，不必修改 IDE 配置。

