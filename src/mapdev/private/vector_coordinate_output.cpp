#include <algorithm>
#include <fstream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>

#include "gis.h"
#include "dig_atts.h"
#include "vector_coordinate_output.h"

namespace fs = std::filesystem;

static bool write_features(Map_info &source, Map_info &destination, const VectorCoordinates &transform)
{
    /* Derive the output bounds from the transformed geometry. */
    const double limit = std::numeric_limits<double>::infinity();
    double east = -limit, west = limit, north = -limit, south = limit;
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);

    /* Read and transform each live feature in its original order. */
    for (;;) {
        const int type = Vect_read_next_line(&source, points.get());
        if (type == -2)
            break;
        if (type <= 0)
            return false;
        if (type >= DEAD_LINE)
            continue;

        for (int index = 0; index < points->n_points; ++index) {
            double &x = points->x[index], &y = points->y[index];
            if (!transform(x, y))
                return false;
            east = std::max(east, x);
            west = std::min(west, x);
            north = std::max(north, y);
            south = std::min(south, y);
        }
        if (Vect_write_line(&destination, type, points.get()) < 0)
            return false;
    }

    destination.head.E = east != -limit ? east : 0.0;
    destination.head.W = west != limit ? west : 0.0;
    destination.head.N = north != -limit ? north : 0.0;
    destination.head.S = south != limit ? south : 0.0;
    return true;
}

static bool write_attributes(std::istream &source, FILE *destination,
                             const VectorCoordinates &transform)
{
    /* Copy the live area, line, and point records with new coordinates. */
    std::string line;
    while (std::getline(source, line)) {
        if (line.empty() || (line[0] != 'A' && line[0] != 'L' && line[0] != 'P'))
            continue;

        attribute record = {};
        std::istringstream fields(line);
        if (!(fields >> record.type >> record.x >> record.y >> record.cat) ||
            !transform(record.x, record.y) ||
            write_att_struct(destination, &record) < 0)
            return false;
    }
    return !source.bad() && !ferror(destination);
}

VectorCoordinateOutput::VectorCoordinateOutput(const std::string &output_name)
    : mapset(fs::path(G_location_path()) / G_mapset()), destination(output_name)
{
    const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
    staging = "vtrans-" + fs::path(temporary.get()).filename().string();
    for (const char *element : elements)
        if (fs::exists(mapset / element / staging))
            throw std::runtime_error("Temporary vector name is already in use");
}

VectorCoordinateOutput::~VectorCoordinateOutput()
{
    std::error_code ignored;
    for (std::size_t i = 0; i < elements.size(); ++i) {
        const fs::path element = mapset / elements[i];
        fs::remove(element / staging, ignored);
        if (!complete && published[i])
            fs::remove(element / destination, ignored);
    }
}

dig_head VectorCoordinateOutput::prepare(Map_info &source, const fs::path &source_mapset,
                                         const std::string &input_name, dig_head header,
                                         const VectorCoordinates &transform)
{
    Map_info output = {};
    if (Vect_open_new(&output, staging.data()) < 1)
        throw std::runtime_error("Unable to create the staged vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&output, Vect_close);
    Vect_copy_head_data(&header, &output.head);
    if (!write_features(source, output, transform) || Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Unable to transform the vector geometry");

    const fs::path attributes = source_mapset / "dig_att" / input_name;
    if (fs::exists(attributes)) {
        std::ifstream input_file(attributes);
        std::unique_ptr<FILE, decltype(&fclose)> output_file(
            G_fopen_new("dig_att", staging.data()), fclose);
        if (!input_file || !output_file ||
            !write_attributes(input_file, output_file.get(), transform) ||
            fclose(output_file.release()) != 0)
            throw std::runtime_error("Unable to transform the vector attributes");
    }

    /* Copy category labels without changing their contents. */
    const fs::path categories = source_mapset / "dig_cats" / input_name;
    if (fs::exists(categories)) {
        G_make_mapset_element("dig_cats");
        fs::copy_file(categories, mapset / "dig_cats" / staging);
    }
    return output.head;
}

void VectorCoordinateOutput::publish()
{
    /* Make the attribute files available before publishing the vector itself. */
    for (std::size_t i = 0; i < elements.size(); ++i) {
        const fs::path element = mapset / elements[i];
        const fs::path staged = element / staging;
        if (!fs::exists(staged))
            continue;
        const fs::path output = element / destination;
        std::error_code error;
        fs::create_hard_link(staged, output, error);
        if (error && !fs::copy_file(staged, output))
            throw std::runtime_error("Unable to publish the transformed vector");
        published[i] = true;
    }
    complete = true;
}
