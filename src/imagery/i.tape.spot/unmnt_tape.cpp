/********************************************************/
/* NAME: 		unmount_tape			*/
/*							*/
/* FUNCTION:		close tape device		*/
/*							*/
/* USAGE:		unmount_tape()			*/
/*							*/
/* INPUT:		none				*/
/*							*/
/* OUTPUT:		none				*/
/********************************************************/
#include "tape.h"

int unmount_tape (void)
{
    I_tape_close(tape.fd);
    tape.fd = -1;

    return 0;
}
