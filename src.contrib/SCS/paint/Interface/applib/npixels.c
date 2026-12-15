#include <paint/protocol.h>
#include "interface.h"

Pnpixels(rows,cols)
    int *rows, *cols;
{
    P_opcode (NPIXELS);
    *rows = P_geti ();
    *cols = P_geti ();
}
