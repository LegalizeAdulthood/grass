#include <paint/protocol.h>
#include "interface.h"

Pdata_begin()
{
    P_opcode (DATA);
}

Pdata (buf, n)
    char *buf;
{
    P_internal_send (buf, n);
}

Pdata_end()
{
}
