/*
 * Written by GRASS, Fall of 88, Michael H. Updated <02 Jun 1992> by Darrell
 * McCauley <mccauley@ecn.purdue.edu> angle option added.
 */
#include <memory>
#include <string>

#include "grid_input.h"
#include "vector_interchange.h"

static void require_pair(const Option &option)
{
    if (!option.answers || !option.answers[0] || !option.answers[1] || option.answers[2])
        G_fatal_error("Option <%s> requires exactly two values", option.key);
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Creates a (binary) GRASS vector map of a user-defined grid.";

    Option *name = G_define_option();
    name->key = "map";
    name->type = TYPE_STRING;
    name->required = YES;
    name->gisprompt = "new,dig,vector";
    name->description = "Name of vector map";

    Option *size = G_define_option();
    size->key = "grid";
    size->key_desc = "rows,columns";
    size->type = TYPE_INTEGER;
    size->required = YES;
    size->description = "Number of rows and columns in the grid";

    Option *origin = G_define_option();
    origin->key = "coordinate";
    origin->key_desc = "x,y";
    origin->type = TYPE_STRING;
    origin->required = YES;
    origin->description = "Lower left easting and northing coordinates";

    Option *box = G_define_option();
    box->key = "box";
    box->key_desc = "length,width";
    box->type = TYPE_STRING;
    box->required = YES;
    box->description = "Cell dimensions to the east and north";

    Option *angle = G_define_option();
    angle->key = "angle";
    angle->type = TYPE_DOUBLE;
    angle->description = "Angle of rotation in degrees";
    angle->answer = "0";

    Option *type = G_define_option();
    type->key = "type";
    type->type = TYPE_STRING;
    type->description = "Provide attributes of type const, rows, or cols";
    type->options = "const,rows,cols";
    type->answer = "const";

    Option *category = G_define_option();
    category->key = "value";
    category->type = TYPE_INTEGER;
    category->description = "Constant attribute value";
    category->answer = "1";

    Flag *quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "Suppress progress output";

    if (G_parser(argc, argv))
        return 1;

    require_pair(*size);
    require_pair(*origin);
    require_pair(*box);

    /* Use the current window's projection to scan positions and distances. */
    Cell_head window = {};
    G_get_window(&window);

    GridDescription grid = {};
    if (!parse_grid_integer(size->answers[0], grid.rows) ||
        !parse_grid_integer(size->answers[1], grid.columns))
        G_fatal_error("Invalid row or column count");
    if (!G_scan_easting(origin->answers[0], &grid.origin_x, window.proj) ||
        !G_scan_northing(origin->answers[1], &grid.origin_y, window.proj))
        G_fatal_error("Invalid grid origin");
    if (!G_scan_resolution(box->answers[0], &grid.length, window.proj) ||
        !G_scan_resolution(box->answers[1], &grid.width, window.proj))
        G_fatal_error("Invalid cell dimensions");
    if (!parse_grid_angle(angle->answer, grid.angle))
        G_fatal_error("Invalid angle of rotation");

    /* Supply the constant attribute value when that mode is selected. */
    const GridAttributes attributes = parse_grid_attributes(type->answer);
    CELL value = 1;
    if (attributes == GridAttributes::constant && !parse_grid_integer(category->answer, value))
        G_fatal_error("Invalid constant category");

    create_vector_grid(name->answer, grid, window, attributes, value, quiet->answer != 0);

    /* Build topology and set the vector region from the generated geometry. */
    std::unique_ptr<FILE, decltype(&fclose)> quiet_output(quiet->answer ? tmpfile() : nullptr,
                                                         fclose);
    if (quiet->answer && !quiet_output)
        G_fatal_error("Unable to redirect topology output");
    return run_vector_interchange("v.support", {"-r", std::string("map=") + name->answer},
                                  quiet_output.get());
}
