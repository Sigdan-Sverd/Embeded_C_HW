/*
 * Task4.c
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

#define STR_SIZE 105

int main (int argc, char **argv)
{
    setlocale(LC_ALL, ".utf-8");
    char w1[STR_SIZE];
    char w2[STR_SIZE];
    int len1;
    int len2;
    int count1[26] = {0};
    int count2[26] = {0};
    FILE *in = fopen ("input.txt", "r");
    FILE *out = fopen ("output.txt", "w");
    if (in == NULL)
    {
        printf ("Файл \"input.txt\" не найден!");
        fclose (out);
        return 1;
    }
    fscanf (in, "%s %s", w1, w2);
    len1 = strlen(w1);
    len2 = strlen(w2);
    for (int i = 0; i < len1; i++)
    {
        count1[w1[i] - 'a']++;
    }
    for (int i = 0; i < len2; i++)
    {
        count2[w2[i] - 'a']++;
    }
    for (int i = 0; i < 26; i++)
    {
        if (count1[i] == 1 && count2[i] == 1)
        {
            fprintf (out, "%c ", 'a'+i);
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
