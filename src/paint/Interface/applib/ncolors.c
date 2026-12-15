#include <paint/protocol.h>
#include "interface.h"

int 
Pncolors (void)
{
    P_opcode (NCOLORS);
    return P_geti ();
}
