/*
****************************************************************************
*
* MODULE:       v.transform
* AUTHOR(S):    See other files as well...
*               Eric G. Miller <egm2@jps.net>
* PURPOSE:      To transform a vector layer's coordinates via a set of tie
*               points.
* COPYRIGHT:    (C) 2002 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/
/*
*
*  ask_transform_coor (n_points) -
*   Uses Vask to get the sets of coordinates from the user.
*
*  shrink_map_coor()  -  condense the arrays used for the transform
*  library, also turns on the use[] if the coordinate set if valid.
*
*  Written by the GRASS Team, 02/16/90, -mh .
*/

#include "terminal_points.h"
#include "vask.h"

RegistrationStatus ask_transform_coor(RegistrationForm &form, std::vector<ControlPoint> &points)
{
    /* The point numbers and coordinates must stay alive while VASK displays them. */
    std::array<int, maximum_control_points> point_numbers = {};
    V_clear();
    V_line(1, "                               MAP REGISTRATION");
    V_line(2, " ------------------------------------------------------------------------");
    V_line(3, "|             |        Existing Map          |           New Map         |");
    V_line(4, "|   Point #   |   X coord        Y coord     |   X coord        Y coord  |");
    V_line(5, " ------------------------------------------------------------------------");

    for (int i = 0; i < maximum_control_points; ++i) {
        const int line = i + 7;
        point_numbers[i] = i + 1;
        V_const(&point_numbers[i], 'i', line, 6, 6);
        for (int field = 0; field < 4; ++field)
            V_ques(form[i][field].data(), 's', line, 15 + field * 15, 12);
    }

    char contents[82];
    snprintf(contents, sizeof(contents), "    Enter %d to %d points. Current number of points: %zu",
             minimum_control_points, maximum_control_points, points.size());
    V_line(maximum_control_points + 9, contents);
    V_intrpt_ok();
    if (!V_call()) {
        fputs("Leaving the registration form.\n", stderr);
        return RegistrationStatus::canceled;
    }

    /* Condense completed rows. A blank field and a numeric zero are distinct. */
    points.clear();
    for (int i = 0; i < maximum_control_points; ++i) {
        std::string record;
        for (const std::array<char, 32> &field : form[i]) {
            record += field.data();
            record += ' ';
        }
        if (record.find_first_not_of(" \t") == std::string::npos)
            continue;
        ControlPoint point;
        if (!parse_control_point(record, point)) {
            fprintf(stdout, "Enter four valid coordinates for point %d.\n", i + 1);
            return RegistrationStatus::invalid;
        }
        points.push_back(point);
    }
    return RegistrationStatus::accepted;
}
