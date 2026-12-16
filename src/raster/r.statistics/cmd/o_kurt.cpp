#include <stdio.h>
#include <math.h>
#include <limits>
#include <stdlib.h>
#include "gis.h"
#include "method.h"

#define MEM  1024

#define MDEBUG(a) fprintf(stderr,"%s\n",a);


int
o_kurt (char *basemap, char *covermap, char *outputmap, int usecats, struct Categories *cats)
{
    FILE *stats, *reclass;
    int first, mem, i, count = 0;
    long basecat, covercat, catb, catc;
    double value, var, x;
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
           kurt(tab, count, &var);
           fprintf (reclass, "%ld = %ld %f\n", catb, catb, var);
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
             /* fprintf(stderr,"MALLOC: %d KB needed\n",(int)(mem/1024)); */
           }
           tab[count++] = x;
        }

    }
    if (first)
    {
	catb = catc = 0;
    }

    kurt(tab, count, &var);
    fprintf (reclass, "%ld = %ld %f\n", catb, catb, var);


    close_method_stats(stats, temporary_path);
    G_free(tab);
    return apply_method_rules(reclass, basemap, outputmap);
}



/***********************************************************************
*
*  Given an array of data[1...n], this routine returns its kurtosis
*
************************************************************************/

int
kurt (double *data, int n, double *kurto)
{
 double ave, ep, var, s;
 int i;

   if (n < 2)
   {
    *kurto = std::numeric_limits<double>::quiet_NaN();
    fprintf(stderr,"o_kurto: No data in array\n");
    return (1);
   }

   *kurto = 0.0;
   var    = 0.0;
   ep     = 0.0;
   s      = 0.0;


   for(i = 0; i < n; i++)              /* First pass to get the mean     */
      s += data[i];
   ave = s / n;

   for (i = 0; i < n; i++)
   {
       s   = data[i] - ave;
       var  += s * s;
       ep += s;
   }

   var = (var - ep * ep / n) / (n -  1);

   for(i = 0; i < n; i++)
   {
     s       = (data[i] - ave) / sqrt(var);
     *kurto += s * s * s * s;
   }
   *kurto = (*kurto / n) - 3;

   return(0);
}
