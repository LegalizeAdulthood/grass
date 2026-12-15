#include <paint/protocol.h>
#include "interface.h"

int 
Pcolormultipliers (int *red, int *grn, int *blu)
{
    P_opcode (COLORMULT) ;
    *red = P_geti();
    *grn = P_geti();
    *blu = P_geti();

    return 0;
}
