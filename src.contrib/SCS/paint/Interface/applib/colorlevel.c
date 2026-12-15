#include <paint/protocol.h>
#include "interface.h"

Pcolorlevels (red, grn, blu)
    int *red, *grn, *blu;
{
    P_opcode (COLORLEVELS) ;
    *red = P_geti();
    *grn = P_geti();
    *blu = P_geti();
}
