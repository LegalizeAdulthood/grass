#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "local_proto.h"

#include "../report.h"

int
main (int argc, char *argv[])
{
    char *mapset;
	struct GModule *module;
    struct Option *opt1;
    struct Flag *rflag;
    struct Flag *sflag;
    struct Flag *tflag;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Outputs basic information about a "
		"user-specified raster map layer.";

    opt1 = G_define_option() ;
    opt1->key        = "map" ;
    opt1->type       = TYPE_STRING ;
    opt1->required   = YES ;
    opt1->gisprompt  = "old,cell,raster" ;
    opt1->description= "Name of existing raster map" ;

    rflag = G_define_flag();
    rflag->key            = 'r';
    rflag->description    = "print range only.";

    sflag = G_define_flag();
    sflag->key            = 's';
    sflag->description    = "print resolution (NS-res, EW-res) only.";

    tflag = G_define_flag();
    tflag->key            = 't';
    tflag->description    = "print raster map type only.";

    if (G_parser(argc, argv))
        exit(1);

    char *name = G_store(opt1->answer);
    mapset = G_find_cell(name, nullptr);
    if (mapset == nullptr)
        G_fatal_error("Cannot find %s", name);

    return write_raster_report(stdout, name, mapset, rflag->answer,
                               sflag->answer, tflag->answer);
}
