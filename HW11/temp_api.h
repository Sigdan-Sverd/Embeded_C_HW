#ifndef TEMP_API_H
#define TEMP_API_H

#include <stdint.h>

// Прототип структуры данных.
typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    int8_t temperature;
} SensorData;

// Статистика за месяц.
void print_month_avg (SensorData data[], int size, uint8_t month); // Стреднее
void print_month_min (SensorData data[], int size, uint8_t month); // Минимум
void print_month_max (SensorData data[], int size, uint8_t month); // Максимум

// Статистика за год
void print_year_avg (SensorData data[], int size); // Среднее
void print_year_min (SensorData data[], int size); // Минимум
void print_year_max (SensorData data[], int size); // Максимум

#endif
