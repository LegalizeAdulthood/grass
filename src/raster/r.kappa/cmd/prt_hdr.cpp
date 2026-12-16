#include <cstring>
#include "kappa.h"

void prn_header(void)
{
  int i,len;
  char buf[1024];
  const char *titles, *label;
  char *mask;
  FILE *fd;

  if (output == NULL)
    fd = stdout;
  else
    if ((fd = fopen (output, "w")) == NULL) {
      fprintf (stderr, "ERROR: can't open file <%s> to write header\n",
	      output);
      G_fatal_error("Unable to write accuracy header");
    }

/* print header */
  fprintf (fd, "\t\t\t%s\n", title);
  sprintf (buf, "LOCATION: %s\t\t\t\t%s", G_location(), G_date());
  fprintf (fd, "%s\n", buf);
  if ((mask = maskinfo()))
    sprintf (buf, "MASK: %s", mask);
  fprintf (fd, "%s\n", buf);
  G_free(mask);
  fprintf (fd, "MAPS: ");
  label = "MAP";
  len = strlen (label);
  for (i=0; i<nlayers; i++) {
    titles = G_get_cats_title (&(layers[i].labels));
    if (titles == NULL || *titles == 0)
      titles = "(untitled)";
    snprintf(buf, sizeof(buf), "%*s%-*s%d = %s (%s in %s)", i*6, "", len, label, i+1,
	titles, layers[i].name, layers[i].mapset);
    fprintf (fd, "%s\n", buf);
  }
  if (output != NULL)
    fclose(fd);
}
