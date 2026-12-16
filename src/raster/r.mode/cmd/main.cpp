#include <string.h>
#include "gis.h"
#include <cstdlib>
#include "../../private/zonal_reclass.h"
#include "local_proto.h"

int main (int argc, char *argv[])
{
	struct GModule *module;
    struct {
	struct Option *base, *cover, *output;
    } parm;
    char *basemap, *base_mapset;
    char *covermap, *cover_mapset;
    char *outmap;
    struct Categories cover_cats;
    FILE *stats, *reclass;
    int first;
    long basecat, covercat, catb, catc;
    double value, max;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Finds the mode of values in a cover map within "
		"areas assigned the same category value in a "
		"user-specified base map.";

    parm.base = G_define_option();
    parm.base->key = "base";
    parm.base->description = "Base map to be reclassified";
    parm.base->required = YES;
    parm.base->type = TYPE_STRING;
    parm.base->gisprompt = "old,cell,raster";

    parm.cover = G_define_option();
    parm.cover->key = "cover";
    parm.cover->description = "Coverage map";
    parm.cover->required = YES;
    parm.cover->type = TYPE_STRING;
    parm.cover->gisprompt = "old,cell,raster";

    parm.output = G_define_option();
    parm.output->key = "output";
    parm.output->description = "Output map";
    parm.output->required = YES;
    parm.output->type = TYPE_STRING;
    parm.output->gisprompt = "new,cell,raster";

    if(G_parser(argc,argv))
	exit(1);

    basemap = parm.base->answer;
    covermap = parm.cover->answer;
    outmap = parm.output->answer;

    char any_mapset[] = "";
    base_mapset = G_find_cell2(basemap, any_mapset);
    if (base_mapset == NULL)
    {
	fprintf(stderr,"%s: base raster map not found\n", basemap);
	exit(1);
    }

    cover_mapset = G_find_cell2(covermap, any_mapset);
    if (cover_mapset == NULL)
    {
	fprintf(stderr,"%s: cover raster map not found\n", covermap);
	exit(1);
    }
    if (G_legal_filename(outmap) < 0)
    {
	fprintf(stderr,"%s: illegal map name\n", outmap);
	exit(1);
    }
    if (strcmp(G_mapset(),base_mapset)==0 && strcmp(basemap, outmap) == 0)
    {
	fprintf(stderr,"%s: base map and output map must be different\n",
		outmap);
	exit(1);
    }
    if (G_read_cats (covermap, cover_mapset, &cover_cats) < 0)
    {
	fprintf (stderr, "%s: can't read category labels\n", covermap);
	exit(1);
    }

    char *statistics_file = G_tempfile();
    stats = open_zonal_statistics(argv[0], basemap, base_mapset,
                                   covermap, cover_mapset, statistics_file);
    reclass = tmpfile();
    if (!reclass) {
        fclose(stats);
        std::remove(statistics_file);
        G_fatal_error("Unable to create temporary zonal recoding rules");
    }

    first = 1;
    while (read_stats(stats, &basecat, &covercat, &value))
    {
	if (first)
	{
	    first = 0;
	    catb = basecat;
	    catc = covercat;
	    max = value;
	}
	if (basecat != catb)
	{
	    write_reclass (reclass, catb, catc, G_get_cat (catc, &cover_cats));
	    catb = basecat;
	    catc = covercat;
	    max = value;
	}
	if (value > max)
	{
	    catc = covercat;
	    max = value;
	}
    }
    if (first)
    {
	catb = catc = 0;
    }
    write_reclass (reclass, catb, catc, G_get_cat (catc, &cover_cats));

    const bool complete = !ferror(stats);
    fclose(stats);
    std::remove(statistics_file);
    G_free(statistics_file);
    G_free_cats(&cover_cats);
    if (!complete)
        G_fatal_error("Unable to complete zonal statistics");
    return apply_zonal_reclass(reclass, basemap, base_mapset, outmap);
}
