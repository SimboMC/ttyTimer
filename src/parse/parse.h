#ifndef PARSE_H
#define PARSE_H

#define _POSIX_C_SOURCE 200809L

#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include "../types/types.h"

typedef struct {
    u32 workMin;    // -t worktime in mins
    u32 breakMin;   // -b breaktime in mins
    u8 r, g, b;     // -c for color (name or hex)
    u8 clockMode;   // -C for current Time
} Config;

void parseArgs(int argc, char **argv, Config *cfg);

#endif
