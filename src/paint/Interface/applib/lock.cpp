#include <paint/protocol.h>
#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

int Plock (void)
{
    P_opcode (LOCK);
    switch (P_geti())
    {
    case 0: return 1;
    case 1: fprintf (stderr, "Printer already in use\n"); break;
    default: fprintf (stderr, "Unable to create lock file\n"); break;
    }
    exit(0);
}
