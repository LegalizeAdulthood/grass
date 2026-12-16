/* $Id$ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gis.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

struct Neighbor {
    double distance;
    int column;
    int row;
};

static double distance_euclidian_squared(int dx, int dy)
{
    return static_cast<double>(dx) * dx + static_cast<double>(dy) * dy;
}

static double distance_maximum(int dx, int dy)
{
    return std::max(abs(dx), abs(dy));
}

static double distance_manhattan(int dx, int dy)
{
    return static_cast<double>(abs(dx)) + abs(dy);
}

typedef double metric_fn(int column, int row);

static std::vector<Neighbor> neighbors_within(int rows, int cols, double radius,
                                              const char *metric)
{
    metric_fn *distance;
    double limit = radius;
    if (strcmp(metric, "euclidian") == 0) {
        distance = distance_euclidian_squared;
        limit = radius * radius;
    }
    else if (strcmp(metric, "maximum") == 0)
        distance = distance_maximum;
    else if (strcmp(metric, "manhattan") == 0)
        distance = distance_manhattan;
    else {
        G_fatal_error("Unknown metric <%s>", metric);
        return {};
    }

    const int horizontal = static_cast<int>(std::min(radius, static_cast<double>(cols - 1)));
    const int vertical = static_cast<int>(std::min(radius, static_cast<double>(rows - 1)));
    std::vector<Neighbor> neighbors;
    for (int dy = -vertical; dy <= vertical; ++dy) {
        for (int dx = -horizontal; dx <= horizontal; ++dx) {
            const double offset = distance(dx, dy);
            if (offset > 0 && offset <= limit)
                neighbors.push_back({offset, dx, dy});
        }
    }
    std::stable_sort(neighbors.begin(), neighbors.end(),
                     [](const Neighbor &left, const Neighbor &right) {
                         return left.distance < right.distance;
                     });
    return neighbors;
}

int main(int argc, char **argv)
{
	struct GModule *module;
	struct {
		struct Option *in, *out, *rad, *met, *old, *new_value;
	} opt;
	struct {
		struct Flag *q;
	} flag;
	struct Colors colr;
	struct Categories cats;
	int verbose;
	int colrfile;
	char *in_name;
	char *out_name;
	double radius;
	int oldval = 0;
	int newval = 0;
	char *mapset;
	RASTER_MAP_TYPE type;
	int in_fd;
	int out_fd;
	DCELL *out_row;
	int nrows, row;
	int ncols, col;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Generates a raster map layer"
		"with contiguous areas grown by one cell.";

	opt.in = G_define_option();
	opt.in->key          = "input";
	opt.in->type         = TYPE_STRING;
	opt.in->required     = YES;
	opt.in->gisprompt    = "old,cell,raster";
	opt.in->description  = "Name of existing input raster file";

	opt.out = G_define_option();
	opt.out->key         = "output";
	opt.out->type        = TYPE_STRING;
	opt.out->required    = YES;
	opt.out->gisprompt   = "new,cell,raster";
	opt.out->description = "Name of output raster file";

	opt.rad = G_define_option();
	opt.rad->key         = "radius";
	opt.rad->type        = TYPE_DOUBLE;
	opt.rad->required    = NO;
	opt.rad->description = "Radius of buffer";
	opt.rad->answer      = "1.01";

	opt.met = G_define_option();
	opt.met->key         = "metric";
	opt.met->type        = TYPE_STRING;
	opt.met->required    = NO;
	opt.met->description = "Metric";
	opt.met->options     = "euclidian,maximum,manhattan";
	opt.met->answer      = "euclidian";

	opt.old = G_define_option();
	opt.old->key         = "old";
	opt.old->type        = TYPE_INTEGER;
	opt.old->required    = NO;
	opt.old->description = "Value to write for input cells which are non-NULL (-1 => NULL)";

	opt.new_value = G_define_option();
	opt.new_value->key         = "new";
	opt.new_value->type        = TYPE_INTEGER;
	opt.new_value->required    = NO;
	opt.new_value->description = "Value to write for \"grown\" cells";

	flag.q = G_define_flag();
	flag.q->key         = 'q';
	flag.q->description = "Quiet";

	if (G_parser(argc, argv))
		exit(1);

	in_name = opt.in->answer;
	out_name = opt.out->answer;

	radius = atof(opt.rad->answer);
	if (!std::isfinite(radius) || radius < 0)
		G_fatal_error("Radius must be finite and nonnegative");

	if (opt.old->answer)
		oldval = atoi(opt.old->answer);

	if (opt.new_value->answer)
		newval = atoi(opt.new_value->answer);

	verbose = !flag.q->answer;

	char any_mapset[] = "";
	mapset = G_find_cell(in_name, any_mapset);
	if (!mapset)
		G_fatal_error("input file [%s] not found", in_name);

	nrows = G_window_rows();
	ncols = G_window_cols();

    const std::vector<Neighbor> neighbors = neighbors_within(nrows, ncols, radius,
                                                             opt.met->answer);
    const int size = static_cast<int>(std::min(radius, static_cast<double>(nrows - 1)));

	in_fd = G_open_cell_old(in_name, mapset);
	if (in_fd < 0)
		G_fatal_error("unable to open input file <%s@%s>", in_name, mapset);

	type = G_raster_map_type(in_name, mapset);

	out_fd = G_open_raster_new(out_name, type);
	if (out_fd < 0)
		G_fatal_error("unable to open output file <%s>", out_name);

	if (G_read_cats(in_name, mapset, &cats) == -1)
	{
		G_warning("error in reading cats file for %s", in_name);
		char title[] = "";
		G_init_cats(0, title, &cats);
	}

	if (G_read_colors(in_name, mapset, &colr) == -1)
	{
		G_warning("error in reading colr file for %s", in_name);
		colrfile = 0;
	}
	else
		colrfile = 1;

	if (opt.old->answer && oldval >= 0)
		{
			char label[] = "original cells";
			G_set_cat(oldval, label, &cats);
		}

	if (opt.new_value->answer)
		{
			char label[] = "grown cells";
			G_set_cat(newval, label, &cats);
		}

    const size_t length = static_cast<size_t>(size) * 2 + 1;
    std::vector<std::vector<DCELL>> data(length, std::vector<DCELL>(ncols));
    std::vector<DCELL *> in_rows(length);
    for (size_t index = 0; index < length; ++index)
        in_rows[index] = data[index].data();
    std::vector<DCELL> output_row(ncols);
    out_row = output_row.data();

    for (row = 0; row < size; ++row)
        if (G_get_d_raster_row(in_fd, in_rows[static_cast<size_t>(size) + row], row) < 0)
            G_fatal_error("Unable to read raster row %d", row + 1);

	for (row = 0; row < nrows; row++)
	{
        if (size < nrows - row &&
            G_get_d_raster_row(in_fd, in_rows.back(), row + size) < 0)
            G_fatal_error("Unable to read raster row %d", row + size + 1);

		for (col = 0; col < ncols; col++)
		{
			DCELL *c = &in_rows[size][col];

			if (!G_is_d_null_value(c))
			{
				if (opt.old->answer)
				{
					if (oldval < 0)
						G_set_d_null_value(&out_row[col], 1);
					else
						out_row[col] = oldval;
				}
				else
					out_row[col] = *c;

				continue;
			}

            G_set_d_null_value(&out_row[col], 1);
            for (const Neighbor &neighbor : neighbors) {
                const int64_t x = static_cast<int64_t>(col) + neighbor.column;
                const int64_t y = static_cast<int64_t>(row) + neighbor.row;
                if (x < 0 || x >= ncols || y < 0 || y >= nrows)
                    continue;
                const size_t buffer_row = static_cast<int64_t>(size) + neighbor.row;
                c = &in_rows[buffer_row][x];
                if (!G_is_d_null_value(c)) {
                    out_row[col] = opt.new_value->answer ? newval : *c;
                    break;
                }
            }
		}

        if (G_put_d_raster_row(out_fd, out_row) < 0)
            G_fatal_error("Unable to write output row %d", row + 1);
        if (verbose)
            G_percent(row, nrows, 2);

        std::rotate(in_rows.begin(), in_rows.begin() + 1, in_rows.end());

	}

	if (verbose)
		G_percent(row, nrows, 2);

	G_close_cell(in_fd);
	if (G_close_cell(out_fd) < 0)
        G_fatal_error("Unable to close <%s>", out_name);

	if (G_write_cats(out_name, &cats) == -1)
		G_warning("error writing cats file for %s", out_name);

	G_free_cats(&cats);
	if (colrfile) {
		if (G_write_colors(out_name, G_mapset(), &colr) == -1)
			G_warning("error writing colr file for %s", out_name);
        G_free_colors(&colr);
    }

	return 0;
}
