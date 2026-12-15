#include <paint/protocol.h>
#include "interface.h"
double 
Pvres (void)
{
    double P_getf();

    P_opcode (VRES);
    return P_getf ();
}
