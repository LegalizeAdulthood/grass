#include <paint/protocol.h>
#include "interface.h"

double 
Phres (void)
{

    P_opcode (HRES);
    return P_getf ();
}
