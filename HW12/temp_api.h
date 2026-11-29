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

// Добавление записи в конец массива
void add_record (SensorData data[], int *size, int max_size, SensorData new_rec);

// Удалить записи по индексу со сдвигом влево
void delete_record (SensorData data[], int *size, int index);

// Печать всех записей
void print_records (SensorData data[], int size);

// Сортировка записей по возрастанию
void sort_by_temp (SensorData data[], int size);

// Загрузка данных из CSV
void load_csv (SensorData data[], int *size, int max_size, const char *filename);

#endif
