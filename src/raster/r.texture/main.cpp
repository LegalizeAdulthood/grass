/****************************************************************************
 *
 * MODULE:       r.texture
 * AUTHOR(S):    Carmine Basco - basco@unisannio.it
 *               with hints from:
 * 			prof. Giulio Antoniol - antoniol@ieee.org
 * 			prof. Michele Ceccarelli - ceccarelli@unisannio.it
 *
 * PURPOSE:      Create map raster with textural features.
 *
 * COPYRIGHT:    (C) 2003 by University of Sannio (BN), Benevento, Italy
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 * Permission to use, copy, modify, and distribute this software and its
 * documentation for any purpose and without fee is hereby granted. This
 * software is provided "as is" without express or implied warranty.
 *
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <array>
#include <string>
#include <vector>
#include "gis.h"
#include "h_measure.h"

static const char *suffixes[56] = {
	"_ASM_0", "_ASM_45", "_ASM_90", "_ASM_135",
	"_Contr_0", "_Contr_45", "_Contr_90", "_Contr_135",
	"_Corr_0", "_Corr_45", "_Corr_90", "_Corr_135",
	"_Var_0", "_Var_45", "_Var_90", "_Var_135",
	"_IDM_0", "_IDM_45", "_IDM_90", "_IDM_135",
	"_SA_0", "_SA_45", "_SA_90", "_SA_135",
	"_SV_0", "_SV_45", "_SV_90", "_SV_135",
	"_SE_0", "_SE_45", "_SE_90", "_SE_135",
	"_Entr_0", "_Entr_45", "_Entr_90", "_Entr_135",
	"_DV_0", "_DV_45", "_DV_90", "_DV_135",
	"_DE_0", "_DE_45", "_DE_90", "_DE_135",
	"_MOC-l_0", "_MOC-l_45", "_MOC-l_90", "_MOC-l_135",
	"_MOC-2_0", "_MOC-2_45", "_MOC-2_90", "_MOC-2_135",
	"_MCC_0", "_MCC_45", "_MCC_90", "_MCC_135"
};

int
main(int argc, char *argv[])
{
	struct GModule *module;
	struct Option *input, *output, *size_O, *dist_O;
	struct Flag *flag0, *flag1, *flag2, *flag3, *flag4, *flag5,
		*flag6, *flag7, *flag8, *flag9, *flag10, *flag11,
		*flag12, *flag13, *flag14, *flag15;
	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Generate images with textural features from a raster map";

	/* Define the different options */

	input = G_define_option() ;
	input->key        = "input";
	input->type       = TYPE_STRING;
	input->required   = YES;
	input->gisprompt  = "old,cell,raster" ;
	input->description= "Name of the input raster map" ;

	output = G_define_option() ;
	output->key        = "prefix";
	output->type       = TYPE_STRING;
	output->required   = YES;
	output->gisprompt  = "new,cell,raster" ;
	output->description= "Name of the ouput raster map";

	size_O = G_define_option() ;
	size_O->key        = "size";
	size_O->key_desc   = "value";
	size_O->type       = TYPE_INTEGER;
	size_O->required   = YES;
	size_O->description= "The size of the sliding window (odd and >= 3)";

	/* Textural character is in direct relation of the spatial size of the texture primitives. */

	dist_O = G_define_option() ;
	dist_O->key        = "distance";
	dist_O->key_desc   = "value";
	dist_O->type       = TYPE_INTEGER;
	dist_O->required   = YES;
	dist_O->description= "The distance between two samples (>= 1)\n";

	/* Define the different flags */

	flag0 = G_define_flag() ;
	flag0->key         = 'N' ;
	flag0->description = "Normalized" ;

	flag1 = G_define_flag() ;
	flag1->key         = 'q' ;
	flag1->description = "Quiet" ;

	flag2 = G_define_flag();
	flag2->key         = 'a';
	flag2->description = "Angular Second Moment" ;

	flag3 = G_define_flag();
	flag3->key         = 'c';
	flag3->description = "Contrast" ;

	flag4 = G_define_flag();
	flag4->key         = 'k' ;
	flag4->description = "Correlation" ;

	flag5 = G_define_flag();
	flag5->key         = 'v' ;
	flag5->description = "Variance" ;

	flag6 = G_define_flag();
	flag6->key         = 'i';
	flag6->description = "Inverse Diff Moment" ;

	flag7 = G_define_flag();
	flag7->key         = 's';
	flag7->description = "Sum Average" ;

	flag8 = G_define_flag();
	flag8->key         = 'w';
	flag8->description = "Sum Variance" ;

	flag9 = G_define_flag();
	flag9->key         = 'x';
	flag9->description = "Sum Entropy" ;

	flag10 = G_define_flag();
	flag10->key         = 'e' ;
	flag10->description = "Entropy" ;

	flag11 = G_define_flag();
	flag11->key         = 'd';
	flag11->description = "Difference Variance" ;

	flag12 = G_define_flag();
	flag12->key         = 'p';
	flag12->description = "Difference Entropy" ;

	flag13 = G_define_flag();
	flag13->key         = 'm';
	flag13->description = "Measure of Correlation-1" ;


	flag14 = G_define_flag();
	flag14->key         = 'n';
	flag14->description = "Measure of Correlation-2" ;

	flag15 = G_define_flag();
	flag15->key         = 'o';
	flag15->description = "Max Correlation Coeff" ;

	if (G_parser(argc, argv))
		exit (-1);

    char *name = input->answer;
    char *result = output->answer;
    const bool verbose = !flag1->answer;
    const std::array<bool, 14> measures = {flag2->answer != 0, flag3->answer != 0,
        flag4->answer != 0, flag5->answer != 0, flag6->answer != 0, flag7->answer != 0,
        flag8->answer != 0, flag9->answer != 0, flag10->answer != 0, flag11->answer != 0,
        flag12->answer != 0, flag13->answer != 0, flag14->answer != 0, flag15->answer != 0};
    const int size = atoi(size_O->answer);
    const int distance = atoi(dist_O->answer);
    const int nrows = G_window_rows();
    const int ncols = G_window_cols();
    if (size < 3 || size % 2 == 0 || size > nrows || size > ncols)
        G_fatal_error("Window size must be odd, at least 3, and fit in the raster region");
    if (distance < 1 || distance >= size)
        G_fatal_error("Sample distance must be between 1 and window size minus 1");

    /* Find map in mapset. */
    char any_mapset[] = "";
    char *mapset = G_find_cell2(name, any_mapset);
    if (!mapset)
        G_fatal_error("Cell file <%s> not found", name);
    if (G_legal_filename(result) < 0)
        G_fatal_error("Illegal output map name <%s>", result);

    const int infd = G_open_cell_old(name, mapset);
    if (infd < 0)
        G_fatal_error("Cannot open cell file <%s>", name);

    /* Allocate space for the input raster and one output row. */
    std::vector<std::vector<CELL>> data(nrows, std::vector<CELL>(ncols));
    std::vector<FCELL> output_row(ncols);
    if (verbose)
        fprintf(stderr, "Reading the raster map...");
    for (int row = 0; row < nrows; ++row) {
        if (G_get_c_raster_row(infd, data[row].data(), row) < 0)
            G_fatal_error("Cannot read raster <%s>", name);
        for (const CELL &value : data[row])
            if (!G_is_c_null_value(&value) && (value < 0 || value > 255))
                G_fatal_error("Texture input must use gray levels from 0 to 255");
    }
    G_close_cell(infd);
    if (verbose)
        fprintf(stderr, "done\n");

    /* Open output rasters by appending the measure and direction suffix. */

/* *************************************************************************************************
 *
 * Compute of the matrix S.G.L.D. (Spatial Gray-Level Dependence Matrices) or co-occurrence matrix.
 * The image is analized for piece, every piece is naming sliding window (s.w.). The s.w. must be
 * square with number of size's samples odd, that because we want the sample at the center of matrix.
 *
 ***************************************************************************************************/

    const int half = size / 2;
    std::vector<int *> window(size);
    for (size_t method = 0; method < std::size(suffixes); ++method) {
        if (!measures[method / 4])
            continue;
        std::string filename = std::string(result) + suffixes[method];
        const int outfd = G_open_raster_new(filename.data(), FCELL_TYPE);
        if (outfd < 0)
            G_fatal_error("Cannot open <%s>", filename.c_str());

        for (int row = 0; row + size <= nrows; ++row) {
            if (verbose)
                G_percent(row, nrows - size + 1, 2);
            for (int col = 0; col + size <= ncols; ++col) {
                /* Pointer for the sliding window. The window is square, with
                   its sample distance set by the distance option. */
                bool missing = false;
                for (int scan = 0; scan < size; ++scan) {
                    window[scan] = data[row + scan].data() + col;
                    missing = missing || std::any_of(window[scan], window[scan] + size,
                        [](const CELL &value) { return G_is_c_null_value(&value); });
                }
                FCELL &measure = output_row[col + half];
                if (missing)
                    G_set_f_null_value(&measure, 1);
                else
                    measure = h_measure(window.data(), size, size,
                                        static_cast<int>(method), distance);
            }
            /* The first and last half-window cells use the nearest measure. */
            std::fill_n(output_row.begin(), half, output_row[half]);
            std::fill_n(output_row.end() - half, half, output_row[ncols - half - 1]);
            const int repeats = row == 0 || row + size == nrows ? half : 0;
            /* A one-row result interior supplies both edge bands. */
            const int count = nrows == size ? 2 * half + 1 : repeats + 1;
            for (int copy = 0; copy < count; ++copy)
                if (G_put_f_raster_row(outfd, output_row.data()) < 0)
                    G_fatal_error("Cannot write to <%s>", filename.c_str());
        }
        if (G_close_cell(outfd) < 0)
            G_fatal_error("Cannot close <%s>", filename.c_str());
        if (verbose)
            fprintf(stdout, "Calculated measure #%zu (56 measures available).\n", method + 1);
    }
    if (verbose)
        fprintf(stderr, "Calculations complete\n");
    return 0;
}
