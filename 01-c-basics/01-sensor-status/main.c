#include <stdio.h>

typedef struct {
    double wind_speed;
    int direction;
    int age_ms;
    int valid;
} SensorReading;

const char *judge_sensor(const SensorReading *reading)
{
    /* TODO: implement the rules in TASK.md. */
    (void)reading;
    return "TODO";
}

int main(void)
{
    SensorReading reading = {0};
    printf("Enter wind_speed direction age_ms valid:\n");
    if (scanf("%lf %d %d %d", &reading.wind_speed,
              &reading.direction, &reading.age_ms, &reading.valid) != 4) {
        fprintf(stderr, "INPUT_ERROR\n");
        return 1;
    }
    printf("%s\n", judge_sensor(&reading));
    return 0;
}
