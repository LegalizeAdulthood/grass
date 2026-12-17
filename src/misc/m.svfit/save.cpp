#include <cstring>
#include "gis.h"
#include "svfit.h"

/* void save_plot (char *command) */

void save_plot(const char *command, char *keep)

/*
 * Saves two files: {\tt [g.]gnuplot} instruction file and the data file.
 * The associated temporary filenames are stored in global variables,
 * which are {\tt plot\_file} and {\tt data\_file}, respectively. This
 * function is called after each plot is made to the graphics monitor.
 */
{
  FILE *old = NULL, *destination = NULL;
  char print[1024], plot[1024], data[1024], buf[1024];
  extern char *plot_file, *data_file;

  if (keep == NULL)
  {
    return;
  }
  else
    G_strcpy (print, keep);

  G_strip (print);
  /* make filenames from this basename */
  if (!strcmp (print, ""))
  {
    sprintf (plot, "%s.gp", "plot");
    sprintf (data, "%s.dat", "plot");
  }
  else
  {
    sprintf (plot, "%s.gp", print);
    sprintf (data, "%s.dat", print);
  }

  /* first save the plotting instructions */
  if ((old = fopen (plot_file, "r")) == NULL ||
      (destination = fopen (plot, "w")) == NULL)
  {
    G_warning ("Error opening temporary file");
    if (old) fclose(old);
    if (destination) fclose(destination);
    return;
  }
  else
  {
    while (fgets (buf, 1024, old) != (char *) NULL)
    {
      if (buf[0] != 'c' || buf[1] != 'd')
      {
	if (buf[0] == 'p' && buf[1] == 'l' && buf[2] == 'o')
	  fprintf (destination, command, data, data, data);
	else if (destination != NULL)
	  fprintf (destination, "%s", buf);
      }
    }
    if (old) fclose(old);
    if (destination) fclose(destination);
    (plot_file ? remove(plot_file) : 0);
  }

  /* next save the data */
  if ((old = fopen (data_file, "r")) == NULL ||
      (destination = fopen (data, "w")) == NULL)
  {
    G_warning ("Error opening temporary file");
    if (old) fclose(old);
    if (destination) fclose(destination);
  }
  else
  {
    while (fgets (buf, 1024, old) != NULL)
      fprintf (destination, "%s", buf);
    if (old) fclose(old);
    if (destination) fclose(destination);
    (data_file ? remove(data_file) : 0);
  }

  /* For good measure */
  (data_file ? remove(data_file) : 0);
  (plot_file ? remove(plot_file) : 0);
}
