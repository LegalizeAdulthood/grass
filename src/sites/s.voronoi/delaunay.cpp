/*-s.delaunay
**
** Author: James Darrell McCauley (mccauley@ecn.purdue.edu)
**         USDA Fellow
**         Department of Agricultural Engineering
**         Purdue University
**         West Lafayette, Indiana 47907-1146 USA
**
** Permission to use, copy, modify, and distribute this software and its
** documentation for any purpose and without fee is hereby granted. This
** software is provided "as is" without express or implied warranty.
**
** Modification History:
** 06 Feb 93 - James Darrell McCauley <mccauley@ecn.purdue.edu> pieced
**             this together from stuff he found on netlib (see the manpage).
**/

/* Andrea Aime on 23/04/2001, on the original implementation:
   write_triangle reads Fortune's alghoritm (FA) output and writes the
   corresponding GRASS vector file. Since FA output triplets that are the
   three site index that form a triangle, every couple of point is
   represented two times, so a method to avoid duplication of lines is
   needed (otherwise v.spag -i is needed on the output).
   From the theory of Delaunay triangulation we know that a triangulation
   has 3n - 3 - h edges, where h is the number of vertices on the
   convex hull of sites. So we'll use this information to store an array of
   3n-3-3 couple of points to detect collisions (since there are at least 3 points
   on the convex hull).

   Markus Neteler:
   added category support, added area size support
*/

#include "site_sweep.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "site.h"
#include "dig_atts.h"
#include "vector_coordinate_output.h"

namespace
{
using Triangle = std::array<std::size_t, 3>;

std::vector<Triangle> read_triangles(const SweepResult &result, std::size_t point_count)
{
    std::ifstream input(result.path());
    if (!input)
        throw std::runtime_error("Cannot open sweep triangles");
    std::vector<Triangle> triangles;
    std::string line;
    while (std::getline(input, line))
    {
        Triangle triangle{};
        std::string extra;
        std::istringstream record(line);
        if (!(record >> triangle[0] >> triangle[1] >> triangle[2]) ||
            (record >> extra) ||
            *std::max_element(triangle.begin(), triangle.end()) >= point_count ||
            triangle[0] == triangle[1] || triangle[1] == triangle[2] ||
            triangle[2] == triangle[0])
            throw std::runtime_error("Invalid triangle in sweep results");
        triangles.push_back(triangle);
    }
    if (input.bad())
        throw std::runtime_error("Unable to read sweep triangles");
    return triangles;
}

double distance(const SweepPoint &left, const SweepPoint &right)
{
    return std::hypot(left.east - right.east, left.north - right.north);
}

/* Calculate triangle area using Heron's formula. There are no islands. */
double triangle_area(const SweepPoint &a, const SweepPoint &b, const SweepPoint &c)
{
    const double x = distance(a, b), y = distance(b, c), z = distance(c, a);
    const double half_perimeter = (x + y + z) / 2;
    return std::sqrt(std::max(0.0, half_perimeter * (half_perimeter - x) *
                             (half_perimeter - y) * (half_perimeter - z)));
}

/* Match v.alabel by putting the area attribute at the triangle centroid. */
void output_label(FILE *file, char type, double east, double north, int category)
{
    attribute record{type, east, north, category, 0};
    if (write_att_struct(file, &record) < 0)
        throw std::runtime_error("Cannot write Delaunay attribute");
}

void write_triangles(std::string name, std::string title, const Cell_head &region,
                     const std::vector<SweepPoint> &points,
                     const std::vector<Triangle> &triangles,
                     bool lines, bool areas_as_labels, bool verbose)
{
    Map_info map{};
    if (Vect_open_new(&map, name.data()) < 1)
        throw std::runtime_error("Cannot create the triangulation vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&map, Vect_close);
    initialize_sweep_header(map.head, region);

    std::unique_ptr<FILE, decltype(&fclose)> attributes(G_fopen_new("dig_att", name.data()), fclose);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> feature(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!attributes || !feature)
        throw std::runtime_error("Cannot allocate Delaunay vector output");

    Categories labels{};
    G_init_cats(0, title.data(), &labels);
    const std::unique_ptr<Categories, decltype(&G_free_cats)> categories(&labels, G_free_cats);
    if (verbose && !lines)
        fprintf(stderr, "Storing %s as area category labels\n",
                areas_as_labels ? "area sizes" : "triangle numbers");

    /* The sweep emits three edges per triangle. Write a shared edge once. */
    std::set<std::pair<std::size_t, std::size_t>> written;
    int category = 0;
    for (const Triangle &triangle : triangles)
    {
        for (std::size_t side = 0; side < triangle.size(); ++side)
        {
            const std::size_t a = triangle[side], b = triangle[(side + 1) % triangle.size()];
            const std::pair<const std::size_t &, const std::size_t &> edge = std::minmax(a, b);
            if (!written.emplace(edge.first, edge.second).second)
                continue;

            const SweepPoint &start = points[edge.first], &end = points[edge.second];
            double east[] = {start.east, end.east};
            double north[] = {start.north, end.north};
            if (Vect_copy_xy_to_pnts(feature.get(), east, north, 2) < 0 ||
                Vect_write_line(&map, lines ? LINE : AREA, feature.get()) < 0)
                throw std::runtime_error("Cannot write Delaunay edge");
            if (lines)
            {
                if (category == std::numeric_limits<int>::max())
                    throw std::runtime_error("Too many Delaunay edge categories");
                output_label(attributes.get(), 'L', east[0] / 2 + east[1] / 2,
                             north[0] / 2 + north[1] / 2, ++category);
            }
        }
        if (!lines)
        {
            const SweepPoint &a = points[triangle[0]], &b = points[triangle[1]],
                &c = points[triangle[2]];
            if (category == std::numeric_limits<int>::max())
                throw std::runtime_error("Too many Delaunay area categories");
            output_label(attributes.get(), 'A', a.east / 3 + b.east / 3 + c.east / 3,
                         a.north / 3 + b.north / 3 + c.north / 3, ++category);
            std::string label = areas_as_labels ? std::to_string(triangle_area(a, b, c))
                                                     : std::to_string(category);
            if (G_set_cat(category, label.data(), &labels) < 0)
                throw std::runtime_error("Cannot set Delaunay category label");
        }
    }
    if (G_write_vector_cats(name.data(), &labels) < 0 ||
        fclose(attributes.release()) != 0 || Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Cannot finish Delaunay output");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Create a Delaunay triangulation from a sites list.";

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
    all->description = "Use all sites";
    Flag *area = G_define_flag();
    area->key = 's';
    area->description = "Use triangle sizes as area category labels";
    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Quiet";
    Flag *line = G_define_flag();
    line->key = 'l';
    line->description = "Write the triangulation as a line graph";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    try
    {
        if (line->answer && area->answer)
            throw std::runtime_error("Only one of -l and -s may be specified");
        char *mapset = G_find_file("site_lists", input->answer, "");
        std::unique_ptr<FILE, decltype(&fclose)> sites(
            mapset ? G_sites_open_old(input->answer, mapset) : nullptr, fclose);
        if (!sites)
            throw std::runtime_error("Cannot open the input sites list");

        std::string name(output->answer);
        if (G_legal_filename(name.data()) != 1)
            throw std::runtime_error("Invalid output vector name");
        Cell_head region{};
        if (all->answer)
            G_get_default_window(&region);
        else
            G_get_window(&region);
        const std::vector<SweepPoint> points = sweep_points(sites.get(), region, all->answer);
        if (points.size() < 3)
            throw std::runtime_error("Delaunay triangulation requires three sites");
        const SweepResult result(points, "-t");
        const std::vector<Triangle> triangles = read_triangles(result, points.size());
        if (triangles.empty())
            throw std::runtime_error("Delaunay triangulation requires three noncollinear sites");

        VectorCoordinateOutput staged(name);
        write_triangles(staged.staged_name(), name, region, points, triangles, line->answer,
                        area->answer, !quiet->answer);
        staged.publish();
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
