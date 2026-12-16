/*
 *   r.in.bin
 *
 *   Copyright (C) 2000 by the GRASS Development Team
 *   Author: Bob Covill <bcovill@tekmap.ns.ca>
 *
 *   This program is free software under the GPL (>=v2)
 *   Read the file COPYING coming with GRASS for details.
 *
 */

#include <stdlib.h>
#include <cinttypes>
#include <filesystem>
#include <limits>
#include <string.h>
#include "gis.h"
#include "gmt_grd.h"

typedef unsigned short uint16;
typedef unsigned int uint32;

static double nul_val ;

static void
SwabShort(uint16* wp)
{
	char* cp = (char*) wp;
	int t;

	t = cp[1]; cp[1] = cp[0]; cp[0] = t;
}

static void
SwabLong(uint32* lp)
{
	char* cp = (char*) lp;
	int t;

	t = cp[3]; cp[3] = cp[0]; cp[0] = t;
	t = cp[2]; cp[2] = cp[1]; cp[1] = t;
}

static void
SwabFloat(float* fp)
{
	SwabLong((uint32*) fp);
}

static void
SwabDouble(double *dp)
{
	char* cp = (char*) dp;
	int t;

	t = cp[7]; cp[7] = cp[0]; cp[0] = t;
	t = cp[6]; cp[6] = cp[1]; cp[1] = t;
	t = cp[5]; cp[5] = cp[2]; cp[2] = t;
	t = cp[4]; cp[4] = cp[3]; cp[3] = t;
}

int main (int argc, char *argv[])
{
	char *input;
	char *output;
	char *title;
	FILE *fd;
	int cf;
	struct Cell_head cellhd{};
	CELL *cell;
	FCELL *fcell;
	DCELL *dcell;
	RASTER_MAP_TYPE map_type;
	int row, col;
	int nrows=0, ncols=0;
	int grass_nrows=0, grass_ncols=0;
	int bytes, sflag, swap;
	int no_coord=0, no_dim=0;
	void *x_v;
	char *x_c;
	std::int16_t *x_s;
	std::int32_t *x_i;
	float *x_f;
	double *x_d;
		char *err;
	char dummy[2];
	struct GRD_HEADER header{};
	struct
	{
		struct Option *input, *output, *title, *bytes,
			*north, *south, *east, *west,
			*rows, *cols, *anull;
	} parm;
	struct
	{
		struct Flag *s, *f, *d, *b, *gmt_hd;
	} flag;
	struct GModule *module;
	union {
		int testWord;
		char testByte[4];
	} endianTest;
	int swapFlag;

	G_gisinit (argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"Import a binary raster file into a GRASS raster map layer.";

	flag.s = G_define_flag();
	flag.s->key = 's';
	flag.s->description = "Signed data (high bit means negative value)";

	flag.f = G_define_flag();
	flag.f->key = 'f';
	flag.f->description = "Import as Floating Point Data (default: Integer)";

	flag.d = G_define_flag();
	flag.d->key = 'd';
	flag.d->description = "Import as Double Precision Data (default: Integer)";

	flag.b = G_define_flag();
	flag.b->key = 'b';
	flag.b->description = "Byte Swap the Data During Import";

	flag.gmt_hd = G_define_flag();
	flag.gmt_hd->key = 'h';
	flag.gmt_hd->description = "Get region info from GMT style header";

	parm.input = G_define_option();
	parm.input->key = "input";
	parm.input->type = TYPE_STRING;
	parm.input->required = YES;
	parm.input->description = "Bin raster file to be imported";
	parm.input->gisprompt = "file,file,file";

	parm.output = G_define_option();
	parm.output->key = "output";
	parm.output->type = TYPE_STRING;
	parm.output->required = YES;
	parm.output->description = "Name for resultant raster map";
	parm.output->gisprompt = "any,cell,raster";

	parm.title = G_define_option();
	parm.title->key = "title";
	parm.title->key_desc = "\"phrase\"";
	parm.title->type = TYPE_STRING;
	parm.title->required = NO;
	parm.title->description = "Title for resultant raster map";

	parm.bytes = G_define_option();
	parm.bytes->key = "bytes";
	parm.bytes->type = TYPE_INTEGER;
	parm.bytes->answer = "1";
	parm.bytes->required = NO;
	parm.bytes->description = "Number of bytes per cell (1, 2, 4)" ;

	parm.north = G_define_option();
	parm.north->key = "north";
	parm.north->type = TYPE_DOUBLE;
	parm.north->required = NO;
	parm.north->description = "Northern limit of geographic region (outer edge)" ;

	parm.south = G_define_option();
	parm.south->key = "south";
	parm.south->type = TYPE_DOUBLE;
	parm.south->required = NO;
	parm.south->description = "Southern limit of geographic region (outer edge)" ;

	parm.east = G_define_option();
	parm.east->key = "east";
	parm.east->type = TYPE_DOUBLE;
	parm.east->required = NO;
	parm.east->description = "Eastern limit of geographic region (outer edge)" ;

	parm.west = G_define_option();
	parm.west->key = "west";
	parm.west->type = TYPE_DOUBLE;
	parm.west->required = NO;
	parm.west->description = "Western limit of geographic region (outer edge)" ;

	parm.rows = G_define_option();
	parm.rows->key = "rows";
	parm.rows->type = TYPE_DOUBLE;
	parm.rows->required = NO;
	parm.rows->description = "Number of rows";

	parm.cols = G_define_option();
	parm.cols->key = "cols";
	parm.cols->type = TYPE_DOUBLE;
	parm.cols->required = NO;
	parm.cols->description = "Number of columns";

	parm.anull= G_define_option();
	parm.anull->key = "anull";
	parm.anull->type = TYPE_DOUBLE;
	parm.anull->required = NO;
	parm.anull->description = "Set Value to NULL";

	if (G_parser(argc,argv))
		exit(1);
	input = parm.input->answer;
	output = parm.output->answer;
	if ((title = parm.title->answer) != nullptr)
		G_strip (title);

	if (flag.f->answer)
		bytes = 4;
	else if (flag.d->answer)
		bytes = 8;
	else
		if (sscanf(parm.bytes->answer,"%d%1s",&bytes, dummy) != 1)
			return 1;
	if (!flag.d->answer && bytes != 1 && bytes != 2 && bytes != 4)
		G_fatal_error("Expected one, two, or four bytes per integer cell");
	sflag = flag.s->answer;

	swap = 0;
	if (flag.b->answer) {
		swap = 1;
		fprintf(stderr, "Byte Swapping Turned On!\n");
	}

	/* Check Endian State of Host Computer*/
	endianTest.testWord = 1;
	if (endianTest.testByte[0] == 1) {
		swapFlag = 1; /*true: little endian */
		if (swap == 1) swapFlag = 0; /* Swapping enabled */
	} else {
		swapFlag = 0;
		if (swap == 1) swapFlag = 1; /* Swapping enabled */
	}

	cellhd.zone = G_zone();
	cellhd.proj = G_projection();

	if (!flag.gmt_hd->answer) { /* NO GMT header */
		if ((parm.rows->answer != nullptr) != (parm.cols->answer != nullptr))
			G_fatal_error("Provide both rows and columns");

		/* Check for optional parameters */
		if (!parm.north->answer && !parm.south->answer && !parm.east->answer && !parm.west->answer) {
			no_coord = 1;
			/* No coordinates provided */
		}
		if (!parm.rows->answer && !parm.cols->answer) {
			no_dim = 1;
			/* No dimensions provided */
		}
		/* Done check */


/* CASE 0 - Not enough parameters - exit */
		if (no_dim == 1 && no_coord == 1) {
			char msg[100];
			sprintf (msg, "Missing parameters ...\nMust provide at least [north= south= east= west=] OR [r=	 c=]\n" );
			G_fatal_error("%s", msg);
		}
/* CASE 1 - All parameters supplied */
        if (no_coord == 0 && no_dim == 0) { /* Get all parmameters */
	if (!parm.north->answer || !parm.south->answer || !parm.west->answer || !parm.east->answer)
		G_fatal_error("You have to provide all limits of geographic region (n,s,e,w)");
        if (! G_scan_northing(parm.north->answer, &cellhd.north, cellhd.proj)) return 1;
        if (! G_scan_northing(parm.south->answer, &cellhd.south, cellhd.proj)) return 1;
        if (! G_scan_easting (parm.east->answer,  &cellhd.east,  cellhd.proj)) return 1;
        if (! G_scan_easting (parm.west->answer,  &cellhd.west,  cellhd.proj)) return 1;
        if (sscanf(parm.rows->answer,"%d%1s",&cellhd.rows, dummy) != 1) return 1;
        if (sscanf(parm.cols->answer,"%d%1s",&cellhd.cols, dummy) != 1) return 1;
        }

/* CASE 2 - Get only rows and columns and calculate N S E W */
/* Only works with resolution = 1 */
        if (no_dim == 0 && no_coord == 1) { /* Get rows and cols only */
        if (sscanf(parm.rows->answer,"%d%1s",&cellhd.rows, dummy) != 1
        || cellhd.rows <= 0) return 1;
        if (sscanf(parm.cols->answer,"%d%1s",&cellhd.cols, dummy) != 1
        || cellhd.cols <= 0) return 1;
        cellhd.north = (double)cellhd.rows;
        cellhd.south = 0.;
        cellhd.east = (double)cellhd.cols;
        cellhd.west = 0.;
        fprintf(stderr, "Using N=%f S=%f E=%f W=%f\n", cellhd.north, cellhd.south, cellhd.east, cellhd.west);
        }


/* CASE 3 - Get only N S E & W */
/* No rows and columns supplied - calculate from parameters */
/* Assumes 1x1 resolution */
		if (no_coord == 0 && no_dim == 1) { /* Get n, s, e, w */
			if (!parm.north->answer || !parm.south->answer || !parm.west->answer || !parm.east->answer)
			  G_fatal_error("You have to provide all limits of geographic region (n,s,e,w)");
			if (! G_scan_northing(parm.north->answer, &cellhd.north, cellhd.proj)) return 1;
			if (! G_scan_northing(parm.south->answer, &cellhd.south, cellhd.proj)) return 1;
			if (! G_scan_easting (parm.east->answer,  &cellhd.east,	 cellhd.proj)) return 1;
			if (! G_scan_easting (parm.west->answer,  &cellhd.west,	 cellhd.proj)) return 1;

		/* Calculate rows and cols */
		cellhd.rows = (int)cellhd.north-cellhd.south;
		cellhd.cols = (int)cellhd.east-cellhd.west;
		fprintf(stderr, "Using rows=%d cols=%d\n", cellhd.rows, cellhd.cols);
		} /* DONE */
		}


	if (parm.anull->answer !=NULL)
		sscanf(parm.anull->answer, "%lf", &nul_val);

	fd = fopen(input, "rb");
	if (fd == NULL)
	{
		perror (input);
		G_usage();
		exit(-1) ;
	}

	/* Read binary GMT style header */
	if (flag.gmt_hd->answer) {
		if (fread(&header.nx, sizeof(int), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.ny, sizeof(int), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.node_offset, sizeof(int), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (swapFlag == 0 && fread(&header.node_offset, sizeof(int), 1, fd) != 1)
			G_fatal_error("Truncated GMT header");

		if (fread(&header.x_min, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.x_max, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.y_min, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.y_max, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.z_min, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.z_max, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.x_inc, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.y_inc, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.z_scale_factor, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.z_add_offset, sizeof(double), 1, fd) != 1) G_fatal_error("Truncated GMT header");

		if (fread(&header.x_units, sizeof(char[GRD_UNIT_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.y_units, sizeof(char[GRD_UNIT_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.z_units, sizeof(char[GRD_UNIT_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.title, sizeof(char[GRD_TITLE_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.command, sizeof(char[GRD_COMMAND_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");
		if (fread(&header.remark, sizeof(char[GRD_REMARK_LEN]), 1, fd) != 1) G_fatal_error("Truncated GMT header");

		cellhd.cols = header.nx;
		cellhd.rows = header.ny;
		cellhd.west = header.x_min;
		cellhd.east = header.x_max;
		cellhd.south = header.y_min;
		cellhd.north = header.y_max;
		cellhd.ew_res = header.x_inc;
		cellhd.ns_res = header.y_inc;

		if (swap == 1) {
			/* Swapping Header Values */
			SwabLong((uint32 *)&cellhd.cols);
			SwabLong((uint32 *)&cellhd.rows);
			SwabDouble(&cellhd.west);
			SwabDouble(&cellhd.east);
			SwabDouble(&cellhd.south);
			SwabDouble(&cellhd.north);
			SwabDouble(&cellhd.ew_res);
			SwabDouble(&cellhd.ns_res);
		}

		nrows = cellhd.rows;
		ncols = cellhd.cols;
		/* Adjust Cell Header to match resolution */
		if ((err = G_adjust_Cell_head(&cellhd, 0, 0)) != nullptr) {
			fprintf(stderr, "%s\n", err);
			return 1;
		}
	grass_nrows = cellhd.rows;
	grass_ncols = cellhd.cols;
	}

	if (!flag.gmt_hd->answer) {
		if (cellhd.rows <= 0 || cellhd.cols <= 0)
			G_fatal_error("Raster dimensions must be positive");
		/* Adjust Cell Header to New Values */
		if ((err = G_adjust_Cell_head(&cellhd, 1, 1)) != nullptr) {
			fprintf(stderr, "%s\n", err);
			return 1;
		}
	grass_nrows = nrows = cellhd.rows;
	grass_ncols = ncols = cellhd.cols;
	}

	if(G_set_window (&cellhd) < 0)
		exit(3);

	if (grass_nrows != G_window_rows())
	{
		fprintf (stderr, "OOPS: rows changed from %d to %d\n", grass_nrows, G_window_rows());
		exit(1);
	}
	if (grass_ncols != G_window_cols())
	{
		fprintf (stderr, "OOPS: cols changed from %d to %d\n", grass_ncols, G_window_cols());
		exit(1);
	}

	/* Check the size against the binary raster and optional GMT header. */
	std::error_code file_error;
	const std::uintmax_t file_size = std::filesystem::file_size(input, file_error);
	const std::uintmax_t header_size = flag.gmt_hd->answer ? (swapFlag ? 892 : 896) : 0;
	if (file_error)
		G_fatal_error("Cannot determine input file size: %s", file_error.message().c_str());
	if (nrows <= 0 || ncols <= 0 || grass_nrows > nrows || grass_ncols > ncols ||
	    ncols > std::numeric_limits<int>::max() / bytes)
		G_fatal_error("Raster dimensions do not match the input header");
	const std::uintmax_t row_bytes = static_cast<std::uintmax_t>(ncols) * bytes;
	if (file_size < header_size ||
	    (file_size - header_size) % row_bytes != 0 ||
	    (file_size - header_size) / row_bytes != static_cast<std::uintmax_t>(nrows))
		G_fatal_error("File size %" PRIuMAX " does not match the raster dimensions and sample size", file_size);

	if (flag.f->answer) {
		map_type = FCELL_TYPE;
		fcell = G_allocate_f_raster_buf();
	} else if (flag.d->answer) {
		map_type = DCELL_TYPE;
		dcell = G_allocate_d_raster_buf();
	} else {
		cell = G_allocate_c_raster_buf();
		map_type = CELL_TYPE;
	}

	cf = G_open_raster_new(output, map_type);
	if (cf < 0)
	{
		char msg[100];
		sprintf (msg, "unable to create raster map %s", output);
		G_fatal_error("%s", msg);
		exit(1);
	}

	x_v = G_malloc(ncols * bytes);
	x_f = (float *) x_v;
	x_d = (double *) x_v;
	x_i = static_cast<std::int32_t *>(x_v);
	x_s = static_cast<std::int16_t *>(x_v);
	x_c = (char *)  x_v;

	if( cellhd.proj == PROJECTION_LL && cellhd.ew_res/cellhd.ns_res > 10. ) /* TODO: find a reasonable value */
		G_warning("East-West (ewres: %f) and North-South (nwres: %f) resolution differ significantly. Did you assign east= and west= correctly?", cellhd.ew_res, cellhd.ns_res);

	fprintf(stderr, "Percent Complete: ");
	for (row = 0; row < grass_nrows; row++)
	{
		if (fread (x_v, bytes * ncols, 1, fd) != 1)
		{
			char msg[100];
			G_unopen_cell (cf);
			sprintf (msg, "Conversion failed at row %d\n", row);
			G_fatal_error("%s", msg);
			exit(1);
		}

		for (col = 0 ; col < grass_ncols; col++ ) {
			if (flag.f->answer) {
				/* Import Float */
				if (swap)
					SwabFloat(&x_f[col]);
				fcell[col] = (FCELL) x_f[col] ;
			} else if (flag.d->answer) {
				/* Import Double */
				if (swap)
					SwabDouble(&x_d[col]);
				dcell[col] = (DCELL) x_d[col] ;
			} else if(bytes == 1) {
				/* Import 1 byte Byte */
				if (sflag)
					cell[col] = (CELL) (signed char) x_c[col];
				else
					cell[col] = (CELL) (unsigned char) x_c[col];
			} else if(bytes == 2) {
				/* Import 2 byte Short */
				if (swap)
					SwabShort(reinterpret_cast<uint16 *>(&x_s[col]));
				cell[col] = (CELL) x_s[col] ;
			} else {
				/* Import 4 byte Int */
				if (swap)
					SwabLong(reinterpret_cast<uint32 *>(&x_i[col]));
				cell[col] = (CELL) x_i[col] ;
			}
			if(parm.anull->answer) {
				if(flag.f->answer) {
					if (fcell[col] == (float)nul_val)
						G_set_f_null_value(&fcell[col], 1);
				} else if (flag.d->answer) {
					if (dcell[col] == nul_val)
						G_set_d_null_value(&dcell[col], 1);
				} else {
					if (static_cast<double>(cell[col]) == nul_val)
						G_set_c_null_value(&cell[col], 1);
				}
			}
		}

		const int written = flag.f->answer ? G_put_f_raster_row(cf, fcell) :
		                    flag.d->answer ? G_put_d_raster_row(cf, dcell) :
		                                     G_put_c_raster_row(cf, cell);
		if (written < 0) {
			G_unopen_cell(cf);
			G_fatal_error("Cannot write raster row %d", row);
		}

		G_percent(row + 1, nrows, 2);
	}
	fprintf (stderr, "CREATING SUPPORT FILES FOR %s\n", output);
	fclose(fd);
	G_free(x_v);
	G_free(flag.f->answer ? static_cast<void *>(fcell) :
	       flag.d->answer ? static_cast<void *>(dcell) : static_cast<void *>(cell));
	if (G_close_cell(cf) < 0)
		return 1;
	if (title)
		G_put_cell_title (output, title);

	return (0);
}
