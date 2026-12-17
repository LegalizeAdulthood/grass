#include <cstdlib>
#include "imagery.h"

int get_tapename(char *name)
{
    while (I_ask("Enter a tape device or fixed-record file: ", name, 1))
    {
        const int tape = I_tape_open(name);
        if (tape >= 0)
        {
            I_tape_close(tape);
            return 0;
        }
        perror(name);
    }
    exit(0);
}
