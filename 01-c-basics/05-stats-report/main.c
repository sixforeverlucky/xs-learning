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
int parse_reading(const char *line, SensorReading *out){
    int n = sscanf(line,"%lf %d %d %d",&out->wind_speed,&out->direction,&out->age_ms,&out->valid);
    return n;
}

int load_readings(const char *path,SensorReading *readings,size_t capacity,size_t *out_count){
    FILE *fp=fopen(path,"r");
    if (fp == NULL) {
    perror("data.txt");
    return 1;
}
    char line[256];
    *out_count = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
        SensorReading reading = {0};
        int success = parse_reading(line, &reading);
        if(success==4){
            if(*out_count<capacity){
                readings[*out_count]=reading;
                printf("%s\n",judge_sensor(&reading));
                (*out_count)++;
            }else{
                printf("空间已满！");
                fclose(fp);
                return 1;//空间已满 加载失败
            }
        }else{
            printf("格式错误\n！");
        }
    }
    if(ferror(fp) != 0){
        perror("读取文件错误");
        fclose(fp);
        return 1;
    }
    fclose(fp);
    return 0;//正常读完 加载成功
}

int write_stats(const char *path, const SensorStats *stats){
    FILE *fp=fopen(path,"w");
    if(fp==NULL){
        perror(path);
        return 1;
    }
     if (stats->ok_count > 0) {
    fprintf(fp,"可用条数：%d\n",stats->ok_count);
    fprintf(fp,"平均风速: %.2f\n", stats->sum_wind_speed / stats->ok_count);
    fprintf(fp,"最大风速: %.2f\n", stats->max_wind_speed);
     }else{
        fprintf(fp,"无可用数据\n");
     }
    if(ferror(fp) != 0){
        perror("文件错误");
        fclose(fp);
        return 1;
    }
    if (fclose(fp) == EOF) {
    perror("关闭报告文件失败");
    return 1;
}
return 0;
}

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

