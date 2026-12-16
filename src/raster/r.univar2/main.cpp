/* $Id$
 * r.univar
 *
 *  Calculates univariate statistics from the non-null cells of a GRASS raster map
 *
 *   Copyright (C) 2004 by the GRASS Development Team
 *   Author: Hamish Bowman, University of Otago, New Zealand
 *
 *   This program is free software under the GPL (>=v2)
 *   Read the COPYING file that comes with GRASS for details.
 *
 *   This program is a replacement for the r.univar shell script
 */

#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>
#include "gis.h"


int main(int argc, char *argv[]) {

    char *infile, *mapset;
    struct Cell_head region;
    int fd;

    struct Option *inputfile;
    struct Flag *quiet, *shell_style;   /* , *extended; */
    struct GModule *module;


    G_gisinit(argv[0]);

    module = G_define_module();
    module->description =
	"Calculates univariate statistics from the non-null cells of a raster map.";

    /* Define the different options */

    inputfile = G_define_option() ;
    inputfile->key        = "input";
    inputfile->type       = TYPE_STRING;
    inputfile->required   = YES;
    inputfile->gisprompt  = "old,cell,raster" ;
    inputfile->description= "Name of an existing raster map";

    quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet mode";

    shell_style = G_define_flag();
    shell_style->key = 'g';
    shell_style->description = "Print the stats in shell script style";

    /*** Not yet implemented: Median, 1st Quartile, 3rd Quartile ***
    extended = G_define_flag();
    extended->key = 'e';
    extended->description = "Calculate extended statistics";
    ***/

    if (G_parser(argc,argv))
	exit(1);

    infile = inputfile->answer;

    char any_mapset[] = "";
    mapset = G_find_cell2(infile, any_mapset);
    if (mapset == NULL) {
	G_fatal_error("raster <%s> not found\n", infile);
    }

    fd = G_open_cell_old (infile, mapset);
    if (fd < 0)
	G_fatal_error("unable to open <%s>\n", infile);

    if (G_get_window(&region) < 0)
        G_fatal_error("Unable to read the current region");
    const int rows = region.rows;
    const int cols = region.cols;
    std::vector<DCELL> cells(cols);

    const bool progress = !quiet->answer && !shell_style->answer;
    if (progress) {
        fprintf(stderr, "\nProcessing .. ");
        fflush(stderr);
    }

    uint64_t n = 0;
    double min = std::numeric_limits<double>::quiet_NaN();
    double max = std::numeric_limits<double>::quiet_NaN();
    double mean = 0.0;
    double squared_deviations = 0.0;
    for (int row = 0; row < rows; ++row) {
        if (G_get_d_raster_row(fd, cells.data(), row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);
        for (DCELL value : cells) {
            if (G_is_d_null_value(&value))
                continue;
            if (n == 0)
                min = max = value;
            else {
                min = std::min(min, value);
                max = std::max(max, value);
            }
            ++n;
            const double difference = value - mean;
            mean += difference / n;
            squared_deviations += difference * (value - mean);
        }
        if (progress)
            G_percent(row, rows, 2);
    }
    if (progress)
        G_percent(rows, rows, 2);  /* finish it off */
    G_close_cell(fd);

    /* Empty input has undefined floating-point statistics. */
    if (n == 0)
        mean = std::numeric_limits<double>::quiet_NaN();
    const double variance = n ? squared_deviations / n :
        std::numeric_limits<double>::quiet_NaN();
    const double stdev = std::sqrt(variance);
    const double var_coef = (stdev / mean) * 100;  /* perhaps stdev/fabs(mean) ? */

    if( ! (quiet->answer || shell_style->answer) ) {
	fprintf(stdout, "\ntotal null and non-null cells: %llu\n\n", static_cast<unsigned long long>(rows) * cols);
	fprintf(stdout, "Of the non-null cells:\n----------------------\n");
    }

    if(shell_style->answer) {
        fprintf(stdout, "n=%llu\n", static_cast<unsigned long long>(n));
	fprintf(stdout, "min=%g\n", min);
	fprintf(stdout, "max=%g\n", max);
	fprintf(stdout, "range=%g\n", max - min);
	fprintf(stdout, "mean=%g\n", mean);
	fprintf(stdout, "stddev=%g\n", stdev);
	fprintf(stdout, "variance=%g\n", variance);
	fprintf(stdout, "coeff_var=%g\n", var_coef);
    }
    else {
	fprintf(stdout, "n: %llu\n", static_cast<unsigned long long>(n));
	fprintf(stdout, "minimum: %g\n", min);
	fprintf(stdout, "maximum: %g\n", max);
	fprintf(stdout, "range: %g\n", max - min);
	fprintf(stdout, "mean: %g\n", mean);
	fprintf(stdout, "standard deviation: %g\n", stdev);
	fprintf(stdout, "variance: %g\n", variance);
	fprintf(stdout, "variation coefficient: %g %%\n", var_coef);
    }

/*  if(extended->answer) {
	bin_sort();
	q1=;
	q3=;
	median=;
    }
*/

    if( ! ( quiet->answer || shell_style->answer) )
	fprintf(stdout, "\n");

    return fflush(stdout) == 0 ? 0 : 1;
}
