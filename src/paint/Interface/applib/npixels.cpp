#include <paint/protocol.h>
#include "interface.h"

int Pnpixels (int *rows, int *cols)
{
    P_opcode (NPIXELS);
    *rows = P_geti ();
    *cols = P_geti ();

    return 0;
}
