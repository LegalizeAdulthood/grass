#include "v.circle.h"
#include <ctime>

int readsites (FILE *fdsite, int all, int verbose, int field, circlesite **xyz)

/* Reads a sites list into {\tt xyz}, returning the number of sites found.  */
{
  int i, n,c,d,allocated=1000;
  Site *s;

  /* a window can be used to define an area for circling, it's not implemented yet */
  struct Cell_head window{};
  if (!all)
    G_get_window(&window);


  G_sleep_on_error (0);

  field -= 1;  /* field number -> array index */

  if (verbose)
    fprintf (stderr, "Reading sites list ...              ");


  if (G_site_describe (fdsite, &n, &c, &i, &d)!=0)
    G_fatal_error("failed to guess format");
  s = G_site_new_struct(c, n, i, d);


  /* allocate chunk of memory */
  (*xyz) = (circlesite *) G_malloc (allocated * sizeof (circlesite ));
  if ((*xyz)==NULL) G_fatal_error("cannot allocate memory");

  i = 0;

  while (G_site_get(fdsite, s) >= 0)
  {
    if (i == allocated)
    {
      allocated+=1000;
      (*xyz) = (circlesite *) G_realloc ((*xyz), allocated * sizeof (circlesite));
      if ((*xyz)==NULL) G_fatal_error("cannot allocate memory");
    }
    if (all || (s->east >= window.west && s->east <= window.east &&
		s->north <= window.north && s->north >= window.south))
    {
	if (field >= 0 && field < d)
	   (*xyz)[i].z=s->dbl_att[field];
	else
	   (*xyz)[i].z=(double)c;
	(*xyz)[i].x=s->east;
	(*xyz)[i++].y=s->north;
    }
  }
  G_site_free_struct(s);
  G_sleep_on_error(1);
  if (verbose)
    G_percent (1, 1, 1);
  return i;
}


/* Function "Date" provides today's date. */
int Date(char *today, size_t size)
{
    const std::time_t now = std::time(nullptr);
    const std::tm *local = std::localtime(&now);
    return local && std::strftime(today, size, "%b %d, %Y", local) ? 0 : -1;
}
