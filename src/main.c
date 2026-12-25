#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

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

static volatile sig_atomic_t running = 1;

void handle_sig(int sig)
{
    (void)sig;
    running = 0;
}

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

int main(void)
{
    printf("\x1b[?1049h\x1b[?25l");
    fflush(stdout);
    signal(SIGINT, handle_sig);
    struct winsize w; //terminal Width and Height
    ioctl(0, TIOCGWINSZ, &w);
    u8 widht = w.ws_col;
    u8 height = w.ws_row;
    (void)w;
    
    while (running) 
    {
        printf("\x1b[H\x1b[2J"); //move 0 0  and clear

        time_t currentTime = time(NULL);
        struct tm *t = localtime(&currentTime);
 
        printClock(t->tm_hour, t->tm_min, t->tm_sec, widht, height);
        
        fflush(stdout);
        sleep(1);
    }
    

    return EXIT_SUCCESS;
}
