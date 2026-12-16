/*
 * $Id$
 *
 * Added support for Tiled TIFF output ( -l switch )
 * Luca Cristelli (luca.cristelli@ies.it) 1/2001
 *
 * Added flag to write a TIFF World file like r.out.arctiff
 * Eric G. Miller 4-Nov-2000
 *
 * removed LZW support 5/5000
 *
 * Corrected G_set_window to G_get_window to make r.out.tiff sensitive
 * to region settings.   - Markus Neteler  (neteler@geog.uni-hannover.de
 * 8/98
 *
 * This r.tiff version uses the standard libtiff from your system.
 *  8. June 98 Marco Valagussa <marco@duffy.crcc.it>
 *
 * Original version:
 * Portions Copyright (c) 1988, 1990 by Sam Leffler.
 * All rights reserved.
 *
 * This file is provided for unrestricted use provided that this
 * legend is included on all tape media and as a part of the
 * software program in whole or part.  Users may copy, modify or
 * distribute this file at will.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "gis.h"
#include "rasterfile.h"
#include "tiffio.h"

#define MAX_TILE_LENGTH 512

#define	howmany(x, y)	(((x)+((y)-1))/(y))
#define	streq(a,b)	(strcmp(a,b) == 0)

uint16_t	config = PLANARCONFIG_CONTIG;
uint16_t	compression = -1;
uint16_t	rowsperstrip = 0;
int DEBUG = 0;

int write_tfw(const char *name, const struct Cell_head *window, int verbose);

int
main (int argc, char *argv[])
{
	unsigned char *buf, *tmpptr;
	int row;
	TIFF *out;
	int in;
	struct rasterfile h;
	struct Option *inopt, *outopt, *compopt;
	struct Flag *pflag, *vflag, *lflag, *tflag;
	CELL *cell, *cellptr, *cells[MAX_TILE_LENGTH];
	struct Cell_head cellhd;
	struct GModule *module;
	int col,verbose, tfw, palette, tiled;
	char *mapset;
	struct Colors colors;
	int red, grn, blu, mapsize, isfp;

	G_gisinit(argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Exports a GRASS raster file to a 8/24bit TIFF image file "
	"at the pixel resolution of the currently defined region.";

	inopt = G_define_option();
	inopt->key             = "input";
	inopt->type            =  TYPE_STRING;
	inopt->required        =  YES;
	inopt->gisprompt	= "old,cell,raster";
	inopt->description     = "Existing raster file name";

	outopt = G_define_option();
	outopt->key             = "output";
	outopt->type            =  TYPE_STRING;
	outopt->required        =  YES;
	outopt->gisprompt	= "new,tiff,tiff";
	outopt->description     = "File name for new TIFF file.";

	compopt = G_define_option();
	compopt->key		= "compression";
	compopt->type		= TYPE_STRING;
	compopt->required       = NO;
	compopt->options        = "none,packbit,deflate";
	compopt->description    = "TIFF file compression";
	compopt->answer         = "none";

	pflag = G_define_flag();
	pflag->key		= 'p';
	pflag->description	= "TIFF Palette output (8bit instead of 24bit).";

	tflag = G_define_flag();
	tflag->key		= 't';
	tflag->description      = "Output TIFF world file";

	lflag = G_define_flag();
	lflag->key		= 'l';
	lflag->description      = "Output Tiled TIFF";

	vflag = G_define_flag();
	vflag->key		= 'v';
	vflag->description	= "Verbose mode.";


	if (G_parser (argc, argv))
		exit (-1);

	if (strncmp(compopt->answer,"packbit",7) == 0)
		compression = COMPRESSION_PACKBITS;
	else if (strncmp(compopt->answer,"deflate",7) == 0)
		compression = COMPRESSION_DEFLATE;
	else
		compression = COMPRESSION_NONE;

	verbose = vflag->answer;
	tiled = lflag->answer;
	palette = pflag->answer;
	tfw = tflag->answer;

	char any_mapset[] = "";
	mapset = G_find_cell(inopt->answer, any_mapset);
	if (!mapset)
	{
		fprintf(stderr, "%s - raster map not found\n", inopt->answer);
		exit(1);
	}
	if ( (G_get_cellhd(inopt->answer, mapset, &cellhd) < 0)){
		fprintf(stderr, "%s - can't read raster cellhd\n", inopt->answer);
		exit(1);
	}
	if ((G_get_window(&cellhd) < 0))
		G_fatal_error("Can't set window");
	G_read_colors(inopt->answer, mapset, &colors);
	isfp = G_raster_map_is_fp(inopt->answer, mapset);
	if (isfp)
	  G_warning("The map <%s> in mapset <%s> is a floating point map. Decimal values will be rounded to integer!",inopt->answer, mapset);
	G_set_null_value_color (255, 255, 255, &colors);
	if (palette && (colors.cmax - static_cast<int64_t>(colors.cmin) > 255))
		G_fatal_error ("Color map for palette must have less than 256 "\
			"colors for the available range of data");
	cell = G_allocate_cell_buf();
	if((in = G_open_cell_old (inopt->answer, mapset)) < 0){
		fprintf(stderr, "%s - can't open raster map\n", inopt->answer);
		exit(1);
	}
	const std::string filename = std::string(outopt->answer) + ".tif";
	out = TIFFOpen(filename.c_str(), "w");
	if (out == NULL)
		exit(-4);
	h.ras_width = cellhd.cols;
	h.ras_height = cellhd.rows;
	h.ras_depth = 24;
	if (pflag->answer)
		h.ras_depth = 8;
	TIFFSetField(out, TIFFTAG_IMAGEWIDTH, static_cast<uint32_t>(h.ras_width));
	TIFFSetField(out, TIFFTAG_IMAGELENGTH, static_cast<uint32_t>(h.ras_height));
	TIFFSetField(out, TIFFTAG_ORIENTATION, ORIENTATION_TOPLEFT);
	TIFFSetField(out, TIFFTAG_SAMPLESPERPIXEL, h.ras_depth > 8 ? 3 : 1);
	TIFFSetField(out, TIFFTAG_BITSPERSAMPLE, h.ras_depth > 1 ? 8 : 1);
	TIFFSetField(out, TIFFTAG_PLANARCONFIG, config);
	mapsize = 1<<h.ras_depth;

	if (palette) {
		uint16_t *redp, *grnp, *blup, *mapptr;
		int i;

		if (DEBUG)
			fprintf (stdout,"max %f min %f mapsize %d\n ",colors.cmax, colors.cmin,mapsize);
		std::vector<uint16_t> color_map(mapsize * 3);
		mapptr = color_map.data();
		redp = mapptr;
		grnp = redp + mapsize;
		blup = redp + mapsize * 2;

		/* XXX -- set pointers up before we step through arrays */
#define	SCALE(x)	(((x)*((1L<<16)-1))/255)
		for (i = 0; i <= colors.cmax - colors.cmin; ++i, ++redp, ++grnp, ++blup) {
			G_get_color(colors.cmin + i, &red, &grn, &blu, &colors);
			*redp = (uint16_t)(SCALE(red));
			*grnp = (uint16_t)(SCALE(grn));
			*blup = (uint16_t)(SCALE(blu));
			if (DEBUG)
			    fprintf (stderr," %d : %d %d %d   %d %d %d\n",
					    i,red,grn,blu, *redp, *grnp, *blup);
		}

		TIFFSetField(out, TIFFTAG_COLORMAP,
		    mapptr, mapptr + mapsize, mapptr + mapsize * 2);
		TIFFSetField(out, TIFFTAG_PHOTOMETRIC, PHOTOMETRIC_PALETTE);
		TIFFSetField(out, TIFFTAG_COMPRESSION, compression);
	} else {
		/* XXX this is bogus... */
		TIFFSetField(out, TIFFTAG_PHOTOMETRIC, h.ras_depth == 24 ?
		    PHOTOMETRIC_RGB : PHOTOMETRIC_MINISBLACK);
		TIFFSetField(out, TIFFTAG_COMPRESSION, compression);
	}

	if (tiled) {
	    int tilewidth = 128;
	    int tilelength = 128;
	    int imagewidth, imagelength;
	    char *obuf;
	    char *tptr;
            uint32_t col, oskew, width, i, j;

	    imagewidth = h.ras_width;
	    imagelength = h.ras_height;

	    TIFFSetField(out, TIFFTAG_TILEWIDTH, tilewidth);
	    TIFFSetField(out, TIFFTAG_TILELENGTH, tilelength);
            const tmsize_t tile_size = TIFFTileSize(out);
            if (tile_size <= 0)
                G_fatal_error("Invalid TIFF tile size");
            std::vector<char> tile(static_cast<size_t>(tile_size));
            obuf = tile.data();
	    if (DEBUG)
		fprintf(stderr, "Tile buff size: %zu\n", tile.size());

	    /* allocate cell buffers */
	    for (i = 0; i < tilelength; i++ ) {
		cells[i] = G_allocate_cell_buf();
	    }

	    /* build tiff tiles from grass buffer */

            for (row = 0; row < imagelength; row += tilelength) {
                    uint32_t nrow = (row+tilelength > imagelength) ? imagelength-row : tilelength;
                    uint32_t colb = 0;

		    for (i = 0; i < nrow; i++ ) {
			if (G_get_c_raster_row (in, cells[i], row + i) < 0)
				G_fatal_error("error reading cell data");
		    }
                    for (col = 0; col < imagewidth; col += tilewidth) {
                            tsample_t s;
                            std::fill(tile.begin(), tile.end(), 0);

			    i = nrow;
			    tptr = obuf;
			    s = 0;
			    oskew = 0;
			    width = tilewidth;

			    if (DEBUG)
				fprintf (stderr, "Tile #: r %d, c %d, s %d \n ", row, col, s);

			    /*
                             * Tile is clipped horizontally.  Calculate
	                     * visible portion and skewing factors.
                             */
                            if (colb + tilewidth > imagewidth) {
                                   width = (imagewidth - colb);
                                   oskew = tilewidth - width;
                            }

			    for (i = 0; i < nrow; i++ ) {
				cellptr = cells[i];

				if (palette) {
				    cellptr += col;
				    for (j = 0; j < width; j++ ) {
					*tptr++ = G_is_c_null_value(cellptr) ? 0 :
                                            static_cast<unsigned char>(*cellptr - colors.cmin);
                                        ++cellptr;
                                    }
				    tptr += oskew;
				} else {
				    for (j = 0; j < width; j++ ) {
					G_get_color( cellptr[col + j], &red, &grn, &blu, &colors);
					*tptr++ = (unsigned char) red;
					*tptr++ = (unsigned char) grn;
					*tptr++ = (unsigned char) blu;
                                    }
				    tptr += oskew*3;
				}
				if (DEBUG)
				    fprintf(stderr, "\r row #: i %u tptr %p\n", i, static_cast<void *>(tptr));

			    }

                            if (DEBUG)
				fprintf (stderr, "\n Write Tile #: col %d row %d s %d \n ", col, row, s );
                            if (TIFFWriteTile(out, obuf, col, row, 0, s) < 0) {
                                G_fatal_error("Unable to write TIFF tile");
                            }

			    if (verbose)
				G_percent (row, h.ras_height, 1);
			    }
			    colb += tilewidth;
		    }
	    for (int index = 0; index < tilelength; ++index)
	        G_free(cells[index]);
	} else {


        const tmsize_t scanline = TIFFScanlineSize(out);
        if (scanline <= 0)
            G_fatal_error("Invalid TIFF scanline size");
        std::vector<unsigned char> line(static_cast<size_t>(scanline));
        buf = line.data();
        const uint32_t strip_rows = TIFFDefaultStripSize(out, rowsperstrip);
        if (DEBUG)
            fprintf(stdout, "rowsperstrip = %u\n", strip_rows);
        TIFFSetField(out, TIFFTAG_ROWSPERSTRIP, strip_rows);

		if (verbose)
			fprintf (stderr, "%s: complete ... ", G_program_name());
		for (row = 0; row < h.ras_height; row++)
		{
			tmpptr = buf;
			if (verbose)
				G_percent (row, h.ras_height, 2);
			if (G_get_c_raster_row (in, cell, row) < 0)
				exit(1);
			cellptr = cell;
			if (palette){
				for ( col=0; col < h.ras_width; col++){
					*tmpptr++ = G_is_c_null_value(cellptr) ? 0 :
                        static_cast<unsigned char>(*cellptr - colors.cmin);
                    ++cellptr;
				}
			} else{
				for ( col=0; col < h.ras_width; col++){
					G_get_color( cell[col], &red, &grn, &blu, &colors);
					*tmpptr++ = (unsigned char) red;
					*tmpptr++ = (unsigned char) grn;
					*tmpptr++ = (unsigned char) blu;
				}
			}
			if (TIFFWriteScanline(out, buf, row, 0) < 0)
                G_fatal_error("Unable to write TIFF scanline");
		}
		if (verbose)
			G_percent (row, h.ras_height, 2);
	}

    if (!TIFFWriteDirectory(out))
        G_fatal_error("Unable to write TIFF directory");
    TIFFClose(out);
    G_close_cell(in);
    G_free(cell);
    G_free_colors(&colors);

	if (tfw)
	{
		const std::string world = std::string(outopt->answer) + ".tfw";
		write_tfw(world.c_str(), &cellhd, verbose);
	}

	return 0;
}


int
write_tfw(const char *fname, const struct Cell_head *win, int verbose) {

	int  width = DBL_DIG;
	FILE *outfile;

	if (verbose)
		fprintf(stderr, "Writing TIFF World file ...     ");

	if (fname == NULL)
		G_fatal_error("Got null file name");
	if (win == NULL)
		G_fatal_error("Got null region struct");

	outfile = fopen(fname, "w");
	if (outfile == NULL)
		G_fatal_error("Couldn't open TIFF world file for writing");

	fprintf (outfile, "%36.*f \n", width, win->ew_res);
	fprintf (outfile, "%36.*f \n", width, 0.0);
	fprintf (outfile, "%36.*f \n", width, 0.0);
	fprintf (outfile, "%36.*f \n", width, -1 * win->ns_res);
	fprintf (outfile, "%36.*f \n", width, win->west + win->ew_res / 2.0 );
        fprintf (outfile, "%36.*f \n", width, win->north - win->ns_res / 2.0);

	fclose(outfile);
	if (verbose)
		fprintf(stderr,"Done\n");

	return 0;
}
