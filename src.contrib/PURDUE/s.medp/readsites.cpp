/*-int readsites (fdsite,all,label) // returns the number of sites read
 * FILE *fdsite;                    // ascii file that contains sites
 * int all;                         // flag that says whether to use the
 *                                  // default or current region
 * read sites, stores in external data array, and closes site file.
 */

#include "gis.h"
#include <cmath>
#include <cstdlib>
#include "polish.h"

int readsites (FILE *fdsite, int all, int verbose)
{
  int i, nsites;
  double east, north;
  char *dum;
  extern int *cats;
  extern char **desc;
  extern struct Cell_head window;
  extern double *datax, *datay;

  nsites = 0;

  if (verbose)
    fprintf (stderr, "Reading sites list ...              ");
  /* allocate chunk of memory */
  datax = static_cast<double *>(G_malloc(LIMIT * sizeof(double)));
  datay = static_cast<double *>(G_malloc(LIMIT * sizeof(double)));
  if (datax == NULL || datay == NULL)
      G_fatal_error ("Insufficent memory for allocation of data structure-1");

  desc = (char **) G_malloc (LIMIT * sizeof (char *));
  for (i = 0; i < LIMIT; i++)    {
    desc[i] = (char *) G_malloc (MEDIAN_SITE_LABEL);
    if (desc[i] == NULL)
      G_fatal_error ("Insufficent memory for allocation of data structure-2");
  }
  cats = (int *) G_malloc (LIMIT * sizeof (int));
  if (cats == NULL)
    G_fatal_error ("Insufficent memory for allocation of data structure-3");

  i = 0;
  /*
   * this silently reads only LIMIT sites, then quits. I really should put in
   * a check and allocate more memory if necessary. It would be ideal if
   * there was a {\em quick} way of determining the number of sites in a file
   */
  while (i < LIMIT && G_get_site(fdsite, &east, &north, &dum) > 0)
  {
    if (all || (east >= window.west && east <= window.east &&
		north <= window.north && north >= window.south))
    {
      char *cursor = dum;
      if (*cursor == '#')
        strtol(cursor + 1, &cursor, 10);
      G_strip(cursor);
      if (*cursor == '%')
        ++cursor;
      char *end;
      const double value = strtod(cursor, &end);
      if (end == cursor || !std::isfinite(value))
        continue;
      snprintf(desc[i], MEDIAN_SITE_LABEL, "%.17g", value);
      datax[i] = east;
      datay[i++] = north;
    }
  }
  fclose (fdsite);
  if (verbose)
    G_percent (1, 1, 1);
  return i;
}
