#include <stdlib.h>
#include <stdio.h>

int 
cry_and_die (const char *message)
{
        fprintf(stderr,"%s\n", message) ;
        exit(-1) ;
}
