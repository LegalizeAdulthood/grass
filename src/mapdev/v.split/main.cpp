/* ****************************************************************************
 *
 * MODULE:       v.split
 * AUTHOR(S):    Radim Blazek
 * PURPOSE:      Split lines to segments
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

#include <filesystem>
#include <string>

#include "gis.h"
#include "Vect.h"

namespace {

void copy_vector_element(std::string element, const std::string &input, const char *input_mapset,
                         const std::string &output)
{
    namespace fs = std::filesystem;
    const fs::path location(G_location_path());
    const fs::path source = location / input_mapset / element / input;
    const fs::path destination = location / G_mapset() / element / output;
    std::error_code error;
    if (!fs::exists(source, error) && !error)
        return;

    G_make_mapset_element(element.data());
    if (!fs::copy_file(source, destination, fs::copy_options::overwrite_existing, error))
        G_fatal_error("Unable to copy vector data <%s>: %s",
                      source.string().c_str(), error.message().c_str());
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Split lines into segments.";

    struct Option *input = G_define_option();
    input->key = "input";
    input->description = "Input vector";
    input->type = TYPE_STRING;
    input->required = YES;

    struct Option *output = G_define_option();
    output->key = "output";
    output->description = "Output vector";
    output->type = TYPE_STRING;
    output->required = YES;

    struct Option *types = G_define_option();
    types->key = "type";
    types->description = "Type: line, boundary";
    types->type = TYPE_STRING;
    types->multiple = YES;
    types->answer = "line";
    types->options = "line,boundary";

    /* Check the arguments and set the selected element types. */
    if (G_parser(argc, argv))
        return 1;

    char any_mapset[] = "";
    char *mapset = G_find_vector2(input->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Could not find input vector <%s>", input->answer);

    std::string input_name(input->answer);
    input_name = input_name.substr(0, input_name.find('@'));
    std::string output_name(output->answer);
    const std::string::size_type qualified = output_name.find('@');
    if (qualified != std::string::npos) {
        if (output_name.substr(qualified + 1) != G_mapset())
            G_fatal_error("Output vector must be in the current mapset");
        output_name.resize(qualified);
    }
    if (input_name == output_name && std::string(mapset) == G_mapset())
        G_fatal_error("Input and output vector names must differ");

    int selected = 0;
    for (int i = 0; types->answers[i]; ++i)
        selected |= *types->answers[i] == 'l' ? LINE : AREA;

    struct Map_info inmap = {};
    struct Map_info outmap = {};
    Vect_set_open_level(1);
    if (Vect_open_old(&inmap, input_name.data(), mapset) < 1)
        G_fatal_error("Cannot open input vector <%s>", input_name.c_str());
    if (Vect_open_new(&outmap, output_name.data()) < 0) {
        Vect_close(&inmap);
        G_fatal_error("Cannot open output vector <%s>", output_name.c_str());
    }
    Vect_copy_head_data(&inmap.head, &outmap.head);

    struct line_pnts *points = Vect_new_line_struct();
    struct line_pnts *segment = Vect_new_line_struct();
    int type;
    while ((type = Vect_read_next_line(&inmap, points)) >= 0) {
        if (type & selected) {
            for (int i = 1; i < points->n_points; ++i) {
                Vect_append_point(segment, points->x[i - 1], points->y[i - 1]);
                Vect_append_point(segment, points->x[i], points->y[i]);
                if (Vect_write_line(&outmap, type, segment) < 0)
                    G_fatal_error("Cannot write a segment to <%s>", output_name.c_str());
                Vect_reset_line(segment);
            }
        }
        else if (Vect_write_line(&outmap, type, points) < 0)
            G_fatal_error("Cannot write a feature to <%s>", output_name.c_str());
    }
    if (type != -2)
        G_fatal_error("Cannot read a feature from <%s>", input_name.c_str());

    Vect_destroy_line_struct(points);
    Vect_destroy_line_struct(segment);
    Vect_close(&inmap);
    if (Vect_close(&outmap) < 0)
        G_fatal_error("Cannot finish output vector <%s>", output_name.c_str());

    /* Copy categories and labels. */
    copy_vector_element("dig_att", input_name, mapset, output_name);
    copy_vector_element("dig_cats", input_name, mapset, output_name);
    return 0;
}
