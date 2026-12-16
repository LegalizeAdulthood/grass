#include <cstdlib>
/*
 * Original INTER author: M. Shapiro
 * New cmd line version by Bob Covill 10/2001
 */

#include <stdlib.h>
#include <string.h>
#include "imagery.h"
#include "local_proto.h"

int
main (int argc, char *argv[])
{
    char *group, *location, *mapset;
    struct Option *grp, *map, *loc;
    struct GModule *module;
    struct Flag *c;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
                "This program targets an imagery group to a GRASS location and mapset";

	grp = G_define_option();
	grp->key             = "group";
	grp->type            =  TYPE_STRING;
	grp->required        =  YES;
	grp->gisprompt        = "old,group,group";
	grp->description     = "Name of imagery group";

	loc = G_define_option();
	loc->key             = "location";
	loc->type            =  TYPE_STRING;
	loc->required        =  NO;
	loc->description     = "Name of imagery target location";

	map = G_define_option();
	map->key             = "mapset";
	map->type            =  TYPE_STRING;
	map->required        =  NO;
	map->description     = "Name of target mapset";

	c = G_define_flag();
	c->key              = 'c';
	c->description      = "Set current location and mapset as target for of imagery group";

	if (G_parser (argc, argv))
		exit (-1);

	group = grp->answer;

  /* my goodness: !! Isn't that easier? */
  if (
       ( (!c->answer) &&
         ( (!map->answer && loc->answer) || (map->answer && !loc->answer)
            || (!map->answer && !loc->answer)
         )
       ) ||
       ( (c->answer) &&
         ( (!map->answer && loc->answer) || (map->answer && !loc->answer)
            || (map->answer && loc->answer)
         )
       )
     ) {
	G_fatal_error("You must use either the Current Mapset and Location Flag (-c)\n OR\n manually enter the variables");
   }

	if (c->answer) {
	  mapset = G_mapset();
	  location = G_location();
	}
	else {
	  mapset = map->answer;
	  location = loc->answer;
	}

	if (I_put_target(group, location, mapset) <= 0)
	    G_fatal_error("Unable to write the target for <%s>", group);

    fprintf (stderr, "group [%s] targeted for location [%s], mapset [%s]\n",
	group, location, mapset);
    exit(0);
}
