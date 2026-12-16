#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>
#include "gis.h"

int main(int argc, char *argv[])
{
	struct GModule *module;
    struct Option *maps;
    struct
    {
	struct Flag *r;
	struct Flag *q;
    } flag;

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Outputs a covariance/correlation matrix "
		"for user-specified raster map layer(s).";

    maps = G_define_option();
    maps->key = "map";
    maps->required = YES;
    maps->multiple = YES;
    maps->type = TYPE_STRING;
    maps->gisprompt  = "old,cell,raster" ;
    maps->description = "Raster map(s) to be read";

    flag.r = G_define_flag();
    flag.r->key = 'r';
    flag.r->description = "Print correlation matrix";

    flag.q = G_define_flag();
    flag.q->key = 'q';
    flag.q->description = "Quiet";

    if (G_parser(argc, argv))
	return 1;

    /* Flags. */
    const bool verbose = !flag.q->answer;
    const bool correlation = flag.r->answer != 0;

    /* Count the number of raster maps. */
    int nfiles = 0;
    while (maps->answers[nfiles])
        ++nfiles;
    const int nrows = G_window_rows();
    const int ncols = G_window_cols();
    std::vector<int> descriptors(nfiles);
    std::vector<std::vector<DCELL>> data(nfiles, std::vector<DCELL>(ncols));
    std::vector<double> mean(nfiles);
    std::vector<double> delta(nfiles);
    std::vector<std::vector<double>> products(nfiles, std::vector<double>(nfiles));
    for (int index = 0; index < nfiles; ++index) {
        char *name = maps->answers[index];
        char any_mapset[] = "";
        char *mapset = G_find_cell(name, any_mapset);
        if (!mapset)
            G_fatal_error("Raster <%s> not found", name);
        descriptors[index] = G_open_cell_old(name, mapset);
        if (descriptors[index] < 0)
            G_fatal_error("Unable to open raster <%s>", name);
    }

    if (verbose)
        fprintf(stderr, "%s: complete ... ", G_program_name());
    uint64_t count = 0;
    for (int row = 0; row < nrows; ++row) {
        if (verbose)
            G_percent(row, nrows, 2);
        for (int index = 0; index < nfiles; ++index)
            if (G_get_d_raster_row(descriptors[index], data[index].data(), row) < 0)
                G_fatal_error("Unable to read raster <%s>", maps->answers[index]);

        for (int col = 0; col < ncols; ++col) {
            /* Ignore cells where any map has a NULL value. */
            int index = 0;
            while (index < nfiles && !G_is_d_null_value(&data[index][col]))
                ++index;
            if (index != nfiles)
                continue;
            ++count;
            for (int i = 0; i < nfiles; ++i) {
                delta[i] = data[i][col] - mean[i];
                mean[i] += delta[i] / count;
            }
            for (int i = 0; i < nfiles; ++i)
                for (int j = 0; j <= i; ++j)
                    products[i][j] += delta[i] * (data[j][col] - mean[j]);
        }
    }
    if (verbose)
        G_percent(nrows, nrows, 2);
    for (int fd : descriptors)
        G_close_cell(fd);
    if (count < 2)
        G_fatal_error("At least two cells with values in every raster are required");

    std::vector<double> scale(nfiles, 1.0);
    if (correlation)
        for (int index = 0; index < nfiles; ++index)
            scale[index] = std::sqrt(products[index][index] / (count - 1));

    for (int i = 0; i < nfiles; ++i) {
        for (int j = 0; j < nfiles; ++j) {
            const double denominator = scale[i] * scale[j] * (count - 1);
            const double product = i >= j ? products[i][j] : products[j][i];
            const double value = denominator == 0.0 ?
                std::numeric_limits<double>::quiet_NaN() : product / denominator;
            fprintf(stdout, "%f ", value);
        }
        fprintf(stdout, "\n");
    }
    return fflush(stdout) == 0 ? 0 : 1;
}
