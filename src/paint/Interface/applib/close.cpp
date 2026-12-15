#include <paint/protocol.h>
#include "interface.h"
int 
Pclose (void)
{
    P_opcode (FLUSH); /* added by Dave Duran at NPS */
    P_opcode (CLOSE);

    return 0;
}
