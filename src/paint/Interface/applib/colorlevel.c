#include <paint/protocol.h>
#include "interface.h"

int 
Pcolorlevels (int *red, int *grn, int *blu)
{
    P_opcode (COLORLEVELS) ;
    *red = P_geti();
    *grn = P_geti();
    *blu = P_geti();

    return 0;
}
