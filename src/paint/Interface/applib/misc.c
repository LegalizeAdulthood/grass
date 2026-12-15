#include <paint/protocol.h>
#include "interface.h"

int 
Pblockspace (void)
{
    P_opcode (BLOCKSPACE);
    return P_geti ();
}

int 
Pblocksize (void)
{
    P_opcode (BLOCKSIZE);
    return P_geti ();
}

int 
Pnblocks (void)
{
    P_opcode (NBLOCKS);
    return P_geti ();
}

int 
Ptextspace (void)
{
    P_opcode (TEXTSPACE);
    return P_geti ();
}

int 
Ptextfudge (void)
{
    P_opcode (TEXTFUDGE);
    return P_geti ();
}

double 
Ptextscale (void)
{
    double P_getf();

    P_opcode (TEXTSCALE);
    return P_getf ();
}
