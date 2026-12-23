#include <stdio.h>
#include <string.h>

typedef struct
{
    double wind_speed;
    int direction;
    int age_ms;
    int valid;
} SensorReading;

const char *judge_sensor(const SensorReading *reading)
{
    if (reading->valid != 1 ||
        reading->wind_speed < 0 ||
        reading->direction < 0 ||
        reading->direction >= 360 ||
        reading->age_ms < 0)
    {
        return "INVALID";
    }
    if (reading->age_ms > 1000)
    {
        return "STALE";
    }
    if (reading->wind_speed >= 10)
    {
        return "HIGH_WIND";
    }
    return "OK";
}

typedef struct{
    int ok_count;
    double sum_wind_speed;
    double max_wind_speed;
} SensorStats;

SensorStats calculate_stats(const SensorReading *readings, size_t count){
    SensorStats stats = {0, 0.0, 0.0};
    for (size_t i = 0; i < count; i++)
    {
        const char *status = judge_sensor(&readings[i]);
        if(strcmp(status, "OK") == 0 || strcmp(status, "HIGH_WIND") == 0){
            stats.ok_count++;
            stats.sum_wind_speed += readings[i].wind_speed;
            if (readings[i].wind_speed > stats.max_wind_speed) {
                stats.max_wind_speed = readings[i].wind_speed;
            }
        }
    }
    return stats;
}

int main(void)
{
    SensorReading readings[] = {
    {3.5, 90, 200, 1},
    {10, 180, 200, 1},
    {4, 270, 1001, 1},
    {-1, 90, 200, 1},
    {8, 0, 0, 1}
    };
    size_t count = sizeof(readings) / sizeof(readings[0]);
    for (size_t i = 0; i < count; i++) {
    printf("%zu: %s\n", i + 1, judge_sensor(&readings[i]));
}
    SensorStats stats = calculate_stats(readings, count);
     if (stats.ok_count > 0) {
        printf("可用条数: %d\n", stats.ok_count);
        printf("平均风速: %.2f\n", stats.sum_wind_speed / stats.ok_count);
        printf("最大风速: %.2f\n", stats.max_wind_speed);
    }else{
        printf("无可用数据\n");
    }
    }

