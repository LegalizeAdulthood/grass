#include <paint/protocol.h>
#include "interface.h"

int Pdata_begin (void)
{
    P_opcode (DATA);

    return 0;
}

int Pdata (unsigned char *buf, int n)
{
    P_internal_send (buf, n);

    return 0;
}

int Pdata_end (void)
{
    return 0;
}
