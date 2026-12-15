#include <paint/protocol.h>
#include "interface.h"

int Ptext (char *s)
{
    P_opcode (TEXT);
    P_sends(s);

    return 0;
}
