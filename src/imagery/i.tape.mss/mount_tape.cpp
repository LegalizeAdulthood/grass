#include "imagery.h"

/***************************************************

NAME:		mount_tape ()

FUNCTION:	open tape drive for reading
****************************************************/

int mount_tape (char *tapename)
{
    int tapefd;
    while((tapefd = I_tape_open(tapename)) < 0)
	I_ask("\nMount tape and put on-line. Then hit RETURN-->",0,1) ;
    return tapefd;
}
