#include "tape.h"

int unmount_tape (void)
{
    I_tape_close(tape.fd);
    tape.fd = -1;

    return 0;
}
