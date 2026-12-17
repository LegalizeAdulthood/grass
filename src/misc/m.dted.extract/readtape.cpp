#include <cstdlib>
#include "dted_records.h"
#include "dma.h"

/* reads from tapefd into tapebuf
   ignores isolated physical eof on tape.
   2 eofs in succession indicate end of tape (eot)
*/
int
readtape (void)
{
    static int profile_size;
    int n;
    int eof;
    eof = 0;
    while (eof < 2)
    {
	n = read_dted_record(tapefd, tapebuf, tapebuflen, profile_size);
	if (n < 0)
	{
	    error ("error reading tape",1);
	    exit(1);
	}
	if (n)
	    return 1;
	eof++;
    }
    return 0;
}
