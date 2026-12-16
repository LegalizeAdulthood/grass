/*
 * $Id$
 *
 * Remove quantization code, force bands for RGB.  Removes
 * a big chunk of stack memory that caused the program
 * not to run on some implementations.  Simplify World file
 * support a little.
 *
 * Added support for Tiled TIFF input
 * Luca Cristelli (luca.cristelli@ies.it) 2/2001
 *
 * Added TIFF World file support,
 * Fixed one segfault bug (tif_pos = ftell(...)
 * Eric G. Miller 4-Nov-2000
 *
 * removed LZW support 5/2000
 *
 * Updated to FP map writing functions 11/99 Markus Neteler
 *
 * Updated 9/99 to true 24bit support.
 * The old version was limited to 256 colors.
 *
 *  Incorporated color quantization to speed up GRASS.
 *   (GRASS is getting extremely slow with more than
 *     a few thousand categories/colors)
 *
 *    Stefano Merler
 *    merler@irst.itc.it
 *
 * This r.tiff version uses the standard libtiff from your system.
 *  8. June 98 Marco Valagussa <marco@duffy.crcc.it>
 *
 * Original version:
 * r.in.tiff - Converts from a Tagged Image File Format image to a Grass Raster.
 *
 * tif2ras.c - Converts from a Tagged Image File Format image to a Sun Raster.
 * Portions Copyright (c) 1990 by Sun Microsystems, Inc.
 *
 * Author: Patrick J. Naughton
 * naughton@wind.sun.com
 *
 * Permission to use, copy, modify, and distribute this software and its
 * documentation for any purpose and without fee is hereby granted,
 * provided that the above copyright notice appear in all copies and that
 * both that copyright notice and this permission notice appear in
 * supporting documentation.
 *
 *   This program takes a MicroSoft/Aldus "Tagged Image File Format" image or
 * "TIFF" file as input and writes a GRASS cell file.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <vector>
#include "tiffio.h"
#include "gis.h"

#include "config.h"
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

static void
set_cellhd(char *fname, struct Cell_head *head,
    uint32_t height, uint32_t width, int verbose);

typedef struct {
  int	type;
  int	length;
  unsigned char	*map[3];
} colormap_t;

typedef int boolean;

#define	CVT(x)		((uint16_t)(((x) * 255) / ((1L<<16)-1)))

#define READ_IMAGE_BY_TILE 1
#define READ_IMAGE_BY_STRIPE 2
#define READ_IMAGE_BY_SCANLINE 3
#define READ_WHOLE_IMAGE 4

static boolean     Verbose;
static	char  *inf = NULL ;
static	char  *outf = NULL ;

int main (int argc, char *argv[])
{
  int         depth=0, numcolors;
  TIFF *tif;
  const unsigned char *inp;
  int col, row, i;
  unsigned char     *Map = NULL;
  std::vector<unsigned char> buf, tilebuf;
  uint16_t *redcmap, *greencmap, *bluecmap;

  colormap_t  Colormap;	/* The Pixrect Colormap */
  unsigned char      red[256], green[256], blue[256];

  int readmode;

  int cellfp;
  CELL *cell;
  struct Cell_head cellhd{};
  struct Colors cellcolor;
  struct Colors bwcolors;
  struct Colors *pbwcolr = &bwcolors;
  struct Option *inopt, *outopt;
  struct Flag *vflag;
  struct GModule *module;

  uint16_t	bitspersample,
    samplesperpixel,
    photometric;
  uint32_t	width,
    height;
  uint32_t tilewidth = 0, tilelength = 0;
  size_t tilesize = 0, tilerowsize = 0, tiles_across = 0;
  int Bands = 0;
  int x;
  int outred, outgrn, outblu;
  char mapred[300], mapgrn[300], mapblu[300];
  CELL *cellr, *cellg, *cellb;

  G_gisinit(argv[0]);

  /* Set description */
  module              = G_define_module();
  module->description = ""\
  "Imports a TIFF (8 or 24 bit) raster file into GRASS raster file(s)";

  vflag = G_define_flag();
  vflag->key		= 'v';
  vflag->description	= "Verbose mode on.";

  inopt = G_define_option();
  inopt->key		= "input";
  inopt->type		= TYPE_STRING;
  inopt->required		= YES;
  inopt->description	= "Name on TIFF file to input.";

  outopt = G_define_option();
  outopt->key		= "output";
  outopt->type		= TYPE_STRING;
  outopt->required	= YES;
  outopt->gisprompt	= "new,cell,raster";
  outopt->description	= "Name of new raster file or band prefix";

  if(G_parser(argc, argv))
    exit(-1);

  Verbose = vflag->answer;
  pbwcolr=&bwcolors;


  /* default image tipe is SCANLINE */
  readmode = READ_IMAGE_BY_SCANLINE;

  inf = inopt->answer;
  tif = TIFFOpen(inf, "r");
  if (tif == NULL)
    G_fatal_error("Error opening TIFF file.");

  TIFFGetFieldDefaulted(tif, TIFFTAG_BITSPERSAMPLE, &bitspersample);
  TIFFGetFieldDefaulted(tif, TIFFTAG_SAMPLESPERPIXEL, &samplesperpixel);
  uint16_t planar;
  TIFFGetFieldDefaulted(tif, TIFFTAG_PLANARCONFIG, &planar);
  if (planar != PLANARCONFIG_CONTIG)
    G_fatal_error("Only contiguous TIFF samples are supported.");
  if (Verbose)
    TIFFPrintDirectory(tif, stderr, 0l);
  if (bitspersample != 1 && bitspersample != 2 &&
      bitspersample != 4 && bitspersample != 8)
    G_fatal_error("Only 1, 2, 4 and 8-bit TIFF samples are supported.");

  switch (samplesperpixel) {
  case 1:
    if (bitspersample == 1)
      depth = 1;
    else
      depth = 8;
    break;
  case 3:
  case 4:
    if (bitspersample != 8)
      G_fatal_error("Color TIFF samples must be 8-bit.");
    depth = 24;
    break;
  default:
    G_fatal_error("Only handle 1-channel gray scale or 3-channel color.");
  }

  if (!TIFFGetField(tif, TIFFTAG_IMAGEWIDTH, &width) ||
      !TIFFGetField(tif, TIFFTAG_IMAGELENGTH, &height) ||
      !width || !height || width > std::numeric_limits<int>::max() ||
      height > std::numeric_limits<int>::max())
    G_fatal_error("Invalid TIFF dimensions.");

  set_cellhd(inf, &cellhd, height, width, Verbose);
  if(G_set_window(&cellhd) < 0)
    G_fatal_error("couldn't set cellhd.");
  cell = G_allocate_cell_buf();
  outf = outopt->answer;
  if (strlen(outf) + 2 >= sizeof(mapred))
    G_fatal_error("Output raster name is too long.");
  G_set_cell_format(0);
  if (Verbose)
    fprintf(stderr, "%ux%ux%d image\n ", width, height, depth);
  if (Verbose)
    fprintf(stderr, "%d bits/sample, %d samples/pixel \n",
	    bitspersample, samplesperpixel);
  numcolors = (1 << bitspersample);

  if (!TIFFGetField(tif, TIFFTAG_PHOTOMETRIC, &photometric))
    G_fatal_error("Missing TIFF photometric interpretation.");
  if ((photometric == PHOTOMETRIC_RGB) != (samplesperpixel >= 3))
    G_fatal_error("Unsupported TIFF channel layout.");
  if(photometric == PHOTOMETRIC_RGB)
  {
    Bands = 1;
    sprintf(mapred,"%s.r",outf);
    if((outred = G_open_cell_new (mapred)) < 0)
      G_fatal_error("Can't open new raster file.");
    cellr = G_allocate_cell_buf();
    sprintf(mapgrn,"%s.g",outf);
    if((outgrn = G_open_cell_new (mapgrn)) < 0)
      G_fatal_error("Can't open new raster file.");
    cellg = G_allocate_cell_buf();
    sprintf(mapblu,"%s.b",outf);
    if((outblu = G_open_cell_new (mapblu)) < 0)
      G_fatal_error("Can't open new raster file.");
    cellb = G_allocate_cell_buf();
  }
  else
  {
    /*if (!(cellfp = G_open_cell_new_random( outf )))*/
    if ((cellfp = G_open_cell_new(outf)) < 0)
     G_fatal_error("New raster file couldn't be opened for writing.");
  }

  G_init_colors(&cellcolor);

  if (TIFFIsTiled(tif)) {

    if (Verbose) fprintf (stderr, "\ntiff file is TILED ");
    readmode = READ_IMAGE_BY_TILE;

    if (!TIFFGetField(tif, TIFFTAG_TILEWIDTH, &tilewidth) ||
        !TIFFGetField(tif, TIFFTAG_TILELENGTH, &tilelength) ||
        !tilewidth || !tilelength)
      G_fatal_error("Invalid TIFF tile dimensions.");

    const tmsize_t tile_bytes = TIFFTileSize(tif);
    const tmsize_t tile_row_bytes = TIFFTileRowSize(tif);
    tiles_across = (width - 1) / tilewidth + 1;
    if (tile_bytes <= 0 || tile_row_bytes <= 0 ||
        static_cast<size_t>(tile_bytes) > tilebuf.max_size() / tiles_across ||
        static_cast<size_t>(tile_row_bytes) > buf.max_size() / tiles_across)
      G_fatal_error("Invalid TIFF tile size.");
    tilesize = static_cast<size_t>(tile_bytes);
    tilerowsize = static_cast<size_t>(tile_row_bytes);
    tilebuf.resize(tilesize * tiles_across);
    buf.resize(tilerowsize * tiles_across);

    if (Verbose)
      fprintf(stderr, " (tiles are %u x %u)\n", tilewidth, tilelength);
  }
  else {
    const tmsize_t scanline = TIFFScanlineSize(tif);
    if (scanline <= 0)
      G_fatal_error("Invalid TIFF scanline size.");
    buf.resize(static_cast<size_t>(scanline));
  }

  if (numcolors == 2 && photometric != PHOTOMETRIC_PALETTE) {
    if (Verbose)
      fprintf(stderr, "monochrome\n ");
    const int zero = photometric == PHOTOMETRIC_MINISWHITE ? 255 : 0;
    G_set_color(0, zero, zero, zero, &cellcolor);
    G_set_color(1, 255 - zero, 255 - zero, 255 - zero, &cellcolor);
    Colormap.map[0] = Colormap.map[1] = Colormap.map[2] = NULL;
  } else {
    switch (photometric) {
    case PHOTOMETRIC_MINISBLACK:
      if (Verbose)
	fprintf(stderr, "%d graylevels (min=black)\n ", numcolors);
      Map = (unsigned char *) malloc(numcolors * sizeof(unsigned char));
      for (i = 0; i < numcolors; i++){
	Map[i] = (255 * i) / (numcolors - 1);
	G_set_color((CELL)(i), Map[i], Map[i], Map[i], &cellcolor);
      }
      break;
    case PHOTOMETRIC_MINISWHITE:
      if (Verbose)
	fprintf(stderr, "%d graylevels (min=white)\n ", numcolors);
      Map = (unsigned char *) malloc(numcolors * sizeof(unsigned char));
      for (i = 0; i < numcolors; i++){
	Map[i] = 255 - ((255 * i) / (numcolors - 1));
	G_set_color((CELL)(i), Map[i], Map[i], Map[i], &cellcolor);
      }
      break;
    case PHOTOMETRIC_RGB:
      if (Verbose) fprintf (stdout, "RGB photometric; 3 band files...\n");
      break;
    case PHOTOMETRIC_PALETTE:
      if (Verbose)
	fprintf(stderr, " %d colormapped\n ", numcolors);
      memset(red, 0, sizeof(red));
      memset(green, 0, sizeof(green));
      memset(blue, 0, sizeof(blue));
      if (!TIFFGetField(tif,TIFFTAG_COLORMAP,&redcmap,
			&greencmap,&bluecmap)
	  ) {
	G_fatal_error("Missing required \"Colormap\"");
	break;
      }
      for (i = 0; i < numcolors; i++) {
	red[i] = CVT(redcmap[i]);
	green[i] = CVT(greencmap[i]);
	blue[i] = CVT(bluecmap[i]);
	G_set_color((CELL)(i), red[i], green[i], blue[i], &cellcolor);
      }
      break;
    case PHOTOMETRIC_MASK:
      G_fatal_error("Don't know how to handle PHOTOMETRIC_MASK");
      break;
    default:
      G_fatal_error("Unknown photometric.");
    }
  }

  for (row = 0; row < height; row++) {

    /* to support more tiff types (tiled and striped)
     * we need to read some more data and then buil a scanline.
     * This way we don-t need to change the rest of the code.
     */
  if (Verbose)
    G_percent (row, height, 2);

    switch (readmode)
    {
      case READ_IMAGE_BY_TILE:
        if (row % tilelength == 0)
        {
        /* read all tiled required to build a pixel row */
          for (size_t tile = 0; tile < tiles_across; ++tile)
          {
            if (TIFFReadTile(tif, tilebuf.data() + tilesize * tile,
                  static_cast<uint32_t>(tile * tilewidth), row, 0, 0) < 0 )
            {
              fprintf(stderr, "Bad data read on tile: x = %u, y = %d\n",
                  static_cast<uint32_t>(tile * tilewidth), row);
              exit(-1);
            }
          }
        }
        /* build row */
        for (size_t tile = 0; tile < tiles_across; ++tile)
        {
          memcpy(buf.data() + tile * tilerowsize,
              tilebuf.data() + tile * tilesize + (row % tilelength) * tilerowsize,
              tilerowsize );
        }
        break;
      case READ_IMAGE_BY_STRIPE:
      case READ_IMAGE_BY_SCANLINE:
        if (TIFFReadScanline(tif, buf.data(), row, 0) < 0)
        {
          fprintf(stderr, "Bad data read on line: %d\n", row);
          exit(-1);
        }
        break;
      default:
        G_fatal_error("Unknown read mode.");
    }

    inp = buf.data();
    switch (photometric)
    {
      case PHOTOMETRIC_RGB:
        for (col = 0; col < width; col++)
        {
          cellr[col] = (int) *inp++;		/* Red */
          cellg[col] = (int) *inp++;		/* Green */
          cellb[col] = (int) *inp++;		/* Blue */
          inp += samplesperpixel - 3;
        }
        if (G_put_raster_row(outred, cellr, CELL_TYPE) < 0 )
          G_fatal_error("Can't write new raster row!!");
        if (G_put_raster_row(outgrn, cellg, CELL_TYPE) < 0 )
          G_fatal_error("Can't write new raster row!!");
        if (G_put_raster_row(outblu, cellb, CELL_TYPE) < 0 )
          G_fatal_error("Can't write new raster row!!");
        break;
      case PHOTOMETRIC_MINISWHITE:
      case PHOTOMETRIC_MINISBLACK:
      case PHOTOMETRIC_PALETTE:
        /* Extract packed samples from the most significant bits first. */
        for (col = 0; col < width; ++col) {
          const size_t bit = static_cast<size_t>(col) * bitspersample;
          const int shift = 8 - bitspersample - bit % 8;
          cell[col] = (inp[bit / 8] >> shift) & (numcolors - 1);
        }
        if (G_put_c_raster_row(cellfp, cell) < 0)
          G_fatal_error("Can't write new raster row");
        break;
      default:
        fprintf(stderr, "%s: unknown photometric (write): %d\n",
                G_program_name(), photometric);
        exit(-1);
    }
  }


  TIFFClose(tif);
  free(Map);
  G_free(cell);

  if (Verbose)
    fprintf(stderr, "Creating SUPPORT Files for %s\n", outf);

  if(Bands){
    if (G_close_cell(outred) < 0 || G_close_cell(outgrn) < 0 ||
        G_close_cell(outblu) < 0)
      G_fatal_error("Can't close RGB raster maps");
    G_free(cellr);
    G_free(cellg);
    G_free(cellb);
  }
  else
  {
    if (G_close_cell(cellfp) < 0)
      G_fatal_error("Can't close TIFF raster map");
  }

  if(Bands)
  {
    G_init_colors(pbwcolr);
    for(x=0;x<256;x++){
      G_set_color((CELL)x, x, x,x, pbwcolr);
    }
    if(G_write_colors(mapred, G_mapset(), pbwcolr) < 0)
      G_fatal_error("Can't write color table!!");
    if(G_write_colors(mapgrn, G_mapset(), pbwcolr) < 0)
      G_fatal_error("Can't write color table!!");
    if(G_write_colors(mapblu, G_mapset(), pbwcolr) < 0)
      G_fatal_error("Can't write color table!!");
    G_free_colors(pbwcolr);
  }
  else
  {
    if (G_write_colors(outf, G_mapset(), &cellcolor) < 0)
      G_fatal_error("Can't write color table");
  }

  G_free_colors(&cellcolor);
  if (Verbose)
    fprintf(stderr, "done.\n");

  exit(0);
}


#define  AFFINE_XSCALE  (0)
#define  AFFINE_XSHIFT  (1)
#define  AFFINE_YSHIFT  (2)
#define  AFFINE_YSCALE  (3)
#define  AFFINE_XORIGIN (4)
#define  AFFINE_YORIGIN (5)
#define  AFFINE_NPARAMS (6)

static void
set_cellhd(char *fname, struct Cell_head *head,
    uint32_t height, uint32_t width, int verbose)
{
  double params[AFFINE_NPARAMS];
  FILE *ftfw = nullptr;

  if (fname == nullptr || head == nullptr)
    G_fatal_error("Got NULL filename or Cell_head structure");

  if (verbose)
    fprintf(stderr, "  Looking for TIFF World file ...   ");

  /* Make sure our file name search doesn't get a directory. */
  std::filesystem::path base(fname);
  /* Find the extension (if it exists). */
  std::string extension = base.extension().string();
  for (char &ch : extension)
    if (ch >= 'A' && ch <= 'Z')
      ch += 'a' - 'A';
  if (extension == ".tif" || extension == ".tiff")
    base.replace_extension();

  /* Find the world file if it exists. */
  for (const char *suffix : {".tfw", ".tifw", ".TIFW", ".TFW"}) {
    const std::string world = base.string() + suffix;
    ftfw = fopen(world.c_str(), "r");
    if (ftfw)
      break;
  }

  if (ftfw) {
    if (fscanf (ftfw, "%lf%lf%lf%lf%lf%lf",
                &params[AFFINE_XSCALE],
                &params[AFFINE_XSHIFT],
                &params[AFFINE_YSHIFT],
                &params[AFFINE_YSCALE],
                &params[AFFINE_XORIGIN],
                &params[AFFINE_YORIGIN]) != AFFINE_NPARAMS)
    {
        G_fatal_error ("reading TIFF world file");
    }

    fclose(ftfw);
    if (params[AFFINE_XSHIFT] != 0.0
        || params[AFFINE_YSHIFT] != 0.0)
    {
      G_warning ("TIFF world file specifies shear factors, but\n"
                   "they are not supported.  Importing TIFF as XY...\n");
      goto force_xy;
    }
    else
    {
      head->ew_res = params[AFFINE_XSCALE];
      head->ns_res = -params[AFFINE_YSCALE];
      head->west = params[AFFINE_XORIGIN] - head->ew_res / 2.0;
      head->east = head->west + head->ew_res * width;
      head->north = params[AFFINE_YORIGIN] + head->ns_res / 2.0;
      head->south = head->north - head->ns_res * height;
      head->zone = G_zone();
      head->proj = G_projection();
      if (verbose)
        fprintf(stderr, "Found it!\n");
    }
  }
  else
  {
force_xy:
    head->north = (double) height;
    head->east  = (double) width;
    head->south = head->west = 0.0;
    head->ns_res = head->ew_res = 1;
    head->zone = 0;
    head->proj = PROJECTION_XY;
    if (verbose)
      fprintf(stderr, "Not Found!\n");
  }
  head->rows = height;
  head->cols = width;
  head->format = 0;
  head->compressed = 0; /* Is this necessary? */

}


/* vim: set softtabstop=2 shiftwidth=2 expandtab: */
