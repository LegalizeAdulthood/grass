#include <stdio.h>
#include <cstdlib>
#include <cstring>
#include "config.h"
#include "local_proto.h"

#if defined(HAVE_UNISTD_H)
#include <unistd.h>
#elif defined(HAVE_IO_H)
#include <io.h>
#endif
#include "gis.h"

/* buf[512],prompt[50]  in main_loop.c */

bool stdin_is_terminal()
{
#if defined(HAVE_UNISTD_H)
    return isatty(fileno(stdin)) != 0;
#elif defined(HAVE_IO_H)
    return _isatty(_fileno(stdin)) != 0;
#else
    return false;
#endif
}

int input(char *buf,const char *prompt)
{
    char temp1[10], temp2[2];
    if (stdin_is_terminal())
	fprintf (stdout,"%s> ", prompt);
    if (fgets(buf,512,stdin) == NULL)
	return 0;
    if (sscanf (buf, "%5s%1s",temp1,temp2)==1)
    {
	G_tolcase (temp1);
        if (strcmp (temp1,"end")==0) return 0;
	if (strcmp (temp1, "exit")==0) exit (1);
    }
    return 1;
}
