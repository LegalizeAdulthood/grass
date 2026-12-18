
#include "gis.h"
#include "globals.h"

static char fft_window[] = "fftwindow";


int 
get_orig_window (struct Cell_head *hd, char *rmapset, char *imapset)
{
  struct Cell_head tmphd;
  char buffer[sizeof(Cellmap_real) + sizeof("cell_misc/")];

  /* get the windows for both the real and imaginary parts */
  sprintf(buffer, "cell_misc/%s", Cellmap_real);
  G_internal_get_window(hd, buffer, fft_window, rmapset);
  sprintf(buffer, "cell_misc/%s", Cellmap_imag);
  G_internal_get_window(&tmphd, buffer, fft_window, imapset);

  /* compare them */
  if (hd->proj != tmphd.proj ||
      hd->zone != tmphd.zone ||
      hd->north != tmphd.north ||
      hd->south != tmphd.south ||
      hd->east != tmphd.east ||
      hd->west != tmphd.west ||
      hd->ew_res != tmphd.ew_res ||
      hd->ns_res != tmphd.ns_res)
    G_fatal_error("The real and imaginary original windows did not match.");

  return 0;
}


int put_orig_window (struct Cell_head *hd)
{
  char buffer[sizeof(Cellmap_real) + sizeof("cell_misc/")];

  /* save the window */
  sprintf(buffer, "cell_misc/%s", Cellmap_real);
  G_internal_put_window(hd, buffer, fft_window);
  sprintf(buffer, "cell_misc/%s", Cellmap_imag);
  G_internal_put_window(hd, buffer, fft_window);

  return 0;
}

