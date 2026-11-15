/*
 * Task333.c
 * 
 * 
 * This program has no productive purpose and 
 * has no recommendation  for use WHAT SO EVER 
 * 
 * If you ever come across this...  
 * May God bless your soul
 *
 *
 *        My name is Lusifer!
 *        Please take my hand!
 * 
 *
 *  ⠀⠀⠀⠀⣀⣤⣤⣶⣾⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⣶⣦⣤⣀⠀⠀⠀⠀⠀
 *  ⣀⣴⣶⣿⣿⣿⣿⣿⣿⣷⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣴⣿⣿⣿⣿⣿⣿⣷⣦⣄⡀
 *  ⠁⠀⠀⠈⠉⠛⣿⣿⣿⣿⣿⣷⣦⣀⢠⣆⣸⡆⢀⣤⣾⣿⣿⣿⣿⣿⠟⠋⠉⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠸⠿⠿⠿⠿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠿⠿⠿⠏⠀⠀⠀⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠻⣿⣿⣿⣿⠿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 *  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 */

#include <stdio.h>
#include <string.h>
#include <locale.h>

#define STR_SIZE 1005

int main (int argc, char **argv)
{
    setlocale(LC_ALL, ".utf-8");
    char str[STR_SIZE];
    char last;
    int len;
    FILE *in = fopen ("input.txt", "r");
    FILE *out = fopen ("output.txt", "w");
    if (in == NULL)
    {
        printf ("Файл \"input.txt\" не найден!");
        fclose (out);
        return 1;
    }
    fgets(str, sizeof(str), in);
    str[strcspn(str, "\r\n")] = '\0';
    len = strlen(str);
    if (len > 0)
    {
        last = str[len - 1];
        for (int i = 0; i < len-1; i++)
        {
            if (str[i] == last)
            {
                fprintf (out, "%d ",i);
            }
        }
    }
    fclose (in);
    fclose (out);

    //Immerse yourself in Black Sabbath
    //printf ("Has he lost his mind?\n");
    //printf ("Can he see, or is he blind?\n");
    //printf ("Can he walk at all?\n");
    //printf ("Or if he moves, will he fall?\n");
    
    return 0;
}
