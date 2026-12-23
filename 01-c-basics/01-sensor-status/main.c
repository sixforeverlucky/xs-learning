#include <stdio.h>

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

int main(void)
{
    SensorReading reading = {0};
    while (1)
    {
        printf("Enter wind_speed direction age_ms valid:\n");
        if (scanf("%lf %d %d %d", &reading.wind_speed,
                  &reading.direction, &reading.age_ms, &reading.valid) != 4)
        {
            fprintf(stderr, "INPUT_ERROR\n");
            return 1;
        }
        printf("%s\n", judge_sensor(&reading));
    }
   
}
