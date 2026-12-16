/*
 * Written by GRASS, Fall of 88, Michael H.
 */
#include "grid_input.h"
#include "local_proto.h"

static bool ask_for_coordinate(const char *prompt, double &value, int projection,
                               int (*scan)(char *text, double *result, int projection))
{
    std::string answer;
    while (ask_for_reply(prompt, answer)) {
        if (scan(answer.data(), &value, projection) && std::isfinite(value))
            return true;
        fputs("Illegal coordinate or cell dimension. Try again.\n", stdout);
    }
    return false;
}

static bool ask_for_attributes(GridAttributes &attributes)
{
    std::string answer;
    while (ask_for_reply("\nEnter the type of attribute [const, rows, cols], or press Enter for none: ",
                         answer)) {
        G_strip(answer.data());
        attributes = parse_grid_attributes(answer.c_str());
        if (attributes != GridAttributes::none || answer[0] == '\0')
            return true;
        fputs("Enter const, rows, cols, or leave the reply blank.\n", stdout);
    }
    return false;
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    if (!welcome_mat())
        return 1;

    /* Collect the grid name and dimensions. */
    char name[4096];
    if (!G_ask_vector_new("VECTOR FILENAME", name))
        return 0;

    GridDescription grid = {};
    Cell_head window = {};
    G_get_window(&window);
    if (!ask_for_int(grid.rows, "\nEnter the number of rows: ") ||
        !ask_for_int(grid.columns, "Enter the number of columns: "))
        return 1;

    /* Scan the lower left point and cell sizes in the current projection. */
    if (!ask_for_coordinate("\nEnter the lower left easting (x) of the grid: ",
                            grid.origin_x, window.proj, G_scan_easting) ||
        !ask_for_coordinate("\nEnter the lower left northing (y) of the grid: ",
                            grid.origin_y, window.proj, G_scan_northing) ||
        !ask_for_coordinate("\nEnter the width of a box (distance to the east): ",
                            grid.length, window.proj, G_scan_resolution) ||
        !ask_for_coordinate("\nEnter the height of a box (distance to the north): ",
                            grid.width, window.proj, G_scan_resolution) ||
        !ask_for_double(grid.angle, "\nEnter the angle of rotation about the origin: "))
        return 1;

    GridAttributes attributes;
    CELL value = 1;
    if (!ask_for_attributes(attributes) ||
        (attributes == GridAttributes::constant &&
         !ask_for_int(value, "\nEnter constant value of attribute: ")))
        return 1;

    const bool quiet = G_yes("Run quiet?", 0) != 0;
    create_vector_grid(name, grid, window, attributes, value, quiet);
    return 0;
}
