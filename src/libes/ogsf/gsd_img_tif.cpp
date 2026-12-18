/*
 * $Id$
 *
 * endian added Markus
 * changed 10/99 Jaro
 * Created new function GS_write_tif based
 * on RGB dump 
 */

#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <stdio.h>
#include "tiffio.h"
#include "gstypes.h"

uint16_t config = PLANARCONFIG_CONTIG;
uint16_t compression = -1;
uint16_t rowsperstrip = 0;

int GS_write_tif(char *name)
{
    TIFF *out;
    int y, x;
    unsigned int xsize, ysize;
    tmsize_t linebytes;
    unsigned char *buf, *tmpptr;
    uint32_t *pixbuf;
    int swapFlag;

    /* endian test */
    swapFlag = G_is_little_endian();

    if (!gsd_getimage(&pixbuf, &xsize, &ysize))
	return -1;

    out = TIFFOpen(name, "w");
    if (out == NULL) {
	fprintf(stderr, "Cannot open file for output\n"), exit(1);
    }

    /* Write out TIFF Tags */
    /* Assuming 24 bit RGB Tif */
    TIFFSetField(out, TIFFTAG_IMAGEWIDTH, xsize);
    TIFFSetField(out, TIFFTAG_IMAGELENGTH, ysize);
    TIFFSetField(out, TIFFTAG_ORIENTATION, ORIENTATION_TOPLEFT);
    TIFFSetField(out, TIFFTAG_SAMPLESPERPIXEL, 24 > 8 ? 3 : 1);
    TIFFSetField(out, TIFFTAG_BITSPERSAMPLE, 24 > 1 ? 8 : 1);
    TIFFSetField(out, TIFFTAG_PLANARCONFIG, config);

    TIFFSetField(out, TIFFTAG_PHOTOMETRIC, 24 > 8 ?
		 PHOTOMETRIC_RGB : PHOTOMETRIC_MINISBLACK);

    linebytes = TIFFScanlineSize(out);
    buf = static_cast<unsigned char *>(malloc(linebytes));
    if (!buf) {
	free(pixbuf);
	TIFFClose(out);
	return -1;
    }

    if (rowsperstrip != (uint16_t) - 1) {
	rowsperstrip = (uint16_t) (8 * 1024 / linebytes);
    }

    TIFFSetField(out, TIFFTAG_ROWSPERSTRIP,
		 rowsperstrip == 0 ? 1 : rowsperstrip);

    /* Done with Header Info */
    for (y = 0; y < ysize; y++) {
	int yy = ysize - y - 1;
	tmpptr = buf;

	for (x = 0; x < (xsize); x++) {
	    if (!swapFlag) {
		/* big endian: SUN et al. */
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0xFF000000) >> 24;
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0x00FF0000) >> 16;
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0x0000FF00) >> 8;
	    }
	    else {
		/* little endian: Linux et al. */
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0x000000FF);
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0x0000FF00) >> 8;
		*tmpptr++ = (pixbuf[yy * xsize + x] & 0x00FF0000) >> 16;
	    }
	}

	if (TIFFWriteScanline(out, buf, y, 0) < 0) {
	    break;
	}
    }
    free(buf);
    free(pixbuf);
    (void) TIFFClose(out);

    return (0);
}
