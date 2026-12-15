#include <paint/protocol.h>
#include "interface.h"

Ppictsize(nrows,ncols)
{
    P_opcode (PICTSIZE);
    P_sendi (nrows);
    P_sendi (ncols);
    Prle_set_cols (ncols);
}
