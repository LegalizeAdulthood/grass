#include <paint/protocol.h>
#include "interface.h"
double 
Pvres (void)
{

    P_opcode (VRES);
    return P_getf ();
}
