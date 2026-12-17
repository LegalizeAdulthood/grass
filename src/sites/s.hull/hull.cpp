/******************************************************************************
* hull.cpp <s.hull>
* Creates the convex hull surrounding a sites list

* @Copyright Andrea Aime <aaime@libero.it>
* 23 Sept. 2001
* Last updated 23 Sept. 2001
*

* This file is part of GRASS GIS. It is free software. You can
* redistribute it and/or modify it under the terms of
* the GNU General Public License as published by the Free Software
* Foundation; either version 2 of the License, or (at your option)
* any later version.

* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
******************************************************************************/

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "dig_atts.h"
#include "site.h"
#include "vector_coordinate_output.h"
#include "vector_interchange.h"

namespace
{
struct Point
{
    double x;
    double y;
};

bool right_turn(const Point &first, const Point &middle, const Point &next)
{
    const long double abx = static_cast<long double>(middle.x) - first.x;
    const long double aby = static_cast<long double>(middle.y) - first.y;
    const long double bx = static_cast<long double>(next.x) - middle.x;
    const long double by = static_cast<long double>(next.y) - middle.y;
    return abx * by - aby * bx < 0;
}

template <class Iterator>
void append_hull(std::vector<Point> &outline, Iterator first, Iterator end)
{
    const std::size_t start = outline.size();
    for (Iterator position = first; position != end; ++position)
    {
        while (outline.size() >= start + 2 &&
               !right_turn(outline[outline.size() - 2], outline.back(), *position))
            outline.pop_back();
        outline.push_back(*position);
    }
    outline.pop_back();
}

std::vector<Point> convex_hull(std::vector<Point> &points)
{
    /* Sort by easting, then northing for points on the same vertical line. */
    std::sort(points.begin(), points.end(), [](const Point &first, const Point &second) {
        return first.x == second.x ? first.y < second.y : first.x < second.x;
    });
    points.erase(std::unique(points.begin(), points.end(), [](const Point &first,
                                                             const Point &second) {
        return first.x == second.x && first.y == second.y;
    }), points.end());

    if (points.size() < 3)
        throw std::runtime_error("A convex hull requires three distinct points");

    std::vector<Point> outline;
    /* Compute the upper and lower hulls without duplicating their shared endpoints. */
    append_hull(outline, points.cbegin(), points.cend());
    append_hull(outline, points.crbegin(), points.crend());
    if (outline.size() < 3)
        throw std::runtime_error("Sites on one line cannot bound a polygon");
    return outline;
}

std::vector<Point> read_coordinates(FILE *source, bool all, Cell_head &window)
{
    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(source, &dimensions, &category, &strings, &numbers) != 0)
        throw std::runtime_error("Cannot determine the input sites format");
    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Cannot allocate a sites record");

    std::vector<Point> points;
    int status = 0;
    while ((status = G_site_get(source, site.get())) == 0)
    {
        if (!std::isfinite(site->east) || !std::isfinite(site->north))
            throw std::runtime_error("Site coordinates must be finite");
        if (all || G_site_in_region(site.get(), &window))
            points.push_back({site->east, site->north});
    }
    if (status != EOF || ferror(source))
        throw std::runtime_error("Cannot read input sites record");
    return points;
}

void output_hull(std::string name, const std::vector<Point> &outline, Cell_head &window)
{
    if (outline.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::runtime_error("Convex hull exceeds the vector vertex limit");

    Map_info vector{};
    if (Vect_open_new(&vector, name.data()) < 1)
        throw std::runtime_error("Cannot create hull vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&vector, Vect_close);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> line(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    std::unique_ptr<FILE, decltype(&fclose)> attributes(
        G_fopen_new("dig_att", name.data()), fclose);
    if (!line || !attributes)
        throw std::runtime_error("Cannot allocate hull output");

    std::vector<double> east, north;
    east.reserve(outline.size() + 1);
    north.reserve(outline.size() + 1);
    double center_x = 0.0, center_y = 0.0;
    const double count = static_cast<double>(outline.size());
    for (const Point &point : outline)
    {
        east.push_back(point.x);
        north.push_back(point.y);
        /* The average of hull vertices is inside the convex polygon. Divide
         * before adding to keep the running sums in the coordinate range. */
        center_x += point.x / count;
        center_y += point.y / count;
    }
    east.push_back(east.front());
    north.push_back(north.front());

    /* Write the hull as one closed boundary and put its category at the center. */
    attribute center{'A', center_x, center_y, 1, 0};
    if (Vect_copy_xy_to_pnts(line.get(), east.data(), north.data(),
                            static_cast<int>(east.size())) < 0 ||
        Vect_write_line(&vector, AREA, line.get()) < 0 ||
        write_att_struct(attributes.get(), &center) < 0)
        throw std::runtime_error("Cannot write hull geometry and attributes");

    /* Keep the source region and original metadata conventions. */
    vector.head.orig_scale = 2400;
    G_strncpy(vector.head.your_name, G_whoami(), sizeof(vector.head.your_name) - 1);
    G_strncpy(vector.head.date, G_date(), sizeof(vector.head.date) - 1);
    G_strncpy(vector.head.map_name, "Convex hull map", sizeof(vector.head.map_name) - 1);
    vector.head.W = window.west;
    vector.head.S = window.south;
    vector.head.E = window.east;
    vector.head.N = window.north;

    Categories cats{};
    G_init_cats(1, "Convex hull", &cats);
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(&cats, G_free_cats);
    if (G_set_cat(1, "Convex hull", &cats) != 1 ||
        G_write_vector_cats(name.data(), &cats) != 1 ||
        fclose(attributes.release()) == EOF ||
        Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Cannot finish hull output");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Create a convex hull vector map from a sites list.";

    Option *input = G_define_option();
    input->key = "sites";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites list";
    input->gisprompt = "old,site_lists,sites,input";

    Option *output = G_define_option();
    output->key = "vect";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Output vector map";
    output->gisprompt = "new,dig,binary file,output";

    Flag *all = G_define_flag();
    all->key = 'a';
    all->description = "Use all sites, including those outside the current region";

    Flag *support = G_define_flag();
    support->key = 's';
    support->description = "Run v.support on the resulting vector";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        char *mapset = G_find_file2("site_lists", input->answer, "");
        if (!mapset)
            throw std::runtime_error("Input sites list not found");
        const std::unique_ptr<FILE, decltype(&fclose)> source(
            G_sites_open_old(input->answer, mapset), fclose);
        if (!source)
            throw std::runtime_error("Cannot open input sites list");

        Cell_head window{};
        G_get_window(&window);
        std::vector<Point> points = read_coordinates(source.get(), all->answer != 0, window);
        const std::vector<Point> outline = convex_hull(points);
        std::string output_name(output->answer);
        const std::string::size_type qualifier = output_name.find('@');
        if (qualifier != std::string::npos)
        {
            if (output_name.substr(qualifier + 1) != G_mapset())
                throw std::runtime_error("The output vector must be in the current mapset");
            output_name.resize(qualifier);
        }
        if (output_name.find_first_of("/\\:") != std::string::npos ||
            G_legal_filename(output_name.data()) != 1)
            throw std::runtime_error("Invalid output vector name");
        if (G_find_vector2(output_name.data(), G_mapset()))
            throw std::runtime_error("The output vector already exists");
        VectorCoordinateOutput output_vector(output_name);
        output_hull(output_vector.staged_name(), outline, window);
        output_vector.publish();

        /* If -s was requested, build topology for the new vector. */
        if (support->answer)
            return run_vector_interchange("v.support", {std::string("map=") + output_name});
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
