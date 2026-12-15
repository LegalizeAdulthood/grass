#include <stdlib.h>
#include "include.h"

void *falloc (unsigned n, unsigned s, const char *string)
{
    void *rval;

    rval = calloc(n, s) ;

    if(rval == 0)
        G_fatal_error("%s", string);

    return(rval) ;
}
