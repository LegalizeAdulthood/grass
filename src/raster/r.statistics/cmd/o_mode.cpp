#include <stdlib.h>
#include "gis.h"
#include "method.h"

int
o_mode (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{
    FILE *stats, *reclass;
    int first;
    long basecat, covercat, catb, catc;
    double value, max;

    std::string temporary_path;
    stats = open_method_stats(basemap, covermap, "-ani", temporary_path);
    reclass = tmpfile();
    if (!reclass) {
        close_method_stats(stats, temporary_path);
        G_fatal_error("Unable to create temporary zonal rules");
    }

    first = 1;

    while (read_stats(stats, &basecat, &covercat, &value))
    {
	if (first)
	{
	    first = 0;
	    catb  = basecat;
	    catc  = covercat;
	    max   = value;
	}

	if (basecat != catb)
	{
            write_reclass (reclass, catb, catc, G_get_cat (catc, cats), usecats);
	    catb = basecat;
	    catc = covercat;
	    max  = value;
	}

	if (value > max)
	{
	    catc = covercat;
	    max  = value;
	}
    }

    if (first)
    {
	catb = catc = 0;
    }

    write_reclass (reclass, catb, catc, G_get_cat (catc, cats), usecats);

    close_method_stats(stats, temporary_path);
    return apply_method_rules(reclass, basemap, outputmap);
}
