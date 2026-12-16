/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       v.mkquads
 * AUTHOR(S):    Michael H.
 *               DKS ?
 * PURPOSE:      make quads for USGS maps.
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

/*
*  Creates as many quads as it can in the current window.
*  Find the lower left quad point in the window.
*  From that calculate number of quads that will fit in window.
*  Create the vector file.
*
*  Written by GRASS Team, Fall of 88,  Michael H.
*
*  Updated for Grass 4.0, 1/91 DKS
*/


/*
*  FORMERLY (pre-GRASS4.0):
*  There is a hidden option in this program. `-r`  it creates a reg file that
*  can be used by `digit`.  This is to be used by users who understand
*  the reg file, because the reg file WILL have to be edited for their use.
*  The reg file is a by-product of building the vector file.
*
*  GRASS4.0:
*    -r option now is for region (was window), NOT reg
*    -x option is now for reg(istration) file. ALSO, this option is no longer
*        hidden, and should be documented for the user.

*/

#include <string_view>

#include "quad_outputs.h"

struct QuadSize
{
    std::string_view name;
    int longitude;
    int latitude;
};

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Creates a vector map, sites list, or geographic regions for USGS quadrangles.";

    Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->required = YES;
    map->description = "Map name";

    Option *type = G_define_option();
    type->key = "type";
    type->type = TYPE_STRING;
    type->description = "Quadrangle size";
    type->answer = "full";
    type->options = "full,third,quarter,1x1,1x2";

    Flag *encompass = G_define_flag();
    encompass->key = 'e';
    encompass->description = "Encompass the current region with quadrangles";

    Flag *sites = G_define_flag();
    sites->key = 's';
    sites->description = "Create a sites file";

    Flag *regions = G_define_flag();
    regions->key = 'r';
    regions->description = "Create region files quad.1, quad.2, and so on";

    Flag *vectors = G_define_flag();
    vectors->key = 'v';
    vectors->description = "Create a vector file (default)";

    Flag *registration = G_define_flag();
    registration->key = 'x';
    registration->description = "Create a registration file";

    if (G_parser(argc, argv))
        return 1;
    if (G_legal_filename(map->answer) != 1)
        G_fatal_error("Illegal output name <%s>", map->answer);

    const QuadSize sizes[] = {
        {"full", 450, 450}, {"third", 450, 150}, {"quarter", 225, 225},
        {"1x1", 3600, 3600}, {"1x2", 7200, 3600}
    };
    const QuadSize *size = nullptr;
    for (const QuadSize &entry : sizes)
        if (entry.name == type->answer) {
            size = &entry;
            break;
        }
    if (!size)
        G_fatal_error("Unknown quadrangle size <%s>", type->answer);

    /* Get the current window and set up the geographic conversions. */
    Cell_head window = {};
    G_get_window(&window);
    QuadProjection projection(window);
    const QuadGrid grid = calculate_quads(window, projection, size->longitude, size->latitude,
                                         encompass->answer != 0);
    printf("\n Total number of quads in current region: %d\n", grid.rows * grid.columns);

    const bool make_other_files = sites->answer || regions->answer || registration->answer;
    if (vectors->answer || !make_other_files) {
        puts("\n Creating vector file of quads...");
        create_quad_vector(map->answer, window, grid, projection);
    }

    if (sites->answer)
        puts("\n Creating sites file...");
    if (registration->answer)
        puts("\n Creating registration file...");
    if (sites->answer || registration->answer)
        create_quad_point_files(map->answer, grid, projection,
                               sites->answer != 0, registration->answer != 0);

    if (regions->answer) {
        puts("\n Creating region files with names quad.#...");
        create_quad_windows(window, grid, projection);
    }

    print_quad_report(stdout, grid, projection, encompass->answer != 0);
    return 0;
}
