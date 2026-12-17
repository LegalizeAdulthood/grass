/*
 * $Id$
 *
 ******************************************************************************
 * MODULE:       s.to.vect -- Convert site_list to a vector point layer.
 *
 * AUTHOR(S):    Original author (1991) R.L. Glenn
 *                  - USDA, Soil Conservation Service
 *               Changes (1995) -- PWC (??) from NRCS
 *               Modified (2000-1) Eric G. Miller <egm2@jps.net>
 *
 * PURPOSE:      A general module to convert site_lists to vector point layers.
 *
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *               License (>=v2). Read the file COPYING that comes with GRASS
 *               for details.
 *
 ******************************************************************************/

#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "gis.h"
#include "site.h"
#include "dig_atts.h"
#include "local_proto.h"
#include "run_command.h"
#include "vector_coordinate_output.h"

namespace
{
enum class Field { category, string, dimension, decimal };
struct LabelSource
{
    Field field;
    int index;
};

LabelSource parse_label(const Option &option)
{
    if (!option.answer)
        return {Field::category, 0};
    const char *type = option.answers[0];
    const char *number = option.answers[1];
    if (!number || option.answers[2])
        throw std::runtime_error("Select a label using cat=type,index");

    Field field;
    if (std::strcmp(type, "string") == 0)
        field = Field::string;
    else if (std::strcmp(type, "decimal") == 0)
        field = Field::decimal;
    else if (std::strcmp(type, "dim") == 0)
        field = Field::dimension;
    else
        throw std::runtime_error("Unknown site attribute type");

    char *end = nullptr;
    errno = 0;
    const long index = std::strtol(number, &end, 10);
    const int first = field == Field::dimension ? 3 : 1;
    if (end == number || *end || errno == ERANGE || index < first ||
        index > std::numeric_limits<int>::max())
        throw std::runtime_error("Site attribute index is outside the permitted range");
    return {field, static_cast<int>(index) - first};
}

std::string site_label(const Site &site, LabelSource source, CELL category)
{
    switch (source.field)
    {
    case Field::category:
        return std::to_string(category);
    case Field::string:
        return site.str_att[source.index];
    case Field::dimension:
    case Field::decimal:
    {
        const double value = source.field == Field::dimension ? site.dim[source.index] :
                                                                site.dbl_att[source.index];
        char label[512];
        const int length = snprintf(label, sizeof(label), "%.15f", value);
        if (length < 0 || length >= static_cast<int>(sizeof(label)))
            throw std::runtime_error("Unable to format site attribute");
        return label;
    }
    }
    throw std::runtime_error("Invalid site label source");
}

void convert_sites(FILE *input, std::string stage, const char *output_name,
                   LabelSource label, dig_head header)
{
    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category_type = -1;
    if (G_site_describe(input, &dimensions, &category_type, &strings, &numbers) != 0)
        throw std::runtime_error("Unable to determine the input sites format");
    if ((label.field == Field::string && label.index >= strings) ||
        (label.field == Field::dimension && label.index >= dimensions - 2) ||
        (label.field == Field::decimal && label.index >= numbers))
        throw std::runtime_error("Selected site attribute does not exist");

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> site(
        G_site_new_struct(category_type, dimensions, strings, numbers), G_site_free_struct);
    if (!site)
        throw std::runtime_error("Unable to allocate sites record");

    // Vector attributes use integer categories. Fall back to site order as needed.
    if (category_type == FCELL_TYPE || category_type == DCELL_TYPE)
        G_warning("Sites have floating-point categories. Using sequential integers.");
    else if (category_type != CELL_TYPE)
        G_warning("Sites have no categories. Using sequential integers.");

    Map_info vector{};
    if (Vect_open_new(&vector, stage.data()) < 1)
        throw std::runtime_error("Unable to create staged vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> geometry(&vector, Vect_close);

    Vect_copy_head_data(&header, &vector.head);

    std::unique_ptr<FILE, decltype(&fclose)> attributes(
        G_fopen_new("dig_att", stage.data()), fclose);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> point(
        Vect_new_line_struct(), Vect_destroy_line_struct);
    if (!attributes || !point)
        throw std::runtime_error("Unable to allocate vector point output");

    Categories cats{};
    std::string title(output_name);
    G_init_cats(0, title.data(), &cats);
    const std::unique_ptr<Categories, decltype(&G_free_cats)> labels(&cats, G_free_cats);

    CELL count = 0;
    int status = 0;
    while ((status = G_site_get(input, site.get())) == 0)
    {
        if (count == std::numeric_limits<CELL>::max())
            throw std::runtime_error("Too many sites for sequential vector categories");
        ++count;

        /* make a vector dig record */
        const CELL category = category_type == CELL_TYPE ? site->ccat : count;
        double east[2] = {site->east, site->east};
        double north[2] = {site->north, site->north};
        attribute location{'P', site->east, site->north, category, 0};
        std::string value = site_label(*site, label, category);
        if (!std::isfinite(site->east) || !std::isfinite(site->north) ||
            Vect_copy_xy_to_pnts(point.get(), east, north, 2) < 0 ||
            Vect_write_line(&vector, DOT, point.get()) < 0 ||
            write_att_struct(attributes.get(), &location) < 0 ||
            G_set_cat(category, value.data(), &cats) != 1)
            throw std::runtime_error("Unable to write vector point and category");
    }
    if (status != EOF || ferror(input))
        throw std::runtime_error("Unable to read input sites record");
    if (fclose(attributes.release()) != 0 ||
        G_write_vector_cats(stage.data(), &cats) != 1 ||
        Vect_close(geometry.release()) != 0)
        throw std::runtime_error("Unable to finish vector point output");
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Convert a GRASS sites list to a vector point map.";

    Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Input sites list";
    input->gisprompt = "old,site_lists,site list";

    Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->description = "Output vector map";
    output->gisprompt = "new,dig,vector";

    Option *label = G_define_option();
    label->key = "cat";
    label->key_desc = "type,index";
    label->type = TYPE_STRING;
    label->multiple = YES;
    label->description = "Site attribute (string, dim, or decimal) to label the vector category";

    Flag *skip_header = G_define_flag();
    skip_header->key = 'p';
    skip_header->description = "Use default vector header values";

    if (G_parser(argc, argv))
        return EXIT_FAILURE;
    try
    {
        char *mapset = G_find_file2("site_lists", input->answer, "");
        if (!mapset)
            throw std::runtime_error("Input sites list not found");
        const std::unique_ptr<FILE, decltype(&fclose)> source(
            G_sites_open_old(input->answer, mapset), fclose);
        if (!source)
            throw std::runtime_error("Unable to open input sites list");

        std::string output_name(output->answer);
        const std::string::size_type qualifier = output_name.find('@');
        if (qualifier != std::string::npos)
        {
            if (output_name.substr(qualifier + 1) != G_mapset())
                throw std::runtime_error("The output vector must be in the current mapset");
            output_name.resize(qualifier);
        }
        if (output_name.find_first_of("/\\:") != std::string::npos ||
            G_legal_filename(output_name.data()) != 1)
            throw std::runtime_error("Invalid output vector name");
        if (G_find_vector2(output_name.data(), G_mapset()))
            throw std::runtime_error("The output vector already exists");

        dig_head header{};
        // Get map info from the user unless default values were requested.
        if (skip_header->answer)
            set_default_head_info(&header);
        else
        {
            new_screen();
            if (get_head_info(&header) < 0)
                return EXIT_FAILURE;
        }

        VectorCoordinateOutput vector(output_name);
        convert_sites(source.get(), vector.staged_name(), output_name.c_str(),
                      parse_label(*label), header);
        vector.publish();

        const std::filesystem::path helper = std::filesystem::path(G_gisbase()) /
            "etc" / (std::string("v.build") + GRASS_EXECUTABLE_SUFFIX);
        const std::string command = helper.string();
        const int status = run_command(command, {command, std::string("map=") + output_name,
                                                 "thresh=no"});
        if (status != 0)
            throw std::runtime_error("v.build could not create vector topology");
        printf("\n<%s> vector file complete\n", output_name.c_str());
        return EXIT_SUCCESS;
    }
    catch (const std::exception &error)
    {
        G_warning("%s", error.what());
        return EXIT_FAILURE;
    }
}
