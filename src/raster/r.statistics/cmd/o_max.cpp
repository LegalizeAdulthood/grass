#include <stdlib.h>
#include "gis.h"
#include "method.h"

int
o_max (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{
    FILE *stats, *reclass;
    int first;
    long basecat, covercat, catb, catc;

    std::string temporary_path;
    stats = open_method_stats(basemap, covermap, "-ni", temporary_path);
    reclass = tmpfile();
    if (!reclass) {
        close_method_stats(stats, temporary_path);
        G_fatal_error("Unable to create temporary zonal rules");
    }

    first = 1;

    while (fscanf (stats, "%ld %ld", &basecat, &covercat) == 2)
    {
	if (first)
	{
	    first = 0;
	    catb  = basecat;
	    catc  = covercat;
	}

	if (basecat != catb)
	{
            write_reclass (reclass, catb, catc, G_get_cat (catc, cats), usecats);
	    catb = basecat;
	    catc = covercat;
	}

	if (covercat > catc)
	    catc = covercat;
    }

    if (first)
    {
	catb = catc = 0;
    }

    write_reclass (reclass, catb, catc, G_get_cat (catc, cats), usecats);

    close_method_stats(stats, temporary_path);
    return apply_method_rules(reclass, basemap, outputmap);
}
