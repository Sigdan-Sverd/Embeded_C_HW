#include <stdio.h>
#include "temp_api.h"


void print_month_avg (SensorData data[], int size, uint8_t month)
{
    (void)data;
    (void)size;
    (void)month;
    int temp = 10;
    printf ("[Заглушка] Средняя температура за месяц: %d\n", temp);
}


void print_month_min (SensorData data[], int size, uint8_t month)
{
    (void)data;
    (void)size;
    (void)month;
    int temp = 11;
    printf ("[Заглушка] Минимальная температура за месяц: %d\n", temp);
}

void print_month_max (SensorData data[], int size, uint8_t month)
{
    (void)data;
    (void)size;
    (void)month;
    int temp = 12;
    printf ("[Заглушка] Максимальная температура за месяц: %d\n", temp);
}

void print_year_avg (SensorData data[], int size)
{
    (void)data;
    (void)size;
    int temp = 13;
    printf ("[Заглушка] Средняя температура за год: %d\n", temp);
}

void print_year_min (SensorData data[], int size)
{
    (void)data;
    (void)size;
    int temp = 14;
    printf ("[Заглушка] Минимальная температура за год: %d\n", temp);
}

void print_year_max (SensorData data[], int size)
{
    (void)data;
    (void)size;
    int temp = 15;
    printf ("[Заглушка] Максимальная температура за год: %d\n", temp);
}
