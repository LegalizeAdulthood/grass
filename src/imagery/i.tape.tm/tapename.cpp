#include <cstdlib>
#include "imagery.h"

int get_tapename(char *name)
{
    while (I_ask("Enter a tape device or raw TM file: ", name, 1))
    {
        const int fd = I_tape_open(name);
        if (fd >= 0)
        {
            I_tape_close(fd);
            return 1;
        }
        perror(name);
    }
    exit(0);
}
