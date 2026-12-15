/* list.mon - list entries in monitorcap file */

#include "raster.h"
#include <stdio.h>
#include <stdlib.h>
#include "monitors.h"

int
main (int argc, char *argv[])
{
    struct MON_CAP *cap;
    int n ;
    const char *fmt1 = "%-15s %-30s\n";
    const char *fmt2 = "%-15s %-30s (%s)\n";

    n=0 ;
    while ((cap = R_parse_monitorcap(MON_NEXT, nullptr)) != NULL)
    {
        if(n++ ==0)
	{
	    fprintf (stdout,fmt1, "name","description");
	    fprintf (stdout,fmt1, "----","-----------");
	}
        if (*(cap->tty) != '\0')
            fprintf (stdout,fmt2,cap->name,cap->comment,cap->where);
        else
            fprintf (stdout,fmt1,cap->name,cap->comment);
        free(cap->name);
    }
    R_parse_monitorcap(MON_CLOSE, nullptr);
    if (!n)
        fprintf (stdout,"     no known monitors\n") ;

    return 0;
}
