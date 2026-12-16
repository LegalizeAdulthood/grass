/* r.in.mat
 * $Id$
 *
 * Input a GRASS raster file from a MAT-File (version 4).
 *
 *   Copyright (C) 2004 by the GRASS Development Team
 *   Author: Hamish Bowman, University of Otago, New Zealand
 *
 *   This program is free software under the GPL (>=v2)
 *   Read the COPYING file that comes with GRASS for details.
 *
 *   Code follows r.out.mat, which follows r.out.bin to a certain
 *   extent, which in turn follows r.out.ascii, which is really old.
 *
 *
 *  ARRAY MUST CONTAIN THE FOLLOWING MATRIX :
 *    map_data             with the map data
 *
 *  AND OPTIONALLY :
 *    map_name             name for new map (max 64 chars, normal rules apply)
 *    map_title            contains map title
 *
 *  THESE MUST BE PRESENT UNLESS USING THE "XY" PROJECTION :
 *    map_northern_edge
 *    map_southern_edge    in decimal form (ie not DDD:MM:SS)
 *    map_eastern_edge
 *    map_western_edge
 *
 *  ALL OTHER MATRICES WILL BE PASSED OVER. (cleanly, I hope)
 *
 *   tip: Save a version 4 MAT-File with the command "save filename.mat map_* -v4"
 */

/* #define DEBUG */

#include <algorithm>
#include <cinttypes>
#include <limits>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gis.h"

/* typedef unsigned short uint16;
typedef unsigned int uint32; */

/* is_nan():  fn to test if incoming data point is either a IEEE NaN or a GRASS CELL null */
int is_nan(void *value, RASTER_MAP_TYPE type);


static void read_mat(FILE *file, void *data, size_t width, size_t count, bool swap)
{
    if (fread(data, width, count, file) != count)
        G_fatal_error("Truncated MATLAB v4 file");
    if (swap && width > 1) {
        auto *bytes = static_cast<unsigned char *>(data);
        for (size_t i = 0; i < count; ++i, bytes += width)
            std::reverse(bytes, bytes + width);
    }
}

static void discard_mat(FILE *file, size_t bytes)
{
    unsigned char buffer[4096];
    while (bytes) {
        const size_t count = std::min(bytes, sizeof(buffer));
        read_mat(file, buffer, 1, count, false);
        bytes -= count;
    }
}

int main(int argc, char *argv[]) {

    int i,row,col; /* counters */

    int machine_endianness, file_endianness, endian_mismatch;  /* 0=little, 1=big */
    union {
	int testWord;
	char testByte[4];
    } endianTest;

    int data_format; /* 0=double  1=float  2=32bit signed int  5=8bit unsigned int (ie text) */
    int data_type;   /* 0=numbers  1=text */
    std::int32_t format_block;  /* combo of endianness, 0, data_format, and type */
    static std::int32_t realflag = 0;  /* 0=only real values used */
    /* MAT v4 uses signed 32-bit fields for dimensions and flags. */

    char array_name[65];
    std::int32_t name_len;
    std::int32_t mrows, ncols;  /* text/data/map array dimensions*/

    int *pval_i;	/* for misc use */
    float *pval_f;	/* for misc use */
    double *pval_d;	/* for misc use */
    char *buff;	/* for misc use */

    char map_name[65]{}, map_title[1024]{};
    double map_name_d[1024];  /* I'm not sure why you'd save char strings as double, but whatever */

    int have_name, have_data, have_title, have_n, have_s, have_e, have_w;

    char *infile, *outfile;
    struct Cell_head region{};
    void *raster, *rastline_ptr, *array_data = nullptr, *array_ptr;
    RASTER_MAP_TYPE map_type = CELL_TYPE;

    struct Option *inputfile, *outputfile;
    struct Flag *verbose;
    struct GModule *module;

    int cf;
    FILE *fp1;


    G_gisinit(argv[0]);

    module = G_define_module();
    module->description =
	 "Import a binary MAT-File(v4) to a GRASS raster.";


    /* Define the different options */
    inputfile = G_define_option() ;
    inputfile->key	= "input";
    inputfile->type       = TYPE_STRING;
    inputfile->required   = YES;
    inputfile->gisprompt  = "file,file,file" ;
    inputfile->description= "Name of an existing MAT-File(v4)" ;

    outputfile = G_define_option() ;
    outputfile->key	= "output";
    outputfile->type       = TYPE_STRING;
    outputfile->required   = NO;
    outputfile->gisprompt  = "new,cell,raster" ;
    outputfile->description= "Name for the output raster map (override)";

    verbose = G_define_flag();
    verbose->key = 'v';
    verbose->description = "Verbose mode";


    if (G_parser(argc,argv))
	exit(1);



  /******  SETUP  ****************************************************/
    /* Check Endian State of Host Computer*/
    endianTest.testWord = 1;
    if (endianTest.testByte[0] == 1)
	machine_endianness = 0;   /* ie little endian */
    else
	machine_endianness = 1;   /* ie big endian */
    if(verbose->answer)
	fprintf(stdout, "Machine is %s endian.\n", machine_endianness ? "big" : "little");


    infile = inputfile->answer;
    outfile = outputfile->answer;

    /* open bin file for reading */
    fp1 = fopen(infile, "rb");
    if(NULL == fp1)
       G_fatal_error("unable to open input file <%s>", infile);

    have_name = have_data = have_title = 0;
    have_n = have_s = have_e = have_w = 0;

    /* Read the first format word and infer the file byte order. */
    std::int32_t original_format;
    read_mat(fp1, &original_format, sizeof(original_format), 1, false);
    if (fseek(fp1, 0, SEEK_SET) != 0)
        G_fatal_error("Cannot rewind MAT file <%s>", infile);
    std::int32_t swapped_format = original_format;
    auto *format_bytes = reinterpret_cast<unsigned char *>(&swapped_format);
    std::reverse(format_bytes, format_bytes + sizeof(swapped_format));
    const bool native = original_format >= machine_endianness * 1000 &&
                        original_format <= machine_endianness * 1000 + 51;
    file_endianness = native ? machine_endianness : 1 - machine_endianness;
    endian_mismatch = !native;
    if (!native && (swapped_format < file_endianness * 1000 ||
                    swapped_format > file_endianness * 1000 + 51))
        G_fatal_error("Invalid MATLAB v4 format");
    if (verbose->answer)
        fprintf(stdout, "File is %s endian.\n\n", file_endianness ? "big" : "little");

    /****** READ MAP ****************************************************/
    fprintf(stdout, "Reading MAT-File ..\n");
    for (;;) {
        /* Scan for needed array variables. */
        const size_t got = fread(&format_block, 1, sizeof(format_block), fp1);
        if (got == 0 && feof(fp1))
            break;
        if (got != sizeof(format_block))
            G_fatal_error("Truncated MATLAB v4 array header");
        if (endian_mismatch) {
            auto *bytes = reinterpret_cast<unsigned char *>(&format_block);
            std::reverse(bytes, bytes + sizeof(format_block));
        }

        /* Format word: endianness * 1000 + sample format * 10 + array type. */
        const int mode = format_block - file_endianness * 1000;
        data_format = mode / 10;
        data_type = mode % 10;
        if (mode < 0 || mode > 51 || data_format == 3 || data_format == 4 ||
            (data_type != 0 && data_type != 1))
            G_fatal_error("Unsupported MATLAB v4 array (type %d)", format_block);

        /* Read the four-byte dimensions, real/imaginary flag, and name length. */
        read_mat(fp1, &mrows, sizeof(mrows), 1, endian_mismatch);
        read_mat(fp1, &ncols, sizeof(ncols), 1, endian_mismatch);
        read_mat(fp1, &realflag, sizeof(realflag), 1, endian_mismatch);
        read_mat(fp1, &name_len, sizeof(name_len), 1, endian_mismatch);
        if (mrows < 1 || ncols < 1)
            G_fatal_error("Array contains no data");
        if (realflag)
            G_fatal_error("Array contains imaginary data");
        if (name_len < 1 || static_cast<size_t>(name_len) > sizeof(array_name))
            G_fatal_error("Invalid array name length");
        read_mat(fp1, array_name, 1, name_len, false);
        if (array_name[name_len - 1] != '\0')
            G_fatal_error("Invalid array name");
        const size_t samples = static_cast<size_t>(mrows) * ncols;
        if (samples / ncols != static_cast<size_t>(mrows) ||
            samples > std::numeric_limits<size_t>::max() / sizeof(double))
            G_fatal_error("MATLAB array is too large");

#ifdef DEBUG
	fprintf(stderr, "array name     = [%s]\n", array_name);
	fprintf(stderr, "  format block = [%04d]\n", format_block);
	fprintf(stderr, "  data format  = [%d]\n", data_format);
	fprintf(stderr, "  data type    = [%d]\n", data_type);
	fprintf(stderr, "  rows         = [%d]\n", mrows);
	fprintf(stderr, "  cols         = [%d]\n", ncols);
#endif

	if(strcmp(array_name, "map_name") == 0) {
	    have_name = 1;
	    if(mrows != 1 || ncols > 64 || data_type != 1)
		G_fatal_error("invalid 'map_name' array");

	    if(data_format == 5 )
		read_mat(fp1, &map_name, sizeof(char), ncols, endian_mismatch);
	    else if(data_format == 0 ) {   /* sigh.. */
		read_mat(fp1, &map_name_d, sizeof(double), ncols, endian_mismatch);
		for(i=0; i<ncols; i++)
		    map_name[i] = (char) map_name_d[i];
	    }
	    else G_fatal_error("error reading 'map_name' array");

	    map_name[ncols] = '\0';
	    G_strip(map_name);  /* remove leading and trailing whitespace*/
	    #ifdef DEBUG
	    fprintf(stderr, "map name= <%s>\n", map_name);
	    #endif
	}

	else if (strcmp(array_name, "map_northern_edge") == 0) {
	    have_n = 1;
	    if(mrows != 1 || ncols != 1 || data_format != 0 || data_type != 0)
		G_fatal_error("invalid 'map_northern_edge' array");
	    read_mat(fp1, &region.north, sizeof(double), 1, endian_mismatch);
	    #ifdef DEBUG
	    fprintf(stderr, "northern edge=%f\n", region.north);
	    #endif
	}

	else if (strcmp(array_name, "map_southern_edge") == 0) {
	    have_s = 1;
	    if(mrows != 1 || ncols != 1 || data_format != 0 || data_type != 0)
		G_fatal_error("invalid 'map_southern_edge' array");
	    read_mat(fp1, &region.south, sizeof(double), 1, endian_mismatch);
	    #ifdef DEBUG
	    fprintf(stderr, "southern edge=%f\n", region.south);
	    #endif
	}

	else if (strcmp(array_name, "map_eastern_edge") == 0) {
	    have_e = 1;
	    if(mrows != 1 || ncols != 1 || data_format != 0 || data_type != 0)
		G_fatal_error("invalid 'map_eastern_edge' array");
	    read_mat(fp1, &region.east, sizeof(double), 1, endian_mismatch);
	    #ifdef DEBUG
	    fprintf(stderr, "eastern edge=%f\n", region.east);
	    #endif
	}

	else if (strcmp(array_name, "map_western_edge") == 0) {
	    have_w = 1;
	    if(mrows != 1 || ncols != 1 || data_format != 0 || data_type != 0)
		G_fatal_error("invalid 'map_western_edge' array");
	    read_mat(fp1, &region.west, sizeof(double), 1, endian_mismatch);
	    #ifdef DEBUG
	    fprintf(stderr, "western edge=%f\n", region.west);
	    #endif
	}

	else if (strcmp(array_name, "map_title") == 0) {
	    have_title = 1;
	    if(mrows != 1 || ncols > 1023 || data_type != 1)
		G_fatal_error("invalid 'map_title' array");

	    if(data_format == 5 )
		read_mat(fp1, &map_title, sizeof(char), ncols, endian_mismatch);
	    else if(data_format == 0 ) {   /* sigh.. */
		read_mat(fp1, &map_name_d, sizeof(double), ncols, endian_mismatch); /* note reusing variable */
		for(i=0; i<ncols; i++)
		    map_title[i] = (char) map_name_d[i];
	    }
            else G_fatal_error("error reading 'map_title' array");

	    map_title[ncols] = '\0';
	    G_strip(map_title);  /* remove leading and trailing whitespace*/
	    #ifdef DEBUG
	    fprintf(stderr, "map title= [%s]\n", map_title);
	    #endif
	}

	else if (strcmp(array_name, "map_data") == 0) {
	    if (array_data)
		G_fatal_error("Multiple map_data matrices in one file");
	    have_data = 1;
	    region.rows=(int)mrows;
	    region.cols=(int)ncols;

	    if(mrows < 1 || ncols < 1 || data_format > 2 || data_type != 0)
		G_fatal_error("invalid 'map_data' array");

	    switch (data_format) {
	    /*   0=double	1=float   2=32bit signed int   5=8bit unsigned int(text)   */
	      case 0:
	        #ifdef DEBUG
		fprintf(stderr, " double map\n");
	        #endif
		map_type = DCELL_TYPE;
		array_data = G_calloc(samples, G_raster_size(map_type));
		read_mat(fp1, array_data, sizeof(double), samples, endian_mismatch);
		break;
	     case 1:
	        #ifdef DEBUG
		fprintf(stderr, " float map\n");
	        #endif
		map_type = FCELL_TYPE;
		array_data = G_calloc(samples, G_raster_size(map_type));
		read_mat(fp1, array_data, sizeof(float), samples, endian_mismatch);
		break;
	      case 2:
	        #ifdef DEBUG
		fprintf(stderr, " int map\n");
	        #endif
		map_type = CELL_TYPE;
		array_data = G_calloc(samples, G_raster_size(map_type));
		read_mat(fp1, array_data, sizeof(int), samples, endian_mismatch);
		break;
	      default: G_fatal_error("contact GRASS development team");
	    }
	} /* endif map_data */

	else {
	    fprintf(stdout, "Skipping unknown array '%s'\n", array_name);
	    switch (data_format) {
	    /*   0=double	1=float   2=32bit signed int   5=8bit unsigned int(text)   */
	      case 0:
		discard_mat(fp1, samples * sizeof(double));
		break;
	      case 1:
		discard_mat(fp1, samples * sizeof(float));
		break;
	      case 2:
		discard_mat(fp1, samples * sizeof(int));
		break;
	      case 5:
		discard_mat(fp1, samples * sizeof(char));
		break;
	      default: G_fatal_error("unusual array");
	    }
	}

#ifdef DEBUG
	fprintf(stderr, "Read array '%s' [%d,%d] format=%d type=%d\n",
	    array_name, ncols, mrows, data_format, data_type);
	fprintf(stdout, "\n");
#endif
    }
    fclose(fp1);


  /******  WRITE MAP  ****************************************************/
    if(0 == have_data)
	G_fatal_error("no 'map_data' array found in <%s>", infile);


    /* set map name */
    if(have_name) {
        if(outfile) {
	    if( 0 != strcmp(outfile, map_name) )
		fprintf(stdout, "Setting map name to <%s> which overrides <%s>\n",
		    outfile, map_name);
	    strncpy(map_name, outfile, 61);
	}
    }
    else {
	if(outfile) {
	    fprintf(stdout, "Setting map name to <%s>\n", outfile);
	    strncpy(map_name, outfile, 61);
	}
	else {
	    fprintf(stdout, "No 'map_name' array found; using <MatFile>\n");
	    strcpy(map_name, "MatFile");
	}
    }

    G_strip(map_name);  /* remove leading and trailing whitespace */
    if(G_legal_filename(map_name) != 1)
	G_fatal_error("<%s> is not a valid GRASS map name", map_name);


    /* set region info */
    if( G_projection() != PROJECTION_XY ) {
	if( (0 == have_n) || (0 == have_s) || (0 == have_e) || (0 == have_w) )
	    G_fatal_error("missing bound");
    }
    else {
	if( (0 == have_n) || (0 == have_s) || (0 == have_e) || (0 == have_w) ) {
	    G_warning("using default bounds");
	    region.north = (double)region.rows;
	    region.south = 0.;
	    region.east = (double)region.cols;
	    region.west = 0.;
	}
    }

    region.proj = G_projection();
    region.zone = G_zone();
    buff = G_adjust_Cell_head(&region, 1, 1);
    if (buff) G_fatal_error("%s", buff);
    if (G_set_window(&region) < 0)
	G_fatal_error("Invalid MATLAB raster bounds");

    if(verbose->answer) {
	fprintf(stdout, "\nMap <%s> bounds set to:\n", map_name);
	fprintf(stdout, "northern edge=%f\n", region.north);
	fprintf(stdout, "southern edge=%f\n", region.south);
	fprintf(stdout, "eastern edge=%f\n", region.east);
	fprintf(stdout, "western edge=%f\n", region.west);
	fprintf(stdout, "nsres=%f\n", region.ns_res);
	fprintf(stdout, "ewres=%f\n", region.ew_res);
	fprintf(stdout, "rows=%d\n", region.rows);
	fprintf(stdout, "cols=%d\n\n", region.cols);
    }


    /* prep memory */
    raster =  G_allocate_raster_buf(map_type);

    cf = G_open_raster_new(map_name, map_type);
    if (cf < 0)
	G_fatal_error ("unable to create raster map <%s>", outfile);

    /* write new raster map*/
    fprintf(stdout, "Writing new raster map ..");
    fflush(stdout);

    mrows = region.rows;
    ncols = region.cols;

    for(row=0; row < mrows; row++) {
	rastline_ptr = raster;
	for(col=0; col < ncols; col++) {
	    array_ptr = static_cast<unsigned char *>(array_data) +
	                (row + static_cast<size_t>(col) * mrows) * G_raster_size(map_type);

	    if(is_nan(array_ptr, map_type))
		G_set_null_value(rastline_ptr, 1, map_type);
	    else {
		switch (map_type) {
		    case CELL_TYPE:
			pval_i = (int *) array_ptr;
			G_set_raster_value_c(rastline_ptr, (CELL) pval_i[0], map_type);
			break;
		    case FCELL_TYPE:
			pval_f = (float *) array_ptr;
			G_set_raster_value_f(rastline_ptr, (FCELL) pval_f[0], map_type);
			break;
		    case DCELL_TYPE:
			pval_d = (double *) array_ptr;
			G_set_raster_value_d(rastline_ptr, (DCELL) pval_d[0], map_type);
			break;
		    default:
			G_close_cell(cf);
			G_fatal_error("Please contact the GRASS development team");
		}
	    }
	    rastline_ptr = G_incr_void_ptr(rastline_ptr, G_raster_size(map_type));
	}

#ifdef DEBUG
	fprintf(stderr, "row[%d]=[", row);
	rastline_ptr = raster;
	for(col=0; col<ncols; col++) {
	    if(  G_is_null_value(rastline_ptr, map_type) )
		fprintf(stderr, "_");
	    else
		fprintf(stderr, "+");
	    rastline_ptr = G_incr_void_ptr(rastline_ptr, G_raster_size(map_type));
	}
	fprintf(stderr, "]\n");
#endif

	if( 1 != G_put_raster_row(cf, raster, map_type) ) {
	    G_unopen_cell(cf);
	    G_fatal_error("writing map, row %d", row);
	}

        G_percent(row, mrows, 5);
    }

    G_percent(row, mrows, 5);  /* finish it off */

    if (G_close_cell(cf) < 0)
	return 1;

    G_free(array_data);
    G_free(raster);


    if (! have_title)
	strncpy(map_title, infile, 1023);

    G_put_cell_title (map_name, map_title);


    if(verbose->answer)
	fprintf(stdout, "\ndone.\n\n");

    return 0;
}



int is_nan(void *p, RASTER_MAP_TYPE dtype) {
/* fn to test if incoming data point is either a IEEE NaN or a GRASS CELL null
 *
 *   Takes a value of type RASTER_MAP_TYPE stored at memory address "p"
 *   Returns 1 if we think it is a null, 0 otherwise
 */

/* please improve */

    float *pval_f;
    double *pval_d;

    switch (dtype) {
	case CELL_TYPE: /* int doesn't have a IEEE NaN value, but we'll accept GRASS's version */
	    if(G_is_null_value(p, dtype))
		return 1;
	    break;
	case FCELL_TYPE:
	    pval_f = (float *) p;
	    if(pval_f[0] != pval_f[0])
		return 1;
	    break;
	case DCELL_TYPE:
	    pval_d = (double *) p;
	    if(pval_d[0] != pval_d[0])
		return 1;
	    break;
	default:
	    G_fatal_error("please contact the GRASS development team");
    }

    /* otherwise */
    return 0;
}


#ifdef NOTYET
/* for endian swapping, sometime in the future .. */
static void
SwabShort(uint16* wp)
{
	register char* cp = (char*) wp;
	int t;

	t = cp[1]; cp[1] = cp[0]; cp[0] = t;
}

static void
SwabLong(uint32* lp)
{
	register char* cp = (char*) lp;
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
	register char* cp = (char*) dp;
	int t;

	t = cp[7]; cp[7] = cp[0]; cp[0] = t;
	t = cp[6]; cp[6] = cp[1]; cp[1] = t;
	t = cp[5]; cp[5] = cp[2]; cp[2] = t;
	t = cp[4]; cp[4] = cp[3]; cp[3] = t;
}
#endif
