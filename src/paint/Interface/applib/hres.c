#include <paint/protocol.h>
#include "interface.h"

double 
Phres (void)
{
    double P_getf();

    P_opcode (HRES);
    return P_getf ();
}
