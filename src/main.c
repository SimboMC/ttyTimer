#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>
//#include "ttyTime/ttyTime.h"
#include "types/types.h"

const char *digits[11][5] = {
    {"#####", "#   #", "#   #", "#   #", "#####"}, // 0
    {" ##  ", "  #  ", "  #  ", "  #  ", " ### "}, // 1
    {"#####", "    #", "#####", "#    ", "#####"}, // 2
    {"#####", "    #", "#####", "    #", "#####"}, // 3
    {"#   #", "#   #", "#####", "    #", "    #"}, // 4
    {"#####", "#    ", "#####", "    #", "#####"}, // 5
    {"#####", "#    ", "#####", "#   #", "#####"}, // 6
    {"#####", "    #", "   # ", "  #  ", "  #  "}, // 7
    {"#####", "#   #", "#####", "#   #", "#####"}, // 8
    {"#####", "#   #", "#####", "    #", "#####"}, // 9
    {"     ", "  #  ", "     ", "  #  ", "     "}  // : (index 10)
};

void printClock(i8 hour, i8 min, i8 sec)
{
    i8 dig[8] = {
        (hour / 10), (hour % 10), 10,
        (min / 10), (min % 10), 10,
        (sec / 10), (sec % 10),
    };

    for(i8 i = 0; i < 5; i++)
    {
        for(i8 j = 0; j < 8; j++)
        {
            for(i8 k = 0; k < 5; k++)
            {
                if(digits[dig[j]][i][k] == '#')
                    printf("█");
                else
                    printf(" ");
            }
            printf(" ");
        }
        printf("\n");
    }
}

int main(void)
{
    struct winsize w; //terminal Width and Height
    ioctl(0, TIOCGWINSZ, &w);
    (void)w;
    
    time_t currentTime = time(NULL);
    struct tm *t = localtime(&currentTime);
 
    printClock(t->tm_hour, t->tm_min, t->tm_sec);
    

    return EXIT_SUCCESS;
}
