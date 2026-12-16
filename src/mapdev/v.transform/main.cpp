/*
****************************************************************************
*
* MODULE:       v.transform
* AUTHOR(S):    See below also.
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
*  This takes an ascii digit file in one coordinate system and converts
*  the map to another coordinate system.
*  Uses the transform library:  ../src/libes/vect32/libes/libtrans.a .
*
*  Written during the ice age of Illinois, 02/16/90, by the GRASS team, -mh.
*
*  Modified by Dave Gerdes  1/90  for dig_head stuff
*  Modified by Radim Blazek to work on binary files
*
*/

#include <fstream>
#include <stdexcept>
#include <string>

#include "gis.h"
#include "control_points.h"
#include "terminal_points.h"
#include "transform_vector.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Transforms a vector map from one coordinate system into another.";

    Flag *quiet = G_define_flag();
    quiet->key = 'y';
    quiet->description = "Suppress residuals and progress information";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector map to be transformed";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,dig,vector";
    output->description = "Resulting vector map";

    Option *points_file = G_define_option();
    points_file->key = "pointsfile";
    points_file->type = TYPE_STRING;
    points_file->description = "File containing up to ten sets of control-point coordinates";

    if (G_parser(argc, argv))
        return 1;

    try {
        char search_mapset[] = "";
        const char *found = G_find_vector2(input->answer, search_mapset);
        if (!found)
            throw std::runtime_error("Could not find the input vector");
        std::string mapset = found;
        std::string source_name = input->answer;
        const std::string::size_type source_at = source_name.find('@');
        if (source_at != std::string::npos)
            source_name.resize(source_at);

        std::string output_name = output->answer;
        const std::string::size_type output_at = output_name.find('@');
        if (output_at != std::string::npos) {
            if (output_name.substr(output_at + 1) != G_mapset())
                throw std::runtime_error("The output vector must be in the current mapset");
            output_name.resize(output_at);
        }
        if (output_name.find_first_of("/\\:") != std::string::npos ||
            G_legal_filename(output_name.data()) != 1)
            throw std::runtime_error("Illegal output vector name");
        if (G_find_vector2(output_name.data(), G_mapset()))
            throw std::runtime_error("The output vector already exists");

        /* Establish the transformation before creating any vector output. */
        if (points_file->answer) {
            std::ifstream file(points_file->answer);
            if (!file)
                throw std::runtime_error("Unable to open the control-point file");
            const std::vector<ControlPoint> points = read_control_points(file);
            const ControlPointFit fit = fit_control_points(points);
            if (fit.status != FitStatus::success)
                throw std::runtime_error(control_fit_error(fit.status));
            if (!quiet->answer)
                print_transform_residuals(stdout, points, fit);
        }
        else if (!create_transform_from_user())
            return 1;

        if (!quiet->answer)
            puts("\nTransforming vector geometry and attributes...");
        apply_control_point_transform(source_name, mapset, output_name);
        if (!quiet->answer)
            puts("Transformation is complete.");
        return 0;
    }
    catch (const std::exception &failure) {
        fprintf(stderr, "%s\n", failure.what());
        return 1;
    }
}
