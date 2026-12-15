#include <paint/protocol.h>
#include "interface.h"

int 
Ppictsize (int nrows, int ncols)
{
    P_opcode (PICTSIZE);
    P_sendi (nrows);
    P_sendi (ncols);
    Prle_set_cols (ncols);

    return 0;
}
