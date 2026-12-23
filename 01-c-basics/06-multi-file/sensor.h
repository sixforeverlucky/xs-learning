#ifndef SENSOR_H
#define SENSOR_H
#include<stddef.h>

typedef struct
{
    double wind_speed;
    int direction;
    int age_ms;
    int valid;
} SensorReading;

typedef struct{
    int ok_count;
    double sum_wind_speed;
    double max_wind_speed;
} SensorStats;
const char *judge_sensor(const SensorReading *reading);
SensorStats calculate_stats(const SensorReading *readings, size_t count);
int parse_reading(const char *line, SensorReading *out);
int load_readings(const char *path,SensorReading *readings,size_t capacity,size_t *out_count);
int write_stats(const char *path, const SensorStats *stats);

#endif