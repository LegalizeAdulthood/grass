#include <cstdlib>
#include <cstring>
#include "gis.h"

int main (int argc, char *argv[])
{
	struct GModule *module;
    struct Option *map, *date;
    struct TimeStamp ts;
    char *name;
    char *mapset;
    int modify;

    G_gisinit (argv[0]);

	module = G_define_module();
    module->description =
		"Print/add/remove a timestamp for a raster map.";

    map = G_define_option();
    map->key = "map";
    map->required = YES;
    map->type = TYPE_STRING;
    map->gisprompt = "old,cell,raster";
    map->description = "raster map name";

    date = G_define_option();
    date->key = "date";
    date->key_desc = "timestamp";
    date->required = NO;
    date->type = TYPE_STRING;
    date->description = "datetime, datetime1/datetime2, or none";

    if (G_parser(argc,argv))
	exit(1);

    name = map->answer;

    modify = date->answer != NULL;

    char any_mapset[] = "";
    mapset = G_find_cell(name, modify ? G_mapset() : any_mapset);
    if(mapset == NULL)
    {
	fprintf (stderr, "map <%s> not found %s\n", name,
	    modify ? "in current mapset" : "");
	exit(1);
    }

    if (!modify)
    {
	if (G_read_raster_timestamp(name, mapset, &ts) == 1)
	{
	    return G_write_timestamp_stream(stdout, &ts) < 0 ? 1 : 0;
	}
	else
	    exit(1);
    }
    if (strcmp(date->answer,"none") == 0)
    {
	return G_remove_raster_timestamp(name) < 0 ? 1 : 0;
    }

    if(1 == G_scan_timestamp (&ts, date->answer))
    {
	return G_write_raster_timestamp(name, &ts) < 0 ? 1 : 0;
    }
    else
 	G_fatal_error("Invalid timestamp");

    return(1);
}
