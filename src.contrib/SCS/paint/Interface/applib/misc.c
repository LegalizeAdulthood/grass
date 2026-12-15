#include <paint/protocol.h>
#include "interface.h"

Pblockspace()
{
    P_opcode (BLOCKSPACE);
    return P_geti ();
}

Pblocksize()
{
    P_opcode (BLOCKSIZE);
    return P_geti ();
}

Pnblocks()
{
    P_opcode (NBLOCKS);
    return P_geti ();
}

Ptextspace()
{
    P_opcode (TEXTSPACE);
    return P_geti ();
}

Ptextfudge()
{
    P_opcode (TEXTFUDGE);
    return P_geti ();
}

double
Ptextscale()
{
    double P_getf();

    P_opcode (TEXTSCALE);
    return P_getf ();
}
