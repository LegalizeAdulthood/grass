#include <stdlib.h>
#include "local_proto.h"

void *falloc (unsigned n, unsigned s, const char *string)
{
    void *rval;

    rval = calloc(n, s) ;

    if(!rval)
    {
	    cry_and_die(string) ;
    }
    return(rval) ;
}
