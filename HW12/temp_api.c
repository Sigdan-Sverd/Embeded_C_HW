#include <stdio.h>
#include "temp_api.h"


void print_month_avg (SensorData data[], int size, uint8_t month)
{
    long sum = 0;
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (data[i].month == month)
        {
            sum += data[i].temperature;
            count++;
        }
    }
    if (count == 0)
    {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf("Месяц %02d - средняя температура: %.2f\n", month, (double)sum/count);
    }
}


void print_month_min (SensorData data[], int size, uint8_t month)
{
    int8_t min = 100;
    int count = 0;
    for (int i =0; i< size; i++)
    {
        if (data[i].month == month)
        {
            if (data[i].temperature < min)
            {
                min = data[i].temperature;
            }
            count++;
        }
    }
    if (count == 0)
    {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf ("Месяц %02d - минимальная температура: %d\n", month, min);
    }
}

void print_month_max (SensorData data[], int size, uint8_t month)
{
    int8_t max = -100;
    int count = 0;
    for (int i =0; i< size; i++)
    {
        if (data[i].month == month)
        {
            if (data[i].temperature > max)
            {
                max = data[i].temperature;
            }
            count++;
        }
    }
    if (count == 0)
    {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf ("Месяц %02d - максимальная температура: %d\n", month, max);
    }
}

void print_year_avg (SensorData data[], int size)
{
    long sum = 0;
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        sum += data[i].temperature;
        count++;
    }
    if (count == 0)
    {
        printf("Год: нет данных\n");
    } else {
        printf("Год - средняя температура: %.2f\n", (double)sum/count);
    }
}

void print_year_min (SensorData data[], int size)
{
    int8_t min = 100;
    int count = 0;
    for (int i =0; i< size; i++)
    {
        if (data[i].temperature < min)
        {
            min = data[i].temperature;
        }
        count++;
    }
    if (count == 0)
    {
        printf("Год: нет данных\n");
    } else {
        printf ("Год - минимальная температура: %d\n",  min);
    }
}

void print_year_max (SensorData data[], int size)
{
    int8_t max = -100;
    int count = 0;
    for (int i =0; i< size; i++)
    {
        if (data[i].temperature > max)
        {
            max = data[i].temperature;
        }
        count++;
    }
    if (count == 0)
    {
        printf("Год: нет данных\n");
    } else {
        printf ("Год - максимальная температура: %d\n", max);
    }
}


void add_record (SensorData data[], int *size, int max_size, SensorData new_rec)
{
    if (*size >= max_size)
    {
        printf("Ошибка: массив переполнен!\n");
        return;
    }
    data[*size] = new_rec;
    (*size)++;
}

void delete_record (SensorData data[], int *size, int index)
{
    if (index < 0 || index >= *size)
    {
        printf ("Ошибка: неверный индекс для удаления!\n");
        return;
    }
    for (int i = index; i < *size -1; i++)
    {
        data[i] = data[i+1];
    }
    (*size)--;
}

void print_records (SensorData data[], int size)
{
    printf("Дата и время     | Температура\n");
    printf("------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%04d-%02d-%02d %02d:%02d | %+d°C\n",
                data[i].year, data[i].month, data[i].day,
                data[i].hour, data[i].minute, data[i].temperature);
    }
}

void sort_by_temp (SensorData data[], int size)
{
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (data[j].temperature > data[j + 1].temperature) {
                SensorData temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void load_csv (SensorData data[], int *size, int max_size, const char *filename)
{
    printf("[Заглушка] Чтение данных из файла: %s\n", filename);
    add_record(data, size, max_size, (SensorData){2026, 5, 10, 12, 0, 22});
    add_record(data, size, max_size, (SensorData){2026, 5, 11, 14, 30, 15});
    add_record(data, size, max_size, (SensorData){2026, 5, 12, 18, 0, 28});
    add_record(data, size, max_size, (SensorData){2026, 6, 1, 9, 15, -5});
}
