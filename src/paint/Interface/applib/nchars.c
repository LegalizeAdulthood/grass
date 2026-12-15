#include <paint/protocol.h>
#include "interface.h"

int 
Pnchars (void)
{
    P_opcode (NCHARS);
    return P_geti ();
}
