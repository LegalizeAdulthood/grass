#include <stdio.h>
#include <math.h>
#include <limits>
#include <stdlib.h>
#include "gis.h"
#include "method.h"

#define MEM  1024

int
o_adev (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{
    FILE *stats, *reclass;
    int first, mem, i, count = 0;
    long basecat, covercat, catb, catc;
    double value, adev, x;
    double *tab;

    mem = MEM * sizeof(double);
    tab = (double *) G_malloc(mem);

    std::string temporary_path;
    stats = open_method_stats(basemap, covermap, "-cni", temporary_path);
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
	   i = 0;
	   count = 0;
	}

	if (basecat != catb)
	{
           a_dev(tab, count, &adev);
           fprintf (reclass, "%ld = %ld %f\n", catb, catb, adev);
	   catb = basecat;
	   catc = covercat;
	   count = 0;
        }

        if (usecats) {
            if (sscanf(G_get_cat((CELL)covercat, cats), "%lf", &x) != 1)
                continue;
        }
        else
            x = covercat;

        for(i = 0; i < value; i++)
        {
           if(count * sizeof(double) >= mem )
           {
             mem += MEM * sizeof(double);
             tab = (double *)G_realloc(tab,mem);
             /* fprintf(stderr,"MALLOC: %d KB needed\n",(int)(mem/1024));  */
           }
           tab[count++] = x;
        }

    }
    if (first)
    {
	catb = catc = 0;
    }
    else
    {
        a_dev(tab, count, &adev);
        fprintf (reclass, "%ld = %ld %f\n", catb, catb, adev);
    }

    close_method_stats(stats, temporary_path);
    G_free(tab);
    return apply_method_rules(reclass, basemap, outputmap);
}

/***********************************************************************
*
*  Given an array of data[1...n], this routine returns its average
*  deviation adev.
*
************************************************************************/

int
a_dev (double *data, int n, double *adev)
{
 double ave, s;
 int i;

   if (n < 1)
   {
    *adev = std::numeric_limits<double>::quiet_NaN();
    fprintf(stderr,"o_adev: No data in array\n");
    return (1);
   }

   *adev = 0.0;
   s     = 0.0;

   for(i = 0; i < n; i++)              /* First pass to get the mean     */
      s += data[i];
   ave = s / n;

   for (i = 0; i < n; i++)
   {
      *adev += fabs(data[i] - ave);     /* deviation from the mean             */
   }

   *adev /= n;
   return(0);
}
