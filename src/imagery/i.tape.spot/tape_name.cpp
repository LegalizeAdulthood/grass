#include <cstdlib>
#include "imagery.h"

/********************************************************/
/* NAME:	get_tapename				*/
/*							*/
/* FUNCTION:	set up the name of the device that user */
/*		want to use				*/
/*							*/
/* USAGE:	get_tapename(name)			*/
/*							*/
/* INPUT:	"*name" as string of tape device name	*/
/*							*/
/* OUTPUT:	none					*/
/********************************************************/
int get_tapename(char *name)
{
    while (I_ask("Enter a tape device or raw SPOT file: ", name, 1))
    {
        const int fd = I_tape_open(name);
        if (fd >= 0)
        {
            I_tape_close(fd);
            return 1;
        }
        perror(name);
    }
    exit(0);
}
