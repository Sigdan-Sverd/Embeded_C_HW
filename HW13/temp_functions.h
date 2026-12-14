#ifndef TEMP_FUNCTIONS_H
#define TEMP_FUNCTIONS_H

#include <stdint.h>


// Структура данных
typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    int8_t temperature;
} SensorData;

// Статистика за месяц
void print_month_avg(SensorData data[], int size, uint8_t month);
void print_month_min(SensorData data[], int size, uint8_t month);
void print_month_max(SensorData data[], int size, uint8_t month);

// Статистика за год
void print_year_avg(SensorData data[], int size);
void print_year_min(SensorData data[], int size);
void print_year_max(SensorData data[], int size);

// Управление динамическим массивом и загрузка CSV
int add_record(SensorData **data, int *size, int *capacity, SensorData new_rec);
void delete_record(SensorData data[], int *size, int index);
void print_records(SensorData data[], int size);
void sort_by_temp(SensorData data[], int size);
int load_csv(SensorData **data, int *size, int *capacity, const char *filename);

// Вывод справки из текстового файла
void print_help(const char *help_filename);

#endif
