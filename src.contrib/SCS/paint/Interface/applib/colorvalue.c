#include <paint/protocol.h>
#include "interface.h"

Pcolorvalue (n, red, grn, blu)
    float *red, *grn, *blu;
{
    double P_getf() ;

    P_opcode (COLORVALUE) ;
    P_sendi (n);
    *red = P_getf();
    *grn = P_getf();
    *blu = P_getf();
}
