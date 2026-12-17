#include<stdio.h>
#include "gis.h"
#include "svfit.h"

/* char *hgnwrite (HGN *, int) */

char *hgnwrite(HGN *list, int nwork)
/*
 * Writes working list to a temporary file in the form
 * $$\magnitude{\vec{h}}\:\gamma\:N\left(\vec{h}\right).$$
 * A pointer to a char
 * array, containing the name of the temporary file, is returned.
 */
{
  char errmsg[256], *tmpfilename;
  int i,npoints=0;
  FILE *tmpfileptr;

  /* Write data to file */
  tmpfilename = G_tempfile ();
  if ((tmpfileptr = fopen (tmpfilename, "w")) == NULL)
  {
    G_fatal_error("Failed to open temp file (%s)", tmpfilename);
  }

  for (i = 0; i < nwork; ++i)
  {
    fprintf (tmpfileptr, "%f %f %d\n", list[i].h, list[i].g, list[i].n);
    npoints++;
  }

  fclose (tmpfileptr);
  return (npoints==0)? NULL : tmpfilename;
}
