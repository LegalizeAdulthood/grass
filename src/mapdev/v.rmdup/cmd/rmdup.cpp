/*
 * $Id$
 *-v.rmdup
 *
 * Author: James Darrell McCauley (mccauley@ecn.purdue.edu)
 *         USDA Fellow
 *         Department of Agricultural Engineering
 *         Purdue University
 *         West Lafayette, Indiana 47907-1146 USA
 *
 * Permission to use, copy, modify, and distribute this software and its
 * documentation for any purpose and without fee is hereby granted. This
 * software is provided "as is" without express or implied warranty.
 *
 * Removes duplicate arcs in a vector file. Modified from Vclean.c.
 *
 * Modification History:
 * 09 Jan 93 - Created by James Darrell McCauley <mccauley@ecn.purdue.edu>
 * 11 Mar 01 - Fixed segmentation faults from glibc2.2, fixed an infinite
 *             loop, added the threshold, added the output file, removed
 *             some flotsam (Roger S. Miller <rgrmill@rt66.com>)
 */

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "gis.h"
#include "Vect.h"

namespace {

bool same_coordinates(const struct line_pnts &first, const struct line_pnts &second,
                      double threshold)
{
    if (first.n_points != second.n_points)
        return false;

    for (int i = 0; i < first.n_points; ++i)
        if (std::fabs(first.x[i] - second.x[i]) > threshold ||
            std::fabs(first.y[i] - second.y[i]) > threshold)
            return false;
    return true;
}

int write_unique_arcs(struct Map_info &input, struct Map_info &output, double threshold)
{
    struct line_pnts *current = Vect_new_line_struct();
    struct line_pnts *candidate = Vect_new_line_struct();
    int unique = 0;

    /*- Packing for a long trip, you may want to take one of every item
     *  of clothing that you have. So,
     *
     *          --->  take items off the rack sequentially and
     *         /      compare to all remaining items in closet.
     *        /       if you don't find something identical, put
     *       /        the item in the suitcase --+
     *      /                                    |
     *  |  /   |                              |  v   |
     *  |      |                              |      |
     *  |      |                              |      |
     *  |______|                              |______|
     *   Closet                               Suitcase
     *
     *  If we find something identical left in the closet, throw it
     *  on the floor and take the next item off the rack.
     */

    /* Start at the beginning and compare each arc to the arcs after it.
       A match leaves the last occurrence in the output. */
    Vect_rewind(&input);
    int type;
    while ((type = Vect_read_next_line(&input, current)) >= 0) {
        const long next = std::ftell(input.dig_fp);
        if (next < 0)
            G_fatal_error("Cannot find the next input vector record");

        bool duplicate = false;
        int other_type;
        while ((other_type = Vect_read_next_line(&input, candidate)) >= 0) {
            /* Only compare records with the same feature type. */
            if (type == other_type && same_coordinates(*current, *candidate, threshold)) {
                duplicate = true;
                break;
            }
        }
        if (other_type == -1)
            G_fatal_error("Cannot read a vector record while looking for duplicates");

        if (!duplicate) {
            if (Vect_write_line(&output, type, current) < 0)
                G_fatal_error("Cannot write a unique vector record");
            ++unique;
        }

        /* Resume immediately after the record we just checked. */
        if (std::fseek(input.dig_fp, next, SEEK_SET) != 0)
            G_fatal_error("Cannot resume reading input vector records");
    }
    if (type == -1)
        G_fatal_error("Cannot read an input vector record");

    Vect_destroy_line_struct(current);
    Vect_destroy_line_struct(candidate);
    return unique;
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Remove duplicate arcs from a GRASS vector file.";

    /* Check arguments and read the tolerance. */
    struct Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Vector file with duplicate arcs";

    struct Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Vector file to receive unique arcs";

    struct Option *threshold = G_define_option();
    threshold->key = "threshold";
    threshold->type = TYPE_DOUBLE;
    threshold->description = "Distance within which locations will be considered identical";

    if (G_parser(argc, argv))
        return 1;

    char any_mapset[] = "";
    char *mapset = G_find_vector2(input->answer, any_mapset);
    if (!mapset)
        G_fatal_error("Could not find input vector <%s>", input->answer);
    if (std::string(mapset) != G_mapset())
        G_fatal_error("Input vector must be in the current mapset");

    std::string input_name = input->answer;
    input_name = input_name.substr(0, input_name.find('@'));
    std::string output_name = output->answer;
    const std::string::size_type qualifier = output_name.find('@');
    if (qualifier != std::string::npos) {
        if (output_name.substr(qualifier + 1) != G_mapset())
            G_fatal_error("Output vector must be in the current mapset");
        output_name.resize(qualifier);
    }

    if (input_name == output_name)
        G_fatal_error("Input and output vector names must differ");
    if (G_find_vector2(output_name.data(), G_mapset()) &&
        !G_yes("Overwrite the existing output vector? ", 0))
        return 1;

    /* Open the old and new level-one vectors and copy the header. */
    struct Map_info source = {}, destination = {};
    Vect_set_open_level(1);
    if (Vect_open_old(&source, input_name.data(), mapset) < 1)
        G_fatal_error("Cannot open existing input vector <%s>", input_name.c_str());
    if (Vect_open_new(&destination, output_name.data()) < 0)
        G_fatal_error("Cannot open new output vector <%s>", output_name.c_str());
    Vect_copy_head_data(&source.head, &destination.head);

    /* Use the stored snap threshold or zero when none was supplied. */
    double tolerance = threshold->answer ? std::strtod(threshold->answer, nullptr) : -1.0;
    if (tolerance < 0.0)
        tolerance = source.snap_thresh > 0.0 ? source.snap_thresh : 0.0;

    const int unique = write_unique_arcs(source, destination, tolerance);
    Vect_close(&source);
    if (Vect_close(&destination) < 0)
        G_fatal_error("Cannot finish output vector <%s>", output_name.c_str());
    fprintf(stderr, "Stored %d unique arcs.\n", unique);
    return 0;
}
