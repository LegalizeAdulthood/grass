#include <paint/protocol.h>
#include "interface.h"
Ptext(s)
    char *s;
{
    P_opcode (TEXT);
    P_sends(s);
}
