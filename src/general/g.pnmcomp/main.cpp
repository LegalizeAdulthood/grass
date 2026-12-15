
#include <stdio.h>
#include <stdlib.h>
#include <limits>
#include <vector>
#include "gis.h"

static int width, height;
static std::vector<unsigned char> in_buf;
static std::vector<unsigned char> mask_buf;
static std::vector<unsigned char> out_buf;

static void
erase(unsigned char *buf, const char *color)
{
	unsigned char *p = buf;
	int r, g, b;
	unsigned char bg[3];
	int row, col, i;

	if (sscanf(color, "%d:%d:%d", &r, &g, &b) != 3)
		G_fatal_error("Invalid color: %s", color);

	bg[0] = (unsigned char) r;
	bg[1] = (unsigned char) g;
	bg[2] = (unsigned char) b;

	for (row = 0; row < height; row++)
		for (col = 0; col < width; col++)
			for (i = 0; i < 3; i++)
				*p++ = bg[i];
}

static int
read_line(char *buf, int size, FILE *fp)
{
	for (;;)
	{
		if (!fgets(buf, size, fp))
			G_fatal_error("Error reading PPM file.");

		if (buf[0] != '#')
			return 0;
	}
}

static void
read_header(FILE *fp, char *magic, int *maxval)
{
	int ncols, nrows;
	char buf[80];

	read_line(buf, sizeof(buf), fp);

	if (sscanf(buf, "P%c", magic) != 1)
		G_fatal_error("Invalid PPM file.");

	read_line(buf, sizeof(buf), fp);

	if (sscanf(buf, "%d %d", &ncols, &nrows) != 2)
		G_fatal_error("Invalid PPM file.");

	if (ncols != width || nrows != height)
		G_fatal_error(
			"Expecting %dx%d image but got %dx%d image.",
			width, height, ncols, nrows);

	read_line(buf, sizeof(buf), fp);

	if (sscanf(buf, "%d", maxval) != 1 || *maxval < 1 || *maxval > 255)
		G_fatal_error("Invalid PPM file.");
}

static void
read_pnm(const char *filename, unsigned char *buf, int components)
{
	char magic;
	int maxval;
	unsigned char *p;
	int row, col, i;
	FILE *fp;

	fp = fopen(filename, "rb");
	if (!fp)
		G_fatal_error("File '%s' not found", filename);

	read_header(fp, &magic, &maxval);

	switch (magic)
	{
	case '2':
	case '5':
		if (components == 3)
			G_fatal_error("Expecting PPM but got PGM");
		break;
	case '3':
	case '6':
		if (components == 1)
			G_fatal_error("Expecting PGM but got PPM");
		break;
	default:
		G_fatal_error("Invalid magic number: 'P%c'.", magic);
		break;
	}

	p = buf;

	for (row = 0; row < height; row++)
	{
		switch (magic)
		{
		case '2':
			for (col = 0; col < width; col++)
			{
				int y;

				if (fscanf(fp, "%d", &y) != 1)
					G_fatal_error("Invalid PGM file.");
				*p++ = (unsigned char) y;
			}
			break;
		case '3':
			for (col = 0; col < width; col++)
			{
				int r, g, b;

				if (fscanf(fp, "%d %d %d", &r, &g, &b) != 3)
					G_fatal_error("Invalid PPM file.");
				*p++ = (unsigned char) r;
				*p++ = (unsigned char) g;
				*p++ = (unsigned char) b;
			}
			break;
		case '5':
			if (fread(p, 1, width, fp) != width)
				G_fatal_error("Invalid PGM file.");
			p += width;
			break;
		case '6':
			if (fread(p, 3, width, fp) != width)
				G_fatal_error("Invalid PPM file.");
			p += 3 * static_cast<size_t>(width);
			break;
		}
	}

	p = buf;

	for (row = 0; row < height; row++)
		for (col = 0; col < width; col++)
			for (i = 0; i < components; i++)
			{
				*p = *p * 255 / maxval;
				p++;
			}

	fclose(fp);
}

static void
overlay(void)
{
	const unsigned char *p = in_buf.data();
	const unsigned char *q = mask_buf.data();
	unsigned char *r = out_buf.data();
	int row, col, i;

	for (row = 0; row < height; row++)
		for (col = 0; col < width; col++)
		{
			int c1 = *q++;
			int c0 = 255 - c1;

			for (i = 0; i < 3; i++)
			{
				*r = (*r * c0 + *p * c1) / 255;
				p++;
				r++;
			}
		}
}

static void
write_ppm(const char *filename, const unsigned char *buf)
{
	FILE *fp;

	fp = fopen(filename, "wb");
	if (!fp)
		G_fatal_error("Unable to open file '%s'", filename);

	fprintf(fp, "P6\n%d %d\n255\n", width, height);

	if (fwrite(buf, 3 * static_cast<size_t>(width), height, fp) != static_cast<size_t>(height))
		G_fatal_error("Error writing PPM file.");
	if (fclose(fp) != 0)
		G_fatal_error("Error closing PPM file.");
}

int 
main(int argc, char *argv[])
{
	struct GModule *module;
	struct {
		struct Option *in, *mask, *out, *width, *height, *bg;
	} opt;
	int i;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Overlays multiple PPM image files.";

	opt.in = G_define_option();
	opt.in->key		= "input";
	opt.in->type		= TYPE_STRING;
	opt.in->required	= YES;
	opt.in->multiple	= YES;
	opt.in->description	= "Names of input files.";

	opt.mask = G_define_option();
	opt.mask->key		= "mask";
	opt.mask->type		= TYPE_STRING;
	opt.mask->multiple	= YES;
	opt.mask->description	= "Names of mask files.";

	opt.out = G_define_option();
	opt.out->key		= "output";
	opt.out->type		= TYPE_STRING;
	opt.out->required	= YES;
	opt.out->description	= "Name of output file.";

	opt.width = G_define_option();
	opt.width->key		= "width";
	opt.width->type		= TYPE_INTEGER;
	opt.width->required	= YES;
	opt.width->description	= "Image width.";

	opt.height = G_define_option();
	opt.height->key		= "height";
	opt.height->type	= TYPE_INTEGER;
	opt.height->required	= YES;
	opt.height->description	= "Image height.";

	opt.bg = G_define_option();
	opt.bg->key		= "background";
	opt.bg->type		= TYPE_STRING;
	opt.bg->description	= "Background color.";

	if (G_parser(argc, argv) < 0)
		return 1;

	width  = atoi(opt.width->answer);
	height = atoi(opt.height->answer);

	if (width <= 0 || height <= 0 ||
	    static_cast<size_t>(width) > std::numeric_limits<size_t>::max() / 3 / height)
		G_fatal_error("Invalid image dimensions: %d by %d", width, height);
	const size_t pixels = static_cast<size_t>(width) * height;
	in_buf.resize(3 * pixels);
	mask_buf.resize(pixels);
	out_buf.resize(3 * pixels);

	if (opt.bg->answer)
		erase(out_buf.data(), opt.bg->answer);

	for (i = 0; opt.in->answers[i]; i++)
	{
		char *infile = opt.in->answers[i];
		char *maskfile = opt.mask->answer
			? opt.mask->answers[i]
			: NULL;

		if (!maskfile)
			opt.mask->answer = NULL;

		if (maskfile && *maskfile)
		{
			read_pnm(infile, in_buf.data(), 3);
			read_pnm(maskfile, mask_buf.data(), 1);
			overlay();
		}
		else
			read_pnm(infile, out_buf.data(), 3);
	}

	write_ppm(opt.out->answer, out_buf.data());

	return 0;
}
