#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "temp_functions.h"

void print_month_avg(SensorData data[], int size, uint8_t month)
{
    long sum = 0;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (data[i].month == month) {
            sum += data[i].temperature;
            count++;
        }
    }
    if (count == 0) {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf("Месяц %02d - средняя температура: %.2f\n", month, (double)sum / count);
    }
}

void print_month_min(SensorData data[], int size, uint8_t month)
{
    int8_t min = 100;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (data[i].month == month) {
            if (data[i].temperature < min) {
                min = data[i].temperature;
            }
            count++;
        }
    }
    if (count == 0) {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf("Месяц %02d - минимальная температура: %d\n", month, min);
    }
}

void print_month_max(SensorData data[], int size, uint8_t month)
{
    int8_t max = -100;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (data[i].month == month) {
            if (data[i].temperature > max) {
                max = data[i].temperature;
            }
            count++;
        }
    }
    if (count == 0) {
        printf("Месяц %02d: нет данных\n", month);
    } else {
        printf("Месяц %02d - максимальная температура: %d\n", month, max);
    }
}

void print_year_avg(SensorData data[], int size)
{
    long sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i].temperature;
    }
    if (size == 0) {
        printf("Год: нет данных\n");
    } else {
        printf("Год - средняя температура: %.2f\n", (double)sum / size);
    }
}

void print_year_min(SensorData data[], int size)
{
    int8_t min = 100;
    for (int i = 0; i < size; i++) {
        if (data[i].temperature < min) {
            min = data[i].temperature;
        }
    }
    if (size == 0) {
        printf("Год: нет данных\n");
    } else {
        printf("Год - минимальная температура: %d\n", min);
    }
}

void print_year_max(SensorData data[], int size)
{
    int8_t max = -100;
    for (int i = 0; i < size; i++) {
        if (data[i].temperature > max) {
            max = data[i].temperature;
        }
    }
    if (size == 0) {
        printf("Год: нет данных\n");
    } else {
        printf("Год - максимальная температура: %d\n", max);
    }
}

int add_record(SensorData **data, int *size, int *capacity, SensorData new_rec)
{
    if (*size >= *capacity) {
        int new_cap = (*capacity == 0) ? 1000 : (*capacity * 2);
        SensorData *tmp = realloc(*data, new_cap * sizeof(SensorData));
        if (tmp == NULL) {
            printf("Критическая ошибка: не удалось выделить оперативную память!\n");
            return 0;
        }
        *data = tmp;
        *capacity = new_cap;
    }
    (*data)[*size] = new_rec;
    (*size)++;
    return 1;
}

void delete_record(SensorData data[], int *size, int index)
{
    if (index < 0 || index >= *size) {
        printf("Ошибка: неверный индекс для удаления!\n");
        return;
    }
    for (int i = index; i < *size - 1; i++) {
        data[i] = data[i + 1];
    }
    (*size)--;
}

void print_records(SensorData data[], int size)
{
    printf("Дата и время     | Температура\n");
    printf("------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%04d-%02d-%02d %02d:%02d | %+d°C\n",
               data[i].year, data[i].month, data[i].day,
               data[i].hour, data[i].minute, data[i].temperature);
    }
}

void sort_by_temp(SensorData data[], int size)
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

int load_csv(SensorData **data, int *size, int *capacity, const char *filename)
{
    FILE *in = fopen(filename, "r");
    if (in == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\"\n", filename);
        return 0;
    }

    char line[256];
    int line_num = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        line_num++;
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0') {
            continue;
        }

        if (line_num == 1 && strncmp(line, "YEAR", 4) == 0) {
            continue;
        }

        int y, m, d, h, min, temp;
        char extra;
        int parsed = sscanf(line, "%d;%d;%d;%d;%d;%d%c", &y, &m, &d, &h, &min, &temp, &extra);

        if (parsed != 6 ||
            y < 1000 || y > 9999 ||
            m < 1 || m > 12 ||
            d < 1 || d > 31 ||
            h < 0 || h > 23 ||
            min < 0 || min > 59 ||
            temp < -99 || temp > 99) {
            printf("Ошибка формата в файле %s (строка %d): \"%s\" — строка пропущена.\n",
                   filename, line_num, line);
            continue;
        }

        SensorData rec = {
            (uint16_t)y, (uint8_t)m, (uint8_t)d,
            (uint8_t)h, (uint8_t)min, (int8_t)temp
        };

        if (!add_record(data, size, capacity, rec)) {
            fclose(in);
            return 0;
        }
    }

    fclose(in);
    return 1;
}

void print_help(const char *help_filename)
{
    FILE *in = fopen(help_filename, "r");
    if (in == NULL) {
        // Запасной вариант, если help.txt не найден рядом с программой
        printf("Использование: ./temp_prog -f <файл.csv> [-m <месяц>] [-h]\n");
        printf("(Файл справки \"%s\" не найден)\n", help_filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), in) != NULL) {
        printf("%s", line);
    }

    fclose(in);
}
