/*
****************************************************************************
*
* MODULE:       s.kernel
*
* AUTHOR(S):    Stefano Menegon, ITC-irst, Trento, Italy
* PURPOSE:      Generates a raster density map from sites data using a moving
*               2D isotropic Gaussian kernel
* COPYRIGHT:    (C) 2002 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/


#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "gis.h"
#include "site.h"

namespace
{
constexpr double pi = 3.14159265358979323846;
struct Point
{
    double east;
    double north;
};

void read_sites(char *name, std::vector<Point> &points)
{
    // Read each member of the site list option into a common set of points.
    char *mapset = G_find_file2("site_lists", name, "");
    if (!mapset)
        throw std::runtime_error(std::string("Sites list not found: ") + name);
    const std::unique_ptr<FILE, decltype(&fclose)> source(
        G_fopen_sites_old(name, mapset), fclose);
    if (!source)
        throw std::runtime_error(std::string("Cannot open sites list: ") + name);

    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(source.get(), &dimensions, &category, &strings, &numbers) != 0)
        throw std::runtime_error(std::string("Cannot identify sites format: ") + name);

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Cannot allocate sites record");

    int status = 0;
    while ((status = G_site_get(source.get(), site.get())) == 0)
    {
        if (!std::isfinite(site->east) || !std::isfinite(site->north))
            throw std::runtime_error("Site coordinates must be finite");
        points.push_back({site->east, site->north});
    }
    if (status != EOF || ferror(source.get()))
        throw std::runtime_error(std::string("Cannot read sites list: ") + name);
}

double density(const std::vector<Point> &points, double east, double north,
               double sigma, double peak)
{
    // The legacy moving kernel limits contributions to ten standard deviations.
    double result = 0.0;
    for (const Point &point : points)
    {
        const double distance = std::hypot(east - point.east, north - point.north) / sigma;
        if (distance <= 10.0)
            result += peak * std::exp(-0.5 * distance * distance);
    }
    return result;
}

void write_raster(const std::vector<Point> &points, char *name, double sigma, double peak)
{
    Cell_head window{};
    G_get_window(&window);
    fprintf(stderr, "STDDEV: %f\nRES: %f\tROWS: %d\tCOLS: %d\nNumber of sites: %zu\n",
            sigma, window.ew_res, window.rows, window.cols, points.size());
    const std::unique_ptr<DCELL, decltype(&G_free)> cells(G_allocate_d_raster_buf(), G_free);
    const int mask_fd = G_maskfd();
    const std::unique_ptr<CELL, decltype(&G_free)> mask(
        mask_fd < 0 ? nullptr : G_allocate_cell_buf(), G_free);

    const int output = G_open_raster_new(name, DCELL_TYPE);
    if (output < 0)
        throw std::runtime_error("Cannot open density raster");

    try
    {
        for (int row = 0; row < window.rows; ++row)
        {
            G_percent(row, window.rows, 2);
            if (mask && G_get_map_row(mask_fd, mask.get(), row) < 0)
                throw std::runtime_error("Cannot read raster MASK");

            const double north = G_row_to_northing(row + 0.5, &window);
            for (int col = 0; col < window.cols; ++col)
            {
                /* Don't interpolate outside the mask. */
                if (mask && mask.get()[col] == 0)
                    G_set_d_null_value(cells.get() + col, 1);
                else
                    cells.get()[col] = density(points, G_col_to_easting(col + 0.5, &window),
                                               north, sigma, peak);
            }
            if (G_put_raster_row(output, cells.get(), DCELL_TYPE) < 0)
                throw std::runtime_error("Cannot write density raster row");
        }
    }
    catch (...)
    {
        G_unopen_cell(output);
        throw;
    }
    if (G_close_cell(output) < 0)
        throw std::runtime_error("Cannot close density raster");
    G_percent(window.rows, window.rows, 2);
}
}

int main(int argc, char **argv)
{
    /* Initialize the GIS calls. */
    G_gisinit(argv[0]);
    G_define_module()->description = "Generate raster density with a moving two-dimensional Gaussian kernel.";

    Option *input = G_define_option();
    input->key = "sitefile";
    input->type = TYPE_STRING;
    input->required = YES;
    input->multiple = YES;
    input->description = "Input sites lists";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,cell,raster";
    output->description = "Output density raster";

    Option *deviation = G_define_option();
    deviation->key = "stddeviation";
    deviation->type = TYPE_DOUBLE;
    deviation->description = "Standard deviation in map units";
    deviation->answer = "1";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        const double sigma = std::strtod(deviation->answer, nullptr);
        const double peak = (1.0 / (2.0 * pi)) / sigma / sigma;
        if (!(sigma > 0.0) || !std::isfinite(sigma) || !std::isfinite(peak) || peak == 0.0)
            throw std::runtime_error("Standard deviation must produce a finite positive kernel");
        if (G_legal_filename(output->answer) != 1)
            throw std::runtime_error("Invalid output raster name");

        std::vector<Point> points;
        for (char **name = input->answers; *name; ++name)
            read_sites(*name, points);
        write_raster(points, output->answer, sigma, peak);
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
