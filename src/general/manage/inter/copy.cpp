#define MAIN
#include "list.h"
#include "local_proto.h"
#include <stdlib.h>

int
main (int argc, char *argv[])
{
    int n;
    int status = 0;
    char destination[300], source[300];
    char *mapset;
    char prompt[300];
    char question[400];


    G_gisinit (argv[0]);

    read_list(0);	/* read element list from etc */

    while ((n = menu(COPY)) >= 0)
    {
	sprintf (prompt, "enter %s file to be copied", list[n].desc[0]);
	while ((mapset = ask_old(n, prompt, source)))
	    if (ask_new(n, "", destination))
	    {
		snprintf(question, sizeof(question), "Ok to copy [%s] to [%s]? ", source, destination);
		if (G_yes(question, -1) && do_copy(n, source, mapset, destination) != 0)
		    status = 1;
	    }
    }

    return status;
}
