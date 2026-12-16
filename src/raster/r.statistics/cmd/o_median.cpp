#include <stdlib.h>
#include "gis.h"
#include "method.h"

int
o_median (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{
  char command[1024];
  FILE *stats_fd, *reclass_fd;
  int first;
  long basecat, covercat, catb, catc;
  double area, max;
  struct stats stats;


    std::string temporary_path;
    stats_fd = open_method_stats(basemap, covermap, "-ani", temporary_path);
    reclass_fd = tmpfile();
    if (!reclass_fd) {
        close_method_stats(stats_fd, temporary_path);
        G_fatal_error("Unable to create temporary zonal rules");
    }

    first = 1;
    while (read_stats(stats_fd, &basecat, &covercat, &area))
    {
	if (first)
	{
	    stats.n = 0;
	    stats.nalloc = 16;
	    stats.cat = (long *)
		G_calloc (stats.nalloc, sizeof(long));
	    stats.area = (double *)
		G_calloc (stats.nalloc, sizeof(double));
	    first = 0;
	    catb = basecat;
	}
	if (basecat != catb)
	{
	    catc = median (&stats);
	    write_reclass (reclass_fd, catb, catc, G_get_cat (catc, cats),usecats);
	    catb = basecat;
	    stats.n = 0;
	}
	stats.n++;
	if (stats.n > stats.nalloc)
	{
	    stats.nalloc *= 2;
	    stats.cat = (long *)
		G_realloc (stats.cat, stats.nalloc * sizeof(long));
	    stats.area = (double *)
		G_realloc (stats.area, stats.nalloc * sizeof(double));
	}
	stats.cat[stats.n-1] = covercat;
	stats.area[stats.n-1] = area;
    }
    if (!first)
    {
	catc = median (&stats);
	write_reclass (reclass_fd, catb, catc, G_get_cat (catc, cats), usecats);
    }

    close_method_stats(stats_fd, temporary_path);
    if (!first) {
        G_free(stats.cat);
        G_free(stats.area);
    }
    return apply_method_rules(reclass_fd, basemap, outputmap);
}


long
median (struct stats *stats)
{
    double total, sum;
    int i;

    total = 0;
    for (i = 0; i < stats->n; i++)
	total += stats->area[i];

    total /= 2.0;

    sum = 0;
    for (i = 0; i < stats->n; i++)
    {
	sum += stats->area[i];
	if (sum > total) break;
    }
    if (i == stats->n) i--;
    if (i < 0) return((long)0);
    return(stats->cat[i]);
}


