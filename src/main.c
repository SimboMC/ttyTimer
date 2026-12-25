#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <termios.h>
#include <poll.h>

//#include "ttyTime/ttyTime.h"
#include "types/types.h"
#include "parse/parse.h"

const char *digits[11][5] = {
    {"#####", "#   #", "#   #", "#   #", "#####"}, // 0
    {" ##  ", "  #  ", "  #  ", "  #  ", " ### "}, // 1
    {"#####", "    #", "#####", "#    ", "#####"}, // 2
    {"#####", "    #", "#####", "    #", "#####"}, // 3
    {"#   #", "#   #", "#####", "    #", "    #"}, // 4
    {"#####", "#    ", "#####", "    #", "#####"}, // 5
    {"#####", "#    ", "#####", "#   #", "#####"}, // 6
    {"#####", "    #", "    #", "    #", "    #"}, // 7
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

void printClock(s8 hour, s8 min, s8 sec, u16 width, u16 height, Config cfg)
{
    u16 left = width > 47 ? (width - 47) / 2 : 0;
    u16 down = height > 5 ? (height - 5) / 2 : 0;

    s8 dig[8] = {
        (hour / 10), (hour % 10), 10,
        (min / 10), (min % 10), 10,
        (sec / 10), (sec % 10),
    };

    for(u16 d = 0; d < down; d++)
    {
        printf("\n");
    }

    for(s8 i = 0; i < 5; i++)
    {
        for(u16 l = 0; l < left; l++) //move curser middle
        {
            printf(" ");
        }
        for(s8 j = 0; j < 8; j++)
        {
            printf("\x1b[38;2;%d;%d;%dm", cfg.r, cfg.g, cfg.b); //set color
            for(s8 k = 0; k < 5; k++)
            {
                if(digits[dig[j]][i][k] == '#')
                    printf("█");
                else
                    printf(" ");
            }
            printf(" ");
        }
        printf("\x1b[0m "); //reset color
        printf("\n");
    }
}

int main(int argc, char **argv)
{
    //no args
    Config cfg = {
        .workMin = 25,
        .breakMin = 5,
        .r = 255, .g = 205, .b = 110, //warm gold
        .clockMode = 0
    };

    parseArgs(argc, argv, &cfg);

    u32 timeLeftSec = cfg.workMin * 60;

    printf("\x1b[?1049h\x1b[?25l");
    fflush(stdout);
    signal(SIGINT, handle_sig);
    struct winsize w; //terminal Width and Height
    ioctl(0, TIOCGWINSZ, &w);
    u16 width = w.ws_col;
    u16 height = w.ws_row;
    u8 onBreak = 0;

    //termios
    struct termios old, raw;
    tcgetattr(STDIN_FILENO, &old);
    raw = old;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    while (running) 
    {
        printf("\x1b[H"); //clear

        if(cfg.clockMode)
        {
            time_t currentTime = time(NULL);
            struct tm *t = localtime(&currentTime);
         
            printClock(t->tm_hour, t->tm_min, t->tm_sec, width, height, cfg);
        }
        else
        {
            u32 hour = timeLeftSec / 3600;
            u32 min = (timeLeftSec % 3600 ) / 60; 
            u32 sec = timeLeftSec % 60;

            printClock(hour, min, sec, width, height, cfg);
            
            //line
            u32 total = (onBreak ? cfg.breakMin : cfg.workMin) * 60;
            u32 filled = (total - timeLeftSec) * 47 / total;
            u32 left = width > 47 ? (width - 47) / 2 : 0;
            
            printf("\x1b[38;2;%d;%d;%dm", cfg.r, cfg.g, cfg.b); //set color
            printf("\n%*s", (s32)left, "");
            for(u32 i = 0; i < 47; i++)
            printf("%s", i < filled ? "━" : "─");
            printf("\n\n%*s%s\n", (s32)left + 21, "", onBreak ? "BREAK" : "FOCUS");
            printf("\x1b[0m "); //reset color
        }
        fflush(stdout);
        //1 sec and options
        struct pollfd in = { .fd = STDIN_FILENO, .events = POLLIN };
        char key = 0;
        if(poll(&in, 1, 1000) > 0 && read(STDIN_FILENO, &key, 1) == 1)
        {
            if(key == 'q') running = 0;
        }

        if(!cfg.clockMode && timeLeftSec-- == 0) // switch focus -> break
        {
            onBreak = !onBreak;
            printf("\a");
            timeLeftSec = (onBreak ? cfg.breakMin : cfg.workMin) * 60;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &old); //termios quit
    printf("\x1b[?25h\x1b[?1049l"); //show cursor, leave alt screen
    return EXIT_SUCCESS;
}
