#include "parse.h"

static void printHelp(const char *prog)
{
    printf("Usage: %s [options]\n"
           "  -t <mins>   Focus duration in minutes (default: 25)\n"
           "  -b <mins>   Break duration in minutes (default: 5)\n"
           "  -c <color>  Color name (red, green, blue, gold, cyan, purple, white)\n"
           "              or hex code like #ffaa00\n"
           "  -C          Clock mode (show current time instead of countdown)\n"
           "  -h          Show this help\n", prog);
}

static u32 parseMinutes(const char *s, const char *flag)
{
    s32 mins = atoi(s); // check while still signed
    if (mins <= 0 || mins > 5999)
    {
        fprintf(stderr, "Error: %s must be between 1 and 5999\n", flag);
        exit(EXIT_FAILURE);
    }
    return mins;
}

static u32 parseColor(const char *s, Config *cfg)
{
    u32 r, g, b; // %x needs unsigned int
    u32 len = 0;
    if(sscanf(s, "#%2x%2x%2x%n", &r, &g, &b, &len) == 3 && len == 7 && s[len] == '\0')
    {
        cfg->r = r;
        cfg->g = g;
        cfg->b = b;

        return 1;
    }

    if (strcmp(s, "red") == 0) 
    { 
        cfg->r = 240; 
        cfg->g = 90;  
        cfg->b = 90;  
        return 1; 
    }
    if (strcmp(s, "green") == 0) 
    { 
        cfg->r = 120; 
        cfg->g = 220; 
        cfg->b = 140; 
        return 1; 
    }
    if (strcmp(s, "blue") == 0) 
    { 
        cfg->r = 110; 
        cfg->g = 170; 
        cfg->b = 250; 
        return 1; 
    }
    if (strcmp(s, "gold") == 0) 
    { 
        cfg->r = 255; 
        cfg->g = 205; 
        cfg->b = 110; 
        return 1; 
    }
    if (strcmp(s, "cyan") == 0) 
    { 
        cfg->r = 120; 
        cfg->g = 225; 
        cfg->b = 225; 
        return 1; 
    }
    if (strcmp(s, "purple") == 0) 
    { 
        cfg->r = 200; 
        cfg->g = 155; 
        cfg->b = 245; 
        return 1; 
    }
    if (strcmp(s, "white")  == 0) 
    { 
        cfg->r = 235; 
        cfg->g = 235; 
        cfg->b = 245; 
        return 1; 
    }

    return 0;
}

void parseArgs(int argc, char **argv, Config *cfg)
{
    s32 opt;
    while ((opt = getopt(argc, argv, "t:b:c:Ch")) != -1) 
    {
        switch (opt) 
        {
            case 't':
                cfg->workMin = parseMinutes(optarg, "-t");
                break;

            case 'b':
                cfg->breakMin = parseMinutes(optarg, "-b");
                break;

            case 'c':
                if(!parseColor(optarg, cfg))
                {
                    fprintf(stderr, "Error: Unknown color: %s\n", optarg);
                    exit(EXIT_FAILURE);
                }
                break;

            case 'C':
                cfg->clockMode = 1;
                break;

            case 'h':
                printHelp(argv[0]);
                exit(EXIT_SUCCESS);
            
            default:
                printHelp(argv[0]);
                exit(EXIT_FAILURE);
        }
    }
}
