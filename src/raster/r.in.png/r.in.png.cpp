/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       r.in.png
 * AUTHOR(S):    Michael Shapiro - CERL
 *               Alex Shevlakov - sixote@yahoo.com
 *               Glynn Clements - glynn.clements@virgin.net
 * PURPOSE:      Import non-georeferenced Images in PNG format.
 * COPYRIGHT:    (C) 2000-2002 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits>

#include <png.h>

#include "gis.h"

typedef struct
{
    const char suffix[4];
    int active;
    int fd;
    CELL *buf;
    FCELL *fbuf;
    CELL maxval;
    char name[256];
} channel;

#define C_Y 0
#define C_P 1
#define C_R 2
#define C_G 3
#define C_B 4
#define C_A 5

static channel channels[6] = {
    {""},
    {""},
    {".r"},
    {".g"},
    {".b"},
    {".a"}
};

static int Verbose;
static int Header;
static int Float;

static char *input, *output, *title;
static double d_gamma, alpha, t_gamma;
static int ialpha;
static int width, bit_depth;

static png_structp png_ptr;
static png_infop info_ptr;

static double gamma_correct(double k)
{
    return pow(k, 1.0 / t_gamma);
}

static int intensity(double k)
{
    return (int) (gamma_correct(k) * 255 + 0.5);
}

static int get_byte(png_bytep *pp)
{
    return *(*pp)++;
}

static int get_png_val(png_bytep *pp, int bit_depth)
{
    const int first = get_byte(pp);
    return bit_depth == 16 ? (first << 8) | get_byte(pp) : first;
}

static void init_channel(channel *c)
{
    if (snprintf(c->name, sizeof(c->name), "%s%s", output, c->suffix) >=
        static_cast<int>(sizeof(c->name)))
        G_fatal_error("Output raster name is too long");

    if (Float)
    {
	c->fd = G_open_fp_cell_new(c->name);
	c->fbuf = G_allocate_f_raster_buf();
    }
    else
    {
	c->fd = G_open_cell_new(c->name);
	c->buf = G_allocate_c_raster_buf();
    }

    if (c->fd < 0)
        G_fatal_error("Unable to open raster <%s>", c->name);
    c->active = 1;
}

static void write_row_int(png_bytep p)
{
    int x, c;
    channel *ch;

    for (x = 0; x < width; x++)
	for (c = 0; c < 6; c++)
	{
	    ch = &channels[c];
	    if (ch->active)
		ch->buf[x] = (CELL) get_png_val(&p, bit_depth);
	}

    if (channels[C_A].active && alpha >= 0)
	for (c = 0; c < 6; c++)
	{
	    ch = &channels[c];
	    if (c != C_A && ch->active)
		for (x = 0; x < width; x++)
		    if (channels[C_A].buf[x] <= ialpha)
			G_set_c_null_value(&ch->buf[x], 1);
	}

    for (c = 0; c < 6; c++)
    {
	ch = &channels[c];
	if (ch->active && G_put_c_raster_row(ch->fd, ch->buf) < 0)
            png_error(png_ptr, "Unable to write raster row");
    }
}

static void write_row_float(png_bytep p)
{
    int x, c;
    channel *ch;

    for (x = 0; x < width; x++)
	for (c = 0; c < 6; c++)
	{
	    ch = &channels[c];
	    if (ch->active)
		ch->fbuf[x] = (FCELL) get_png_val(&p, bit_depth)
		    / ch->maxval;
	}

    if (t_gamma != 1.0)
	for (c = 0; c < 6; c++)
	{
	    ch = &channels[c];
	    if (c != C_A && ch->active)
		for (x = 0; x < width; x++)
		    ch->fbuf[x] = gamma_correct(ch->fbuf[x]);
	}

    if (channels[C_A].active && alpha >= 0)
	for (c = 0; c < 6; c++)
	{
	    ch = &channels[c];
	    if (c != C_A && ch->active)
		for (x = 0; x < width; x++)
		    if (channels[C_A].fbuf[x] <= alpha)
			G_set_f_null_value(&ch->fbuf[x], 1);
	}

    for (c = 0; c < 6; c++)
    {
	ch = &channels[c];
	if (ch->active && G_put_f_raster_row(ch->fd, ch->fbuf) < 0)
            png_error(png_ptr, "Unable to write raster row");
    }
}

static void write_colors_int(int c)
{
    channel *ch = &channels[c];
    CELL i0 = 0;
    CELL i1 = ch->maxval;
    struct Colors colors;
    int i;

    G_init_colors(&colors);

    if (png_get_color_type(png_ptr, info_ptr) == PNG_COLOR_TYPE_PALETTE)
    {
        png_colorp palette;
        int palette_size;
        if (!png_get_PLTE(png_ptr, info_ptr, &palette, &palette_size))
            png_error(png_ptr, "Missing PNG palette");
	for (i = 0; i < palette_size; i++)
	{
	    png_colorp col = &palette[i];
	    G_set_color((CELL) i, col->red, col->green, col->blue, &colors);
	}
    }
    else if (c == C_A || t_gamma == 1.0)
	G_add_c_raster_color_rule(&i0,   0,   0,   0,
				  &i1, 255, 255, 255,
				  &colors);
    else
	for (i = 0; i <= i1; i++)
	{
	    int v = intensity((double) i / i1);
	    G_set_color((CELL) i, v, v, v, &colors);
	}

    G_write_colors(ch->name, G_mapset(), &colors);
    G_free_colors(&colors);
}

static void write_colors_float(int c)
{
    channel *ch = &channels[c];
    FCELL i0 = 0.0;
    FCELL i1 = 1.0;
    struct Colors colors;

    G_init_colors(&colors);

    G_add_f_raster_color_rule(&i0,   0,   0,   0,
			      &i1, 255, 255, 255,
			      &colors);

    G_write_colors(ch->name, G_mapset(), &colors);
    G_free_colors(&colors);
}

static void print_header(void)
{
    char gamma_string[80] = "";
    const char *type_string = "";
    const char *alpha_string = "";

    switch (png_get_color_type(png_ptr, info_ptr))
    {
    case PNG_COLOR_TYPE_GRAY:
	type_string = "gray";
	alpha_string = "";
	break;

    case PNG_COLOR_TYPE_GRAY_ALPHA:
	type_string = "gray";
	alpha_string = "+alpha";
	break;

    case PNG_COLOR_TYPE_PALETTE:
	type_string = "palette";
	alpha_string = "";
	break;

    case PNG_COLOR_TYPE_RGB:
	type_string = "truecolor";
	alpha_string = "";
	break;

    case PNG_COLOR_TYPE_RGB_ALPHA:
	type_string = "truecolor";
	alpha_string = "+alpha";
	break;
    }

    if (png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS))
	alpha_string = "+transparency";

    double gamma;
    if (png_get_gAMA(png_ptr, info_ptr, &gamma))
	sprintf(gamma_string, ", image gamma = %4.2f", gamma);

    const int depth = png_get_bit_depth(png_ptr, info_ptr);
    fprintf(stderr, "%u x %u image, %d bit%s %s%s%s%s\n",
            static_cast<unsigned>(png_get_image_width(png_ptr, info_ptr)),
            static_cast<unsigned>(png_get_image_height(png_ptr, info_ptr)),
            depth, depth > 1 ? "s" : "", type_string, alpha_string,
            gamma_string, png_get_interlace_type(png_ptr, info_ptr) ?
                ", Adam7 interlaced" : "");
}

static void read_png(void)
{
    png_byte sig_buf[8];
    png_bytep png_buffer;
    png_bytep *png_rows = nullptr;
    size_t linesize;
    struct Cell_head cellhd;
    int y, c;
    png_color_8p sig_bit;
    int sbit, interlace;
    double f_gamma;
    FILE *ifp;

    /* initialize input stream and PNG library */

    ifp = fopen(input, "rb");
    if (!ifp)
	G_fatal_error("unable to open PNG file %s", input);

    if (fread(sig_buf, sizeof(sig_buf), 1, ifp) != 1)
	G_fatal_error("input file empty or too short");

    if (png_sig_cmp(sig_buf, 0, sizeof(sig_buf)) != 0)
	G_fatal_error("input file not a PNG file");

    png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!png_ptr)
	G_fatal_error("cannot allocate PNG structure");

    info_ptr = png_create_info_struct(png_ptr);
    if (!info_ptr)
	G_fatal_error("cannot allocate PNG structures");

    if (setjmp(png_jmpbuf(png_ptr))) {
        for (const channel &ch : channels)
            if (ch.active)
                G_unopen_cell(ch.fd);
        png_destroy_read_struct(&png_ptr, &info_ptr, nullptr);
        fclose(ifp);
        G_fatal_error("PNG error");
    }

    png_init_io(png_ptr, ifp);
    png_set_sig_bytes(png_ptr, sizeof(sig_buf));

    png_read_info(png_ptr, info_ptr);

    if (Header || Verbose)
	print_header();

    if (Header)
    {
        png_destroy_read_struct(&png_ptr, &info_ptr, nullptr);
	fclose(ifp);
	exit(0);
    }

    /* read image parameters and set up data conversions */

    const int source_depth = png_get_bit_depth(png_ptr, info_ptr);
    const bool transparency =
        png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS) != 0;
    const bool palette_to_rgb = Float &&
        png_get_color_type(png_ptr, info_ptr) == PNG_COLOR_TYPE_PALETTE;
    if (source_depth < 8)
	png_set_packing(png_ptr);

    sbit = png_get_sBIT(png_ptr, info_ptr, &sig_bit);
    if (sbit)
        png_set_shift(png_ptr, sig_bit);

    if (!png_get_gAMA(png_ptr, info_ptr, &f_gamma))
	f_gamma = 0.0;

    if (transparency)
	png_set_tRNS_to_alpha(png_ptr);

    if (palette_to_rgb)
        png_set_palette_to_rgb(png_ptr);

    interlace = png_set_interlace_handling(png_ptr) > 1;
    png_read_update_info(png_ptr, info_ptr);
    bit_depth = png_get_bit_depth(png_ptr, info_ptr);

    const png_uint_32 png_width = png_get_image_width(png_ptr, info_ptr);
    const png_uint_32 png_height = png_get_image_height(png_ptr, info_ptr);
    if (png_width > std::numeric_limits<int>::max() ||
        png_height > std::numeric_limits<int>::max())
        G_fatal_error("PNG dimensions are too large");
    width = static_cast<int>(png_width);
    const int height = static_cast<int>(png_height);

    t_gamma = (f_gamma != 0.0 && d_gamma != 0.0)
	? f_gamma * d_gamma
	: 1.0;

    /* allocate input buffer */

    linesize = png_get_rowbytes(png_ptr, info_ptr);
    if (interlace && (std::numeric_limits<size_t>::max() / height < linesize ||
                     std::numeric_limits<size_t>::max() / height < sizeof(png_bytep)))
        G_fatal_error("Interlaced PNG is too large");
    png_buffer = static_cast<png_bytep>(G_malloc(interlace ?
        height * linesize : linesize));

    if (interlace)
    {
	png_rows = static_cast<png_bytep *>(G_malloc(height * sizeof(png_bytep)));
	for (y = 0; y < height; y++)
	    png_rows[y] = png_buffer + y * linesize;
    }

    /* initialize cell header */

    if(G_get_window(&cellhd) < 0)
	G_fatal_error("Unable to get window");

    cellhd.rows = height;
    cellhd.cols = width;
    cellhd.north = cellhd.rows;
    cellhd.south = 0.0;
    cellhd.east = cellhd.cols;
    cellhd.west = 0.0;
    cellhd.ns_res = 1;
    cellhd.ew_res = 1;

    if (G_set_window(&cellhd) < 0)
	G_fatal_error("Unable to set window");

    /* initialize channel information */

    switch (png_get_color_type(png_ptr, info_ptr))
    {
    case PNG_COLOR_TYPE_GRAY:
	init_channel(&channels[C_Y]);
	break;

    case PNG_COLOR_TYPE_GRAY_ALPHA:
	init_channel(&channels[C_Y]);
	init_channel(&channels[C_A]);
	break;

    case PNG_COLOR_TYPE_PALETTE:
	init_channel(&channels[C_P]);
	break;

    case PNG_COLOR_TYPE_RGB:
	init_channel(&channels[C_R]);
	init_channel(&channels[C_G]);
	init_channel(&channels[C_B]);
	break;

    case PNG_COLOR_TYPE_RGB_ALPHA:
	init_channel(&channels[C_R]);
	init_channel(&channels[C_G]);
	init_channel(&channels[C_B]);
	init_channel(&channels[C_A]);
	break;
    }

    const int sample_bits = transparency || palette_to_rgb ?
        bit_depth : source_depth;
    for (channel &ch : channels)
        ch.maxval = (1 << sample_bits) - 1;
    if (sbit)
    {
        const int significant_bits[] = {sig_bit->gray, 0, sig_bit->red,
            sig_bit->green, sig_bit->blue, sig_bit->alpha};
        for (int index = 0; index < 6; ++index)
            if (significant_bits[index] > 0)
                channels[index].maxval = (1 << significant_bits[index]) - 1;
    }
    ialpha = static_cast<int>(alpha * channels[C_A].maxval);

    /* read image and write raster layers */

    if (interlace)
	png_read_image(png_ptr, png_rows);

    for (y = 0; y < height; y++)
    {
	png_bytep p;

	if (interlace)
	    p = png_rows[y];
	else
	{
	    png_read_row(png_ptr, png_buffer, NULL);
	    p = png_buffer;
	}

	if (Float)
	    write_row_float(p);
	else
	    write_row_int(p);
    }

    png_read_end(png_ptr, NULL);

    fclose(ifp);

    /* close output files */

    for (c = 0; c < 6; c++)
    {
	channel *ch = &channels[c];

	if (!ch->active)
	    continue;

	G_close_cell(ch->fd);

	if (Float)
	    G_free(ch->fbuf);
	else
	    G_free(ch->buf);
    }

    /* write title and color table */

    if (Verbose)
	fprintf(stderr, "CREATING SUPPORT FILES FOR %s\n", output);

    for (c = 0; c < 6; c++)
    {
	channel *ch = &channels[c];

	if (!ch->active)
	    continue;

	if (title && *title)
	    G_put_cell_title(ch->name, title);

	if (Float)
	    write_colors_float(c);
	else
	    write_colors_int(c);
    }

    G_free(png_buffer);
    if (interlace)
	G_free(png_rows);

    png_destroy_read_struct(&png_ptr, &info_ptr, NULL);
}

int main(int argc, char *argv[])
{
    struct Option *inopt, *outopt, *titleopt, *gammaopt, *alphaopt;
    struct Flag *fflag, *vflag, *hflag;
    struct GModule *module;

    G_gisinit(argv[0]);

    module = G_define_module();
    module->description = "Import non-georeferenced PNG format image.";

    inopt = G_define_option();
    inopt->key		= "input";
    inopt->type		= TYPE_STRING;
    inopt->required	= YES;
    inopt->description	= "Name of input PNG file.";

    outopt = G_define_option();
    outopt->key		= "output";
    outopt->type	= TYPE_STRING;
    outopt->required	= YES;
    outopt->gisprompt	= "new,cell,raster";
    outopt->description	= "Name of new raster file.";

    titleopt = G_define_option();
    titleopt->key	= "title";
    titleopt->type	= TYPE_STRING;
    titleopt->required	= NO;
    titleopt->description	= "Title for new raster file.";

    gammaopt = G_define_option();
    gammaopt->key	= "gamma";
    gammaopt->type	= TYPE_DOUBLE;
    gammaopt->required	= NO;
    gammaopt->description	= "Display gamma.";

    alphaopt = G_define_option();
    alphaopt->key	= "alpha";
    alphaopt->type	= TYPE_DOUBLE;
    alphaopt->required	= NO;
    alphaopt->description	= "Alpha threshold.";

    fflag = G_define_flag();
    fflag->key		= 'f';
    fflag->description	= "Create floating-point maps (0.0 - 1.0).";

    hflag = G_define_flag();
    hflag->key		= 'h';
    hflag->description	= "Output image file header only.";

    vflag = G_define_flag();
    vflag->key		= 'v';
    vflag->description	= "Verbose mode on.";

    if(G_parser(argc, argv))
	exit(1);

    input   = inopt->answer;
    output  = outopt->answer;
    title   = titleopt->answer;
    d_gamma = gammaopt->answer ? atof(gammaopt->answer) : 0.0;
    alpha   = alphaopt->answer ? atof(alphaopt->answer) : -1.0;
    if (alphaopt->answer && !(alpha >= 0 && alpha <= 1))
        G_fatal_error("Alpha threshold must be between 0 and 1");

    Float   = fflag->answer;
    Verbose = vflag->answer;
    Header  = hflag->answer;

    read_png();

    return 0;
}

