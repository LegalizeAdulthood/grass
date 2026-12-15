#include <paint/protocol.h>
#include "interface.h"

Pnchars()
{
    P_opcode (NCHARS);
    return P_geti ();
}
