#include <paint/protocol.h>
#include "interface.h"

Pcolormultipliers (red, grn, blu)
    int *red, *grn, *blu;
{
    P_opcode (COLORMULT) ;
    *red = P_geti();
    *grn = P_geti();
    *blu = P_geti();
}
