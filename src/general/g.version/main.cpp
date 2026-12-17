/***************************************************************************
* $Id$
*
* MODULE: 	g.version
* AUTHOR(S):	Michael Shapiro, CERL
*               Andreas Lange - <andreas.lange@rhein-main.de>
*  	    	Justin Hickey - Thailand - jhickey@hpcc.nectec.or.th
* PURPOSE: 	Output GRASS version number, date and copyright message.
*             
* COPYRIGHT:  	(C) 2000 by the GRASS Development Team
*
*   	    	This program is free software under the GPL (>=v2)
*   	    	Read the file COPYING that comes with GRASS for details.
*****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "gis.h"

#include <version.h>
#include "copyright.h"

int main(int argc, char *argv[])
{
    struct GModule *module;
    struct Flag *copyright;
    
    G_gisinit(argv[0]);

    module = G_define_module();
    static char module_description[] = "Displays version and copyright information.";
    module->description = module_description;

    copyright = G_define_flag();
    copyright->key = 'c';
    static char copyright_description[] = "Print the copyright message as well";
    copyright->description = copyright_description;

    if (argc > 1 && G_parser(argc, argv))
	exit(1);

    fprintf (stdout, "GRASS %s (%s) %s\n",
    	VERSION_NUMBER, VERSION_DATE, VERSION_UPDATE_PKG );
    fprintf (stdout, "\n");
    
    if (copyright->answer)
        fputs(grass_copyright, stdout);
    
    return 0;
}
