#include <paint/protocol.h>
#include "interface.h"

Pncolors()
{
    P_opcode (NCOLORS);
    return P_geti ();
}
