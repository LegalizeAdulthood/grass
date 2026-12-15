#include "gis.h"
#include "local_proto.h"

int 
show_current_painter (void)
{
    char *PAINTER;

    PAINTER = get_current_painter();
    if (PAINTER) fprintf (stdout,"%s\n", PAINTER);
    return PAINTER ? 1 : 0;
}
