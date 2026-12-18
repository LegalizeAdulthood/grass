/* - added little/big endian test Markus Neteler
 * -modified to PPM by Bob Covill <bcovill@tekmap.ns.ca>
 *
 * $Id$ 
 *
 * changed 10/99 Jaro
 * Created new function GS_write_ppm based
 * on RGB dump 
 */

#include <stdlib.h>
#include <stdio.h>
#include "gstypes.h"


int GS_write_ppm(char *name)
{
    int y, x;
    unsigned int xsize, ysize;
    FILE *fp;
    uint32_t *pixbuf;
    int swapFlag;

    /* endian test */
    swapFlag = G_is_little_endian();

    if (!gsd_getimage(&pixbuf, &xsize, &ysize))
	return -1;


    if (NULL == (fp = fopen(name, "wb"))) {
	fprintf(stderr, "Cannot open file for output\n"), exit(1);
    }

    fprintf(fp, "P6 %d %d 255\n", xsize, ysize);

    for (y = ysize - 1; y >= 0; y--) {
	for (x = 0; x < xsize; x++) {
	    unsigned int red, green, blue;
	    if (!swapFlag) {
		/* big endian: SUN et al. */
		red = (pixbuf[y * xsize + x] & 0xFF000000) >> 24;
		green = (pixbuf[y * xsize + x] & 0x00FF0000) >> 16;
		blue = (pixbuf[y * xsize + x] & 0x0000FF00) >> 8;
	    }
	    else {
		/* little endian: Linux et al. */
		red = (pixbuf[y * xsize + x] & 0x000000FF);
		green = (pixbuf[y * xsize + x] & 0x0000FF00) >> 8;
		blue = (pixbuf[y * xsize + x] & 0x00FF0000) >> 16;
	    }
	    fputc((int) red, fp);
	    fputc((int) green, fp);
	    fputc((int) blue, fp);
	}

    }
    free(pixbuf);
    fclose(fp);

    return (0);
}

int GS_write_zoom(char *name, unsigned int xsize, unsigned int ysize)
{
    int y, x;
    FILE *fp;
    uint32_t *pixbuf;
    int swapFlag;


    /* endian test */
    swapFlag = G_is_little_endian();

    if (!gsd_writeView(&pixbuf, xsize, ysize))
	return -1;

    if (NULL == (fp = fopen(name, "wb"))) {
	fprintf(stderr, "Cannot open file for output\n"), exit(1);
    }

    fprintf(fp, "P6 %d %d 255\n", xsize, ysize);

    for (y = ysize - 1; y >= 0; y--) {
	for (x = 0; x < xsize; x++) {
	    unsigned int red, green, blue;
	    if (!swapFlag) {
		/* big endian: SUN et al. */
		red = (pixbuf[y * xsize + x] & 0xFF000000) >> 24;
		green = (pixbuf[y * xsize + x] & 0x00FF0000) >> 16;
		blue = (pixbuf[y * xsize + x] & 0x0000FF00) >> 8;
	    }
	    else {
		/* little endian: Linux et al. */
		red = (pixbuf[y * xsize + x] & 0x000000FF);
		green = (pixbuf[y * xsize + x] & 0x0000FF00) >> 8;
		blue = (pixbuf[y * xsize + x] & 0x00FF0000) >> 16;
	    }

	    fputc((int) red, fp);
	    fputc((int) green, fp);
	    fputc((int) blue, fp);
	}

    }
    free(pixbuf);
    fclose(fp);

    return (0);
}
