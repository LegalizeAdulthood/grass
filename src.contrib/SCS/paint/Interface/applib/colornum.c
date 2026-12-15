#include <paint/protocol.h>
#include "interface.h"

Pcolornum (red, grn, blu)
    float red, grn, blu;
{
    P_opcode (COLORNUM) ;
    P_sendf ((double) red);
    P_sendf ((double) grn);
    P_sendf ((double) blu);
    return P_geti ();
}
