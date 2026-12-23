#include <stdio.h>
#include <string.h>
#include"sensor.h"
int main(int argc, char *argv[])
{
    if(argc != 3){
        printf("Usage: %s <data_file_path> <report_file_path>\n", argv[0]);
        return 1;
    }
    SensorReading readings[100];
    size_t count = 0;
    int result = load_readings(argv[1], readings, 100, &count);
    if (result != 0) {
        return 1;
    }
    SensorStats stats = calculate_stats(readings, count);
    int w_result=write_stats(argv[2],&stats);
    if(w_result!=0){
        return 1;
       }

}

