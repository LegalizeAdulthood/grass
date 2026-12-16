/*
 *  v.rm.dangles
 *  J.Soimasuo 15.9.1994
 *  University of Joensuu, Faculty of Forestry, Finland
 */

#include <cmath>
#include <cstdlib>
#include <string>

#include "gis.h"
#include "Vect.h"

namespace {

double line_length(const struct line_pnts &points)
{
    double length = 0.0;
    for (int i = 1; i < points.n_points; ++i)
        length += std::hypot(points.x[i] - points.x[i - 1],
                             points.y[i] - points.y[i - 1]);
    return length;
}

void write_connected_lines(struct Map_info &input, struct Map_info &output, double maximum)
{
    struct line_pnts *points = Vect_new_line_struct();
    for (int i = 1; i <= V2_num_lines(&input); ++i) {
        const P_LINE &line = input.Line[i];
        if (!LINE_ALIVE(&line))
            continue;
        if (line.N1 < 1 || line.N1 > input.n_nodes || line.N2 < 1 || line.N2 > input.n_nodes)
            G_fatal_error("Invalid topology for vector line %d", i);

        const int type = V2_read_line(&input, points, i);
        if (type < 0)
            G_fatal_error("Unable to read vector line %d", i);
        const bool connected = input.Node[line.N1].n_lines > 1 && input.Node[line.N2].n_lines > 1;
        if (connected || (maximum > 0.0 && line_length(*points) > maximum))
            if (Vect_write_line(&output, type, points) < 0)
                G_fatal_error("Unable to write vector line %d", i);
    }
    Vect_destroy_line_struct(points);
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    /* Set description. */
    G_define_module()->description = "Removes dangling lines from a vector map.";

    struct Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->gisprompt = "old,dig,vector";
    input->required = YES;
    input->description = "Name of existing vector file";

    struct Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->gisprompt = "new,dig,vector";
    output->required = YES;
    output->description = "Name of the output vector file";

    struct Option *maximum = G_define_option();
    maximum->key = "maxlength";
    maximum->type = TYPE_DOUBLE;
    maximum->answer = "-1";
    maximum->description = "Maximum length of a dangle to be deleted";

    if (G_parser(argc, argv))
        return 1;

    /* Open input and output vector files. */
    char any_mapset[] = "";
    char *mapset = G_find_vector2(input->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Unable to find vector file <%s>", input->answer);

    std::string input_name(input->answer);
    input_name = input_name.substr(0, input_name.find('@'));
    std::string output_name(output->answer);
    const std::string::size_type qualifier = output_name.find('@');
    if (qualifier != std::string::npos) {
        if (output_name.substr(qualifier + 1) != G_mapset())
            G_fatal_error("Output vector must be in the current mapset");
        output_name.resize(qualifier);
    }
    if (input_name == output_name && std::string(mapset) == G_mapset())
        G_fatal_error("Input and output vector names must differ");

    struct Map_info source = {}, destination = {};
    if (Vect_open_old(&source, input_name.data(), mapset) < 2)
        G_fatal_error("Vector file <%s> needs topology. Run v.support first.", input_name.c_str());
    if (Vect_open_new(&destination, output_name.data()) < 0)
        G_fatal_error("Unable to create vector file <%s>", output_name.c_str());

    /* Copy header data. */
    Vect_copy_head_data(&source.head, &destination.head);
    write_connected_lines(source, destination, std::strtod(maximum->answer, nullptr));

    Vect_close(&source);
    if (Vect_close(&destination) < 0)
        G_fatal_error("Unable to finish vector file <%s>", output_name.c_str());
    return 0;
}
