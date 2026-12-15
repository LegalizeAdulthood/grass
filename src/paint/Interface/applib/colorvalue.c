#include <paint/protocol.h>
#include "interface.h"

int 
Pcolorvalue (int n, float *red, float *grn, float *blu)
{
    double P_getf() ;

    P_opcode (COLORVALUE) ;
    P_sendi (n);
    *red = P_getf();
    *grn = P_getf();
    *blu = P_getf();

    return 0;
}
