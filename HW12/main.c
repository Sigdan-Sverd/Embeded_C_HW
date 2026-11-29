/*
 * Task.c
 * 
 * 
 * This program has no productive purpose and 
 * has no recommendation  for use WHAT SO EVER 
 * 
 * If you ever come across this...  
 * May God bless your soul 
 * 
 *  ⠀⠀⠀⠀⣀⣤⣤⣶⣾⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⣶⣦⣤⣀⠀⠀⠀⠀⠀
 *  ⣀⣴⣶⣿⣿⣿⣿⣿⣿⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣴⣿⣿⣿⣿⣿⣿⣷⣦⣄⡀
 *  ⠁⠀⠀⠈⠉⠛⣿⣿⣿⣿⣿⣷⣦⣀⢠⣆⣸⡆⢀⣤⣾⣿⣿⣿⣿⣿⠟⠋⠉⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠸⠿⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠿⠿⠿⠏⠀⠀⠀⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠻⣿⣿⣿⣿⠿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <locale.h>
#include "temp_api.h"

#define SIZE 100

void print_help (void)
{
    printf("Использование: ./temp_prog [КЛЮЧИ]\n");
    printf("Программа для анализа статистики температуры.\n\n");
    printf("Поддерживаемые ключи:\n");
    printf("  -h              Вывод этой справки\n");
    printf("  -f <файл.csv>   Входной CSV-файл для обработки\n");
    printf("  -m <месяц>      Вывод статистики только за указанный месяц (1-12)\n");
}

int main(int argc, char **argv)
{
    setlocale(LC_ALL, ".utf-8");

    if (argc == 1)
    {
        print_help();
        return 0;
    }

    int count = 0;
    SensorData data[SIZE] = {0};
    char *filename = NULL;
    int target_month = 0;
    int opt;

    while ((opt = getopt(argc, argv, "hf:m:")) !=-1)
    {
        switch (opt)
        {
            case 'h':
                print_help();
                return 0;
            case 'f':
                filename = optarg;
                break;
            case 'm':
                target_month = atoi (optarg);
                break;
            default:
                print_help();
                return 1;
        }
    }

    if (filename != NULL)
    {
        load_csv(data, &count, SIZE, filename);
        printf("\n=== Загруженные записи ===\n");
        print_records(data, count);

        printf("\n=== После сортировки по температуре ===\n");
        sort_by_temp(data, count);
        print_records(data, count);

        printf("\n=== После удаления первой записи ===\n");
        delete_record(data, &count, 0);
        print_records(data, count);
        printf("\n");
    }else {
        printf("Ошибка: не указан входной файл\n");
        return 1;
    }

    if (target_month > 0) {
        if (target_month < 1 || target_month > 12) {
            printf("Ошибка: номер месяца должен быть от 1 до 12\n");
            return 1;
        }
        print_month_avg(data, count, (uint8_t)target_month);
        print_month_min(data, count, (uint8_t)target_month);
        print_month_max(data, count, (uint8_t)target_month);
    } else {
        for (int m = 1; m <= 12; m++) {
            print_month_avg(data, count, (uint8_t)m);
            print_month_min(data, count, (uint8_t)m);
            print_month_max(data, count, (uint8_t)m);
        }
        printf("----------------------------------\n");
        print_year_avg(data, count);
        print_year_min(data, count);
        print_year_max(data, count);
    }



    //Immerse yourself in Black Sabbath
    //printf ("Has he lost his mind?\n");
    //printf ("Can he see, or is he blind?\n");
    //printf ("Can he walk at all?\n");
    //printf ("Or if he moves, will he fall?\n");
    return 0;
}
