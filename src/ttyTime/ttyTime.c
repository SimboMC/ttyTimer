#include "ttyTime.h"
#include <time.h>

void printClock(i8 hour, i8 min, i8 sec, u8 width, u8 height)
{
    u8 left = (width - 47) / 2;
    u8 down = (height - 5) / 2;

    i8 dig[8] = {
        (hour / 10), (hour % 10), 10,
        (min / 10), (min % 10), 10,
        (sec / 10), (sec % 10),
    };

    for(i8 d = 0; d < down; d++)
    {
        printf("\n");
    }

    for(i8 i = 0; i < 5; i++)
    {
        for(i8 l = 0; l < left; l++)
        {
            printf(" ");
        }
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
