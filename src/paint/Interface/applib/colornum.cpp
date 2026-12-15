#include <paint/protocol.h>
#include "interface.h"

int 
Pcolornum (double red, double grn, double blu)
{
    P_opcode (COLORNUM) ;
    P_sendf ((double) red);
    P_sendf ((double) grn);
    P_sendf ((double) blu);
    return P_geti ();
}
