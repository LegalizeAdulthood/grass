#include <paint/protocol.h>
#include "interface.h"
Pclose()
{
    P_opcode (FLUSH); /* added by Dave Duran at NPS */
    P_opcode (CLOSE);
}
