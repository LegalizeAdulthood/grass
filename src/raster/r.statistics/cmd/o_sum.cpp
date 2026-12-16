#include <stdlib.h>
#include "gis.h"
#include "method.h"

#define STATS "r.stats"
#define RECLASS "r.reclass"

#define MDEBUG(a) fprintf(stderr,"%s\n",a);


int
o_sum (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{

    long catb, basecat, covercat;
    double x = 0, area, sum1;
    FILE *fd1, *fd2;

    std::string temporary_path;
    fd1 = open_method_stats(basemap, covermap, "-cni", temporary_path);
    fd2 = tmpfile();
    if (!fd2) {
        close_method_stats(fd1, temporary_path);
        G_fatal_error("Unable to create temporary zonal rules");
    }
    sum_out(fd2, 0L, 0.0);    /* force at least one reclass rule */

    catb = 0;
    sum1 = 0.0;


    while (fscanf (fd1, "%ld %ld %lf", &basecat, &covercat, &area) == 3)
    {
	if (catb != basecat)
	{
	    sum_out(fd2, catb, sum1);
	    sum1 = 0.0;
	    catb = basecat;
	}
	if (usecats) {
            if (sscanf(G_get_cat((CELL)covercat, cats), "%lf", &x) != 1)
                continue;
        }
	else
	    x = covercat;
	sum1 += x * area;
/*        fprintf(stderr,"sum: %d\n",(int)sum1);*/

    }
    sum_out(fd2, catb, sum1);
    close_method_stats(fd1, temporary_path);
    return apply_method_rules(fd2, basemap, outputmap);
}

int
sum_out (FILE *fd, long cat, double sum1)
{
    char buf[80];

    if (cat == 0)
	*buf = 0;
    else
    {
	sprintf (buf, "%.10lf", sum1);
	G_trim_decimal (buf);
    }
    fprintf (fd, "%ld = %ld %s\n", cat, cat, buf);
    return 0;
}
