#include <paint/protocol.h>
#include "interface.h"

int Popen (void)
{
    P_opcode (OPEN);

    return 0;
}
