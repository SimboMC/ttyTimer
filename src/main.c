#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <time.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   i8;
typedef int16_t  i816;
typedef int32_t  i32;
typedef int64_t  i64;


int main(void)
{
    struct winsize w; //terminal Width and Height
    ioctl(0, TIOCGWINSZ, &w);

    time_t currentTime = time(NULL);
    struct tm *t = localtime(&currentTime);
 
    printf("%i:%i:%i\n", t->tm_hour, t->tm_min, t->tm_sec);
    return EXIT_SUCCESS;
}
