/* Written by Dave Gerdes USA-CERL  Fall 1990
*/
#include <string.h>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <string>
#include <vector>
#include "gis.h"

static int do_rgb(int fd, FILE *output, int nrows, int ncols);
static int targahead_rgb(FILE *output, int nrows, int ncols);
static int targatail_rgb(FILE *output);
static int do_lut(int fd, FILE *output, CELL *cell, int nrows, int ncols);
static int targahead_lut(FILE *output, int nrows, int ncols);
static int targatail_lut(FILE *output);
static int fwrite_short(FILE *output, uint16_t value);
static int fwrite_long(FILE *output, uint32_t value);
static int targa_extension(FILE *output, const struct Cell_head *window);
static int parse_command_line(int argc, char **argv, char **input, std::string &output);

static struct Colors Colors;
static uint32_t Ext_offset;

int main (int argc,char *argv[])
{
    struct Cell_head Window;
    struct GModule *module;
    char *in, *mapset;
    std::string outfile;
    FILE *fp;
    int cf;
    int nrows, ncols;
    int lut;

    G_gisinit (argv[0]);

    /* Set description */
    module              = G_define_module();
    module->description = ""\
    "Exports a GRASS raster file to a 24bit TGA file";

    parse_command_line(argc, argv, &in, outfile);

    /*
    **  Color LUT,  NOT yet implemented
    */
    lut = 0;


    char any_mapset[] = "";
    mapset = G_find_cell(in, any_mapset);
    if (mapset == NULL)
    {
	fprintf (stderr, "%s: %s: cellfile not found\n", argv[0], in);
	exit(1);
    }

    cf = G_open_cell_old (in, mapset);
    if (cf < 0)
	exit(1);

    if (0 > G_read_colors (in, mapset, &Colors))
	exit (1);

    if (G_get_window(&Window) < 0)
        G_fatal_error("Unable to read the current region");
    nrows = G_window_rows();
    ncols = G_window_cols();
    if (nrows <= 0 || ncols <= 0 || nrows > 65535 || ncols > 65535)
        G_fatal_error("TGA dimensions must be between 1 and 65535 pixels");
    const uint64_t pixel_end = 18 + static_cast<uint64_t>(nrows) * ncols * 3;
    if (pixel_end > std::numeric_limits<uint32_t>::max())
        G_fatal_error("TGA image is too large for its extension offset");
    Ext_offset = static_cast<uint32_t>(pixel_end);

    fp = fopen(outfile.c_str(), "wb");
    if (!fp)
        G_fatal_error("Cannot open file '%s' for output", outfile.c_str());

/*    if (!lut || Colors.max-Colors.min > 1024)  Colors struct changed */
    if (!lut)
    {
	targahead_rgb (fp, nrows, ncols);
	do_rgb(cf, fp, nrows, ncols);
	targa_extension (fp, &Window);
	targatail_rgb (fp);
    }
    else
    {
	targahead_lut (fp, nrows, ncols);
	std::vector<CELL> cell(ncols);
        do_lut(cf, fp, cell.data(), nrows, ncols);
	targa_extension (fp, &Window);
	targatail_lut (fp);
    }

    if (fclose(fp) != 0)
        G_fatal_error("Unable to finish writing TGA output");
    G_free_colors(&Colors);
    G_close_cell(cf);
    return 0;
}

int
do_rgb(int cf, FILE *fp, int nrows, int ncols)
{
    std::vector<DCELL> cells(ncols);
    /* for (row = 0; row < nrows; row++) */
    for (int row = nrows - 1; row >= 0; --row) {
        if (G_get_d_raster_row(cf, cells.data(), row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);
        for (DCELL &sample : cells) {
            int red, green, blue;
            G_get_d_raster_color(&sample, &red, &green, &blue, &Colors);
            /* cbuf[0] = r; cbuf[1] = g; cbuf[2] = b; */
            const unsigned char pixel[] = {static_cast<unsigned char>(blue),
                static_cast<unsigned char>(green), static_cast<unsigned char>(red)};
            if (fwrite(pixel, 1, sizeof(pixel), fp) != sizeof(pixel))
                G_fatal_error("Unable to write TGA pixel data");
        }
    }
    return 0;
}

#define FWRITE_ZERO  fwrite (&Zero, 1, 1, fp)

static char Zero = 0;

int
targahead_rgb (FILE *fp, int nrows, int ncols)
{
    char c;

    /* Field 1  ID Length    1 byte */
    FWRITE_ZERO;

    /* Field 2  Color Map Type    1 byte */
    FWRITE_ZERO;

    /* Field 3  Image Type    1 byte */
    c = 2;		/* Uncompressed True-Color */
    fwrite (&c, 1, 1, fp);

    /* Field 4  Color Map Specification  5 bytes */
    fwrite_short (fp, 0);		/* First Entry Index */
    fwrite_short (fp, 0);		/* Color Map Length */
    FWRITE_ZERO;			/* Color Map Entry Size */

    /* Field 5   Image Specification   10 bytes */
    fwrite_short (fp, 0);		/* X origin           5.1 */
    fwrite_short (fp, 0);		/* Y origin           5.2 */
#ifdef FOO
    fwrite_short (fp, nrows-1);		/* Y origin           5.2 */
#endif
    fwrite_short (fp, ncols);		/* Image Width        5.3*/
    fwrite_short (fp, nrows);		/* Image Height       5.4*/
    c = 24;
    fwrite (&c, 1, 1, fp);		/* Pixel Depth        5.5*/
    /* c = 0x20; */			/* Image Descriptor   5.6 */
    /*c = 0x30;*/			/* Image Descriptor   5.6 */
    c = 0x00;				/* Image Descriptor   5.6 */
    fwrite (&c, 1, 1, fp);		/*     origin bottom left */

    /* Field 6   Image ID  (not used) */

    /* Field 7   Color Map Data  (not used) */

    /* Field 8   Image Data  (filled in in main) */

    return 0;
}

/*
** write targa footer
*/
int targatail_rgb (FILE *fp)
{
    const char *s = "TRUEVISION-XFILE.";

    /* Field 28   Extension Area Offset      4 bytes */
    fwrite_long (fp, Ext_offset);	/* set in targa_extension() */
    /* Field 29   Developer Directory Offset 4 bytes */
    fwrite_long (fp, 0);			/* not used */
    /* Field 30-32    Signature, Reserved Char, Terminator */
    fwrite (s, 1, strlen (s)+1, fp);

    return 0;
}

int do_lut(int cf, FILE *fp, CELL *cell, int nrows, int ncols)
{
    int row, col;

    for (row = 0; row < nrows; row++)
    {
	if (G_get_map_row (cf, cell, row) < 0)
	    exit(1);
	for (col = 0; col < ncols; col++)
	{
	    /*
	    G_get_color (cell[col], &r, &g, &b, &Colors);
	    cbuf[0] = r; cbuf[1] = g; cbuf[2] = b;
	    fwrite (cbuf, 1, 3, fp);
	    */
	}
    }

    return 0;
}

int targahead_lut (FILE *fp, int nrows, int ncols)
{
    char c;

    /* Field 1  ID Length    1 byte */
    FWRITE_ZERO;

    /* Field 2  Color Map Type    1 byte */
    FWRITE_ZERO;

    /* Field 3  Image Type    1 byte */
    c = 2;		/* Uncompressed True-Color */
    fwrite (&c, 1, 1, fp);

    /* Field 4  Color Map Specification  5 bytes */
    fwrite_short (fp, 0);		/* First Entry Index */
    fwrite_short (fp, 0);		/* Color Map Length */
    FWRITE_ZERO;			/* Color Map Entry Size */

    /* Field 5   Image Specification   10 bytes */
    fwrite_short (fp, 0);		/* X origin */
    fwrite_short (fp, 0);		/* Y origin */
    fwrite_short (fp, ncols);		/* Image Width */
    fwrite_short (fp, nrows);		/* Image Height */
    c = 24;
    fwrite (&c, 1, 1, fp);		/* Pixel Depth */
    c = 0x20;				/* Image Descriptor */
    fwrite (&c, 1, 1, fp);		/*     origin top left */

    /* Field 6   Image ID  (not used) */

    /* Field 7   Color Map Data  (not used) */

    /* Field 8   Image Data  (filled in in main) */

    return 0;
}

/*
** write targa footer
*/
int targatail_lut (FILE *fp)
{
    return targatail_rgb (fp);
}

/*
**  force  little-endian write for intell compatible format
*/
int fwrite_short(FILE *fp, uint16_t val)
{
    unsigned char c;

    c = val & 0xff;
    fwrite (&c, 1, 1, fp);
    c = (val>>8) & 0xff;
    fwrite (&c, 1, 1, fp);

    return 0;
}

int
fwrite_long(FILE *fp, uint32_t val)
{
    unsigned char c;
    int i;

    for (i = 0 ; i < 4 ; i++)
    {
	c = (val >> 8 * i) & 0xff;
	fwrite (&c, 1, 1, fp);
    }

    return 0;
}

int
targa_extension(FILE *fp, const struct Cell_head *Window)
{
    char buffer[500];
    int i;

    /* Field 10  Extension Size   2 bytes */
    fwrite_short(fp, 495);            /* 495 bytes for version 2.0 TGA */

    /* Field 11  Image Author Name */
    char author[41]{};
    snprintf(author, sizeof(author), "%s", G_whoami());
    fwrite(author, 1, sizeof(author), fp);  /* 40 chars plus NULL */

    /* Field 12  Author Comments  324 Bytes */
    /* Note later fields depend on buffer being full of zeros */
    for (i = 0 ; i < 324 ; i++)
	buffer[i] = 0;
/**/fwrite (buffer, 1, 324, fp);		/* 4 lines 80 chars + nuls */

    /* Field 13  Date/Time        12 bytes */
/**/fwrite (buffer, 1, 12, fp);		       /* 6 shorts  (not used here) */

    /* Field 14   Job Name/ID     41 bytes */
/**/fwrite (buffer, 1, 41, fp);		       /* (not used here) */

    /* Field 15   Job Time         6 bytes */
/**/fwrite (buffer, 1, 6, fp);		       /* (not used here) */

    /* Field 16   Software ID     41 Bytes */
    const char software[41] = "Cell2tga  USA-CERL  GRASS";
    fwrite(software, 1, sizeof(software), fp);

    /* Field 17   Software Version  3 bytes */
    fwrite_short (fp, 100);			/* Version 1.00 */
    fwrite (" ", 1, 1, fp);

    /* Field 18   Key Color 	   4 bytes */
/**/fwrite (buffer, 1, 4, fp);			/* Black */

    /* Field 19  Pixel Aspect Ratio 4 bytes */
    fwrite_short(fp, static_cast<uint16_t>(std::clamp(Window->ew_res, 0.0, 65535.0)));	/* this is the only reason I */
    fwrite_short(fp, static_cast<uint16_t>(std::clamp(Window->ns_res, 0.0, 65535.0)));    /* went through all this crap */

    /* Field 20   Gamma Value     4 bytes */
/**/fwrite (buffer, 1, 4, fp);			/* not used */

    /* Field 21   Color Corr. Offset  4 bytes */
/**/fwrite (buffer, 1, 4, fp);			/* not used */

    /* Field 22   Postage Stamp Offset 4 bytes */
/**/fwrite (buffer, 1, 4, fp);			/* not used */

    /* Field 23   Scan Line Offset    4 bytes */
/**/fwrite (buffer, 1, 4, fp);			/* not used */

    /* Field 24   Attributes Type     1 byte */
/**/fwrite (buffer, 1, 1, fp);			/* not used */


    return 0;
}

/* Use defines cuz current standards keep chaning */

/*  see what I mean?
#define KEY1 "raster"
#define KEY2 "tga"
*/
#define KEY1 "input"
#define KEY2 "output"


int
parse_command_line(int argc, char **argv, char **in, std::string &outfile)
{
    struct Option *rast, *tga;

    rast = G_define_option ();
    rast->key 		= KEY1;
    rast->type 		= TYPE_STRING;
    rast->required	= YES;
    rast->multiple	= NO;
    rast->gisprompt	= "old,cell,raster";
    rast->description	= "Raster file to output to TGA";

    tga = G_define_option ();
    tga->key 		= KEY2;
    tga->type 		= TYPE_STRING;
    tga->required	= NO;
    tga->multiple	= NO;
    tga->description	= "Name of TGA (Targa) output file";

    if (G_parser (argc, argv))
	exit (-1);

    *in = rast->answer;
    outfile = tga->answer ? tga->answer : std::string(*in) + ".tga";
    return 0;
}
