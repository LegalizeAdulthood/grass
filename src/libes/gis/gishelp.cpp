/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       GRASS 5 gis library, gishelp.c
 * AUTHOR(S):    unknown
 * PURPOSE:      Print help information
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

/*
 **********************************************************************
 *
 *  G_gishelp(helpfile, request)
 *      char *helpfile           help directory where "request" is found
 *      char *request            help file desired
 *
 *   Prints a helpfile to the screen.  Helpfiles are stored in directories
 *   associated with different GRID programs.  A given file will be
 *   found in   $GISBASE/txt/"helpfile"/"request".
 *
 **********************************************************************/

#include "gis.h"
#include "glocale.h"
#include "config.h"
#include <stdlib.h>
#include <string>
#define GEN_HELP	"gen_help"

int G_gishelp(const char *helpfile, const char *request)
{
    if (request == NULL)
        request = GEN_HELP;

    const std::string file = std::string(G_getenv("GISBASE")) + "/txt/" +
                             helpfile + "/" + request;
    FILE *input = fopen(file.c_str(), "r");
    if (!input)
    {
        fprintf(stderr, _("No help available for command [%s]\n"), request);
        return 0;
    }

    fprintf(stderr, _("one moment...\n"));
    FILE *output = stdout;
    FILE *pager_stream = NULL;
    const char *pager = getenv("GRASS_PAGER");
    if (pager && *pager)
    {
#if defined(HAVE_UNISTD_H)
        pager_stream = popen(pager, "w");
#elif defined(HAVE_IO_H)
        pager_stream = _popen(pager, "wt");
#endif
        if (pager_stream)
            output = pager_stream;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), input))
        if (fputs(buffer, output) == EOF)
            break;

    fclose(input);
    if (pager_stream)
    {
#if defined(HAVE_UNISTD_H)
        pclose(pager_stream);
#elif defined(HAVE_IO_H)
        _pclose(pager_stream);
#endif
    }
    return 0;
}
