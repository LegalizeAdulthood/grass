/* Function: "main.c" for GRASS Program "v.bubble".               */
/* "v.bubble" creates vector "circle" polygons using points from  */
/* the site_lists files as the centers of the those "polygon"     */
/* circles. The radius of the circle correpsonds with the z       */
/* values in the sitefile                                         */

/* The code of this program is partially taken from v.circle and  */
/* s.univar                                                       */

/* Exit status of 0 indicates program was successful.     */
/* Exit status of 1 indicates program was not successful. */

/* --==<< CHANGES >>==--

  $Id$

  18 Nov 2001: Markus Neteler: fixed, if radius parameter not used
  1 feb 2000 : Job Spijker spijker@geo.uu.nl
  initial program
 */

#include "bubble_geometry.h"
#include "vector_coordinate_output.h"
#include "vector_interchange.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "dig_atts.h"
#include "site.h"

namespace
{
std::vector<SITE_XYZ> read_sites(std::string &name, int field)
{
    char element[] = "site_lists";
    char search_mapsets[] = "";
    char *mapset = G_find_file(element, name.data(), search_mapsets);
    if (!mapset)
        throw std::runtime_error("Could not find the input sites");

    const std::unique_ptr<FILE, decltype(&fclose)> file(
        G_sites_open_old(name.data(), mapset), fclose);
    if (!file)
        throw std::runtime_error("Unable to open the input sites");

    int dimensions = 0;
    int strings = 0;
    int numbers = 0;
    RASTER_MAP_TYPE category_type = 0;
    if (G_site_describe(file.get(), &dimensions, &category_type, &strings, &numbers) != 0 ||
        field < 1 || field > numbers)
        throw std::runtime_error("The requested numeric field is missing from the sites");

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> point(
        G_site_new_struct(category_type, dimensions, strings, numbers), G_site_free_struct);
    if (!point)
        throw std::runtime_error("Unable to allocate a site record");
    std::vector<SITE_XYZ> sites;
    for (int status = G_site_get(file.get(), point.get()); status != EOF;
         status = G_site_get(file.get(), point.get()))
    {
        const double value = point->dbl_att[field - 1];
        if (status != 0 || !std::isfinite(value) ||
            !std::isfinite(point->east) || !std::isfinite(point->north))
            throw std::runtime_error("Invalid site record for bubble generation");

        SITE_XYZ site{};
        site.x = point->east;
        site.y = point->north;
        site.z = value;
        sites.push_back(site);
    }
    if (ferror(file.get()) || sites.empty())
        throw std::runtime_error("Unable to read any sites for bubble generation");
    if (sites.size() > static_cast<std::size_t>(std::numeric_limits<CELL>::max()))
        throw std::runtime_error("Too many sites to assign vector categories");
    return sites;
}

void set_header(dig_head &header, const std::string &input)
{
    // Use the current date and record which site list supplied the centers.
    G_strncpy(header.date, G_date(), sizeof(header.date) - 1);
    G_strncpy(header.your_name, G_program_name(), sizeof(header.your_name) - 1);
    G_strncpy(header.map_name, "Site bubbles", sizeof(header.map_name) - 1);
    const std::string description = "Centers from " + input;
    G_strncpy(header.line_3, description.c_str(), sizeof(header.line_3) - 1);
    header.plani_zone = G_zone();

    // Keep the original vector scale and zero snapping thresholds.
    header.orig_scale = 24000;
    header.digit_thresh = header.map_thresh = 0;
    header.W = header.S = std::numeric_limits<double>::infinity();
    header.E = header.N = -header.W;
}

void write_bubbles(std::string staging, const std::string &input,
                   const std::vector<SITE_XYZ> &sites, std::optional<double> radius)
{
    const std::pair<std::vector<SITE_XYZ>::const_iterator,
                    std::vector<SITE_XYZ>::const_iterator> range =
        std::minmax_element(sites.begin(), sites.end(),
            [](const SITE_XYZ &left, const SITE_XYZ &right) { return left.z < right.z; });
    const double minimum = range.first->z;
    const double maximum = range.second->z;
    // Without radius=, use the magnitude of the largest site's value.
    const double largest = radius.value_or(std::abs(maximum));

    Map_info vector{};
    if (Vect_open_new(&vector, staging.data()) < 1)
        throw std::runtime_error("Unable to create the staged bubble vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&vector, Vect_close);
    set_header(vector.head, input);

    std::unique_ptr<FILE, decltype(&fclose)> attributes(
        G_fopen_new("dig_att", staging.data()), fclose);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!attributes || !points)
        throw std::runtime_error("Unable to allocate bubble geometry or attributes");

    Categories cats{};
    G_init_cats(static_cast<CELL>(sites.size()), "Bubble site values", &cats);
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(&cats, G_free_cats);

    for (std::size_t index = 0; index < sites.size(); ++index)
    {
        const SITE_XYZ &site = sites[index];
        BubbleOutline outline = bubble_outline(site.x, site.y,
            bubble_radius(site.z, minimum, maximum, largest));
        if (Vect_copy_xy_to_pnts(points.get(), outline.east.data(), outline.north.data(),
                                 BubbleOutline::vertices) < 0 ||
            Vect_write_line(&vector, AREA, points.get()) < 0)
            throw std::runtime_error("Unable to write a vector bubble boundary");

        vector.head.W = std::min(vector.head.W, *std::min_element(outline.east.begin(), outline.east.end()));
        vector.head.E = std::max(vector.head.E, *std::max_element(outline.east.begin(), outline.east.end()));
        vector.head.S = std::min(vector.head.S, *std::min_element(outline.north.begin(), outline.north.end()));
        vector.head.N = std::max(vector.head.N, *std::max_element(outline.north.begin(), outline.north.end()));

        // Put each category at its center and copy the site value as its label.
        const CELL category = static_cast<CELL>(index + 1);
        char label[64];
        std::snprintf(label, sizeof(label), "%g", site.z);
        attribute center{'A', site.x, site.y, category, 0};
        if (write_att_struct(attributes.get(), &center) < 0 ||
            G_set_cat(category, label, &cats) != 1)
            throw std::runtime_error("Unable to write a bubble category");
    }

    if (fclose(attributes.release()) != 0 ||
        G_write_vector_cats(staging.data(), &cats) != 1 ||
        Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Unable to finish writing the bubble vector");
}

std::optional<double> maximum_radius(const char *text)
{
    if (!text || !*text)
        return std::nullopt;
    char *end = nullptr;
    const double radius = std::strtod(text, &end);
    if (text == end || *end || !std::isfinite(radius) || radius < 0)
        throw std::invalid_argument("The maximum bubble radius must be finite and nonnegative");
    return radius;
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Create proportional vector circles around site points.";

    Option *input = G_define_option();
    input->key = "sitefile";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,site_lists,sites";
    input->description = "Input site list";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,dig,vector";
    output->description = "New vector map";

    Option *radius = G_define_option();
    radius->key = "radius";
    radius->type = TYPE_DOUBLE;
    radius->description = "Radius in map units for the largest site value";

    Option *field = G_define_option();
    field->key = "field";
    field->type = TYPE_INTEGER;
    char first_field[] = "1";
    field->answer = first_field;
    field->description = "Numeric attribute field to use";

    Flag *support = G_define_flag();
    support->key = 's';
    support->description = "Build vector topology using v.support";

    if (G_parser(argc, argv))
        return 1;

    try
    {
        // Circular offsets require planar map coordinates.
        const int projection = G_projection();
        if (projection != PROJECTION_XY && projection != PROJECTION_UTM &&
            projection != PROJECTION_OTHER)
            throw std::runtime_error("Bubble generation requires planar map coordinates");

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
            throw std::invalid_argument("Illegal bubble vector name");
        if (G_find_vector2(output_name.data(), G_mapset()))
            throw std::runtime_error("The output vector already exists");

        const std::optional<double> largest = maximum_radius(radius->answer);
        char *end = nullptr;
        const long field_number = std::strtol(field->answer, &end, 10);
        if (field->answer == end || *end || field_number < 1 ||
            field_number > std::numeric_limits<int>::max())
            throw std::invalid_argument("Invalid numeric site field");
        std::string input_name(input->answer);
        const std::vector<SITE_XYZ> sites = read_sites(input_name, static_cast<int>(field_number));
        VectorCoordinateOutput transaction(output_name);
        write_bubbles(transaction.staged_name(), input_name, sites, largest);
        transaction.publish();

        // Build topology only when requested, using the staged v.support entry point.
        if (support->answer)
            return run_vector_interchange("v.support", {"map=" + output_name, "-r"});
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
    return 0;
}
