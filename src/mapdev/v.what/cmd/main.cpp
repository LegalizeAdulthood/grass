#include "vector_query.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <gis/gis_terminal.h>
#ifdef HAVE_MONITOR_POINTER
#include "display.h"
#include "raster.h"
#endif

namespace
{
void coordinate_queries(Map_info &map, Categories *categories, char **coordinates)
{
    std::vector<std::pair<double, double>> points;
    for (std::size_t index = 0; coordinates[index]; index += 2)
    {
        if (!coordinates[index + 1])
            throw std::invalid_argument("Coordinates must be supplied in east,north pairs");
        const double east = std::atof(coordinates[index]);
        const double north = std::atof(coordinates[index + 1]);
        if (!std::isfinite(east) || !std::isfinite(north))
            throw std::invalid_argument("Vector query coordinates must be finite");
        points.emplace_back(east, north);
    }
    for (const std::pair<double, double> &point : points)
        report_vector_query(map, categories, point.first, point.second);
}

void stdin_queries(Map_info &map, Categories *categories, bool once)
{
    const bool terminal = gis_isatty(0);
    std::string text;
    while (true)
    {
        if (terminal)
            std::cout << "Enter E N coordinates, Ctrl-D to stop:\n" << std::flush;
        if (!std::getline(std::cin, text))
            break;
        std::istringstream input(text);
        std::string first;
        input >> first;
        if (first == "end" || first == "exit")
            break;

        std::istringstream values(text);
        double east = 0;
        double north = 0;
        if (!(values >> east >> north) || !std::isfinite(east) || !std::isfinite(north))
            continue;
        report_vector_query(map, categories, east, north);
        if (once)
            break;
    }
    if (std::cin.bad())
        throw std::runtime_error("Unable to read vector query coordinates");
}

#ifdef HAVE_MONITOR_POINTER
struct MonitorConnection
{
    MonitorConnection()
    {
        if (R_open_driver() != 0)
            throw std::runtime_error("Unable to open the display monitor");
    }

    ~MonitorConnection()
    {
        R_close_driver();
    }
};

void mouse_queries(Map_info &map, Categories *categories, bool once)
{
    const MonitorConnection monitor;
    D_setup(0);
    int x = static_cast<int>((D_get_d_west() + D_get_d_east()) / 2);
    int y = static_cast<int>((D_get_d_north() + D_get_d_south()) / 2);
    // Repeat the button legend when the output fills the terminal.
    int report_lines = 18;
    do
    {
        if (once)
            std::fputs("\nClick mouse button on desired location\n\n", stderr);
        else if (report_lines >= 18)
        {
            std::fputs("\nButtons\n Left:  what's here\n Right: quit\n", stderr);
            report_lines = 4;
        }

        int button = 0;
        R_get_location_with_pointer(&x, &y, &button);
        if (button == 3)
            break;
        if (button != 1 && button != 2)
            throw std::runtime_error("The display monitor did not return a pointer button");
        report_lines += report_vector_query(map, categories, D_d_to_u_col(x), D_d_to_u_row(y));
        std::fflush(stdout);
    } while (!once);
}
#endif
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Query the categories of a vector map at selected locations.";

    Flag *once = G_define_flag();
    once->key = '1';
    once->description = "Identify just one location";

    Flag *interactive = G_define_flag();
    interactive->key = 'i';
    interactive->description = "Select locations using the display monitor";

    Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->required = YES;
    map->gisprompt = "old,dig,vector";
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
        G_fatal_error("Unable to find vector map <%s>", map->answer);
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

    Categories categories{};
    const bool has_categories = G_read_vector_cats(map->answer, mapset, &categories) >= 0;
    Categories *labels = has_categories ? &categories : nullptr;
    G_begin_polygon_area_calculations();
    int status = 0;
    try
    {
        if (coordinate->answers)
            coordinate_queries(vector, labels, coordinate->answers);
        else if (interactive->answer)
        {
#ifdef HAVE_MONITOR_POINTER
            mouse_queries(vector, labels, once->answer);
#else
            throw std::runtime_error("Display monitor input is unavailable in this build");
#endif
        }
        else
            stdin_queries(vector, labels, once->answer);
    }
    catch (const std::exception &error)
    {
        std::fprintf(stderr, "%s\n", error.what());
        status = 1;
    }
    if (has_categories)
        G_free_cats(&categories);
    return Vect_close(&vector) != 0 || std::fflush(stdout) != 0 || status;
}
