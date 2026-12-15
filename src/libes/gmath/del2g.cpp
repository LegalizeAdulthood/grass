/*      Name:   del2g

Created:        Tue Mar  5 09:22:27 1985
Last modified:  Tue May  6 21:21:41 1986

Purpose:        Take the Laplacian of a gaussian of the image.

Details:        This routine does a convolution of the Marr-Hildreth operator
                (Laplacian of a gaussian) with the given image, and returns
                the result.  Uses the array processor.  Does the convolution
                in the frequency domain (ie, multiplies the fourier transforms
                of the image and the filter together, and takes the inverse
                transform).

Author:         Bill Hoff,2-114C,8645,3563478 (hoff) at uicsl
*/
#include <stdio.h>
#include <climits>
#include "gmath.h"
#include "numerical.h"
#include "gis.h"

int
del2g (double *img[2], int size, double w)
{
  if (size <= 0 || size > INT_MAX / size)
    return -1;
  const int count = size * size;
  fprintf (stderr, "    taking FFT of image...\n");
  if (fft(FORWARD, img, count, size, size) != 0)
    return -1;

  double *g[2] = { G_alloc_vector(count), G_alloc_vector(count) };   /* the filter function */
  if (g[0] == NULL || g[1] == NULL)
    G_fatal_error("Insufficent memory for allocation of gaussian");
  fprintf (stderr, "    computing del**2 g...\n");
  getg (w, g, size);

  fprintf (stderr, "    taking FFT of del**2 g...\n");
  if (fft(FORWARD, g, count, size, size) != 0)
  {
    G_free_vector(g[0]);
    G_free_vector(g[1]);
    return -1;
  }

  /* multiply the complex vectors img and g, each of length size*size */
  fprintf (stderr, "    multiplying transforms...\n");
  mult (img, count, g, count, img, count);
  G_free_vector(g[0]);
  G_free_vector(g[1]);

  fprintf (stderr, "    taking inverse FFT...\n");
  return fft(INVERSE, img, count, size, size);
}
