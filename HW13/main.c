/*
 * Task "The END".c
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


#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <locale.h>
#include "temp_functions.h"

int main(int argc, char **argv)
{
    setlocale(LC_ALL, ".utf-8");

    if (argc == 1) {
        print_help("help.txt");
        return 0;
    }

    char *filename = NULL;
    int target_month = 0;
    int opt;

    while ((opt = getopt(argc, argv, "hf:m:")) != -1) {
        switch (opt) {
            case 'h':
                print_help("help.txt");
                return 0;
            case 'f':
                filename = optarg;
                break;
            case 'm':
                target_month = atoi(optarg);
                break;
            default:
                print_help("help.txt");
                return 1;
        }
    }

    if (filename == NULL) {
        printf("Ошибка: не указан входной файл (используйте ключ -f <файл.csv>)\n");
        return 1;
    }

    if (target_month != 0 && (target_month < 1 || target_month > 12)) {
        printf("Ошибка: номер месяца должен быть от 1 до 12\n");
        return 1;
    }

    int capacity = 1000;
    int count = 0;
    SensorData *data = malloc(capacity * sizeof(SensorData));
    if (data == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    if (!load_csv(&data, &count, &capacity, filename)) {
        free(data);
        return 1;
    }

    printf("Успешно загружено корректных записей: %d\n\n", count);

    if (target_month > 0) {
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

    free(data);


    //Immerse yourself in Black Sabbath
    //printf ("Has he lost his mind?\n");
    //printf ("Can he see, or is he blind?\n");
    //printf ("Can he walk at all?\n");
    //printf ("Or if he moves, will he fall?\n");
    return 0;
}
