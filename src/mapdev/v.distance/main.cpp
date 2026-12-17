/*
**  added vector att output MN 1/2002
**  added coords opt MN 11/2001
**
**  output format usable for s.in.ascii piping
**
**  E|N|sitesID|dist|vect_line_ATT
**
**  e.g.
**  1680949.350649|5100196.753247|31|16.854858|22002
**
**  v.distance
**  J.Soimasuo 15.9.1994
**  University of Joensuu, Faculty of Forestry, Finland
*/

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <gis/gis_terminal.h>
#include "gis.h"
#include "Vect.h"

namespace
{
struct Coordinate
{
    double east;
    double north;
    std::string label;
};

void print_distance(Map_info &map, line_pnts &points, const Coordinate &query)
{
    double nearest = std::numeric_limits<double>::infinity();
    int closest = 0;

    // dig_internal_check_dist measures segments within one feature. Walk
    // the live features to associate the nearest segment with its category.
    for (int line = 1; line <= V2_num_lines(&map); ++line)
    {
        if (!LINE_ALIVE(&map.Line[line]))
            continue;
        if (V2_read_line(&map, &points, line) < 0 || points.n_points < 1)
            throw std::runtime_error("Unable to read vector line " + std::to_string(line));
        double squared = 0;
        dig_internal_check_dist(&map, &points, query.east, query.north, &squared);
        if (squared < nearest)
        {
            nearest = squared;
            closest = line;
        }
    }

    if (!closest)
        throw std::runtime_error("No live vector lines or points with a valid distance");
    std::printf("%f|%f|%s|%f|%d\n", query.east, query.north, query.label.c_str(),
                std::sqrt(nearest), V2_line_att(&map, closest));
}

double parse_coordinate(const char *text)
{
    char *end = nullptr;
    const double value = std::strtod(text, &end);
    if (text == end || *end || !std::isfinite(value))
        throw std::invalid_argument("Invalid vector query coordinate: " + std::string(text));
    return value;
}

void query_arguments(Map_info &map, line_pnts &points, char **answers)
{
    std::vector<Coordinate> queries;
    for (std::size_t index = 0; answers[index]; index += 2)
    {
        if (!answers[index + 1])
            throw std::invalid_argument("Coordinates must be supplied in east,north pairs");
        queries.push_back({parse_coordinate(answers[index]),
                           parse_coordinate(answers[index + 1]), {}});
    }
    for (const Coordinate &query : queries)
        print_distance(map, points, query);
}

void query_stream(Map_info &map, line_pnts &points)
{
    const bool terminal = gis_isatty(0);
    if (terminal)
        std::fputs("Enter points and an optional label. Type end to quit.\n", stderr);

    std::string text;
    for (std::size_t line = 1; ; ++line)
    {
        if (terminal)
            std::cout << "\neast north >  " << std::flush;
        if (!std::getline(std::cin, text))
            break;

        std::istringstream values(text);
        std::string east;
        std::string north;
        if (!(values >> east))
            continue;
        if (east == "end" || east == "exit")
            break;

        Coordinate query{};
        try
        {
            if (!(values >> north))
                throw std::invalid_argument("Expected an east and north coordinate");
            query.east = parse_coordinate(east.c_str());
            query.north = parse_coordinate(north.c_str());
            values >> query.label;
        }
        catch (const std::invalid_argument &error)
        {
            G_warning("Input line %zu: %s", line, error.what());
            continue;
        }
        print_distance(map, points, query);
        if (terminal)
            std::fflush(stdout);
    }
    if (std::cin.bad())
        throw std::runtime_error("Unable to read vector query coordinates");
}
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Calculate the distance from a point to the nearest vector line or point.";

    Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->gisprompt = "old,dig,vector";
    map->required = YES;
    map->description = "Vector map to query";

    Option *coordinate = G_define_option();
    coordinate->key = "east_north";
    coordinate->type = TYPE_DOUBLE;
    coordinate->key_desc = "east,north";
    coordinate->multiple = YES;
    coordinate->description = "Coordinates to query";

    if (G_parser(argc, argv))
        return 1;

    char search_mapsets[] = "";
    char *mapset = G_find_vector(map->answer, search_mapsets);
    if (!mapset)
    {
        G_fatal_error("Could not find vector map <%s>", map->answer);
        return 1;
    }

    Map_info vector{};
    const int level = Vect_open_old(&vector, map->answer, mapset);
    if (level != 2)
    {
        if (level > 0)
            Vect_close(&vector);
        G_fatal_error(level > 0 ? "Run v.support to build topology first" :
                                 "Unable to open the vector map");
        return 1;
    }

    try
    {
        if (V2_num_lines(&vector) == 0)
            throw std::runtime_error("The vector map contains no lines or points");
        if (const int areas = V2_num_areas(&vector))
            G_warning("The map has %d areas. Distances are measured to lines and points.",
                      areas);

        std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
            Vect_new_line_struct(), Vect_destroy_line_struct);
        if (!points)
            throw std::runtime_error("Unable to allocate vector geometry");

        if (coordinate->answers)
            query_arguments(vector, *points, coordinate->answers);
        else
            query_stream(vector, *points);
    }
    catch (const std::exception &error)
    {
        Vect_close(&vector);
        G_fatal_error("%s", error.what());
        return 1;
    }

    return Vect_close(&vector) != 0 || std::fflush(stdout) != 0;
}
