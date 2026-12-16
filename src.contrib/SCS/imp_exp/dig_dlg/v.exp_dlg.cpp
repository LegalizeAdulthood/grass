/* @(#)v.export_dlg.c	1.2   03/08/91 GRASS4.0 */
/* @(#)Vexport_dlg.c	1.2   06/27/90 */
/*
**  Written by Dave Gerdes  6/89
**  US Army Construction Engineering Research Lab
**  modified by : RL Glenn, SCS, CGIS Division
*/
#include <algorithm>
#include <cstdio>
#include <string>

#include "gis.h"
#include "dlg_export_layout.h"
#include "scs_dlg.h"

/*
USAGE:  v.out.dlg.scs input=vector file   output=dlg file
*/

void add_scs_dlg_label(std::vector<std::string> &labels, struct Categories *cats,
                       int index, int category, const char *element)
{
    std::string label = G_get_cat(category, cats);
    /* Use the first label field (SCS uses ':' between fields). */
    const std::string::size_type separator = label.find_first_of(":\r\n");
    if (separator != std::string::npos)
        label.resize(separator);
    if (label.empty())
        G_warning("No label for %s %d, category %d", element, index, category);

    char prefix[32], code[32];
    std::snprintf(prefix, sizeof(prefix), "%5d\t", index);
    std::snprintf(code, sizeof(code), "\t%6d \n", category);
    labels.push_back(prefix + label + code);
}

int main(int argc, char **argv)
{
    /* Show advertising */
    G_gisinit(argv[0]);
    G_define_module()->description = "Exports a vector map as SCS DLG-3.";

    struct Option *input = G_define_option();
    input->key = "input";
    input->type = TYPE_STRING;
    input->required = YES;
    input->gisprompt = "old,dig,vector";
    input->description = "Vector input map";

    struct Option *output = G_define_option();
    output->key = "output";
    output->type = TYPE_STRING;
    output->required = YES;
    output->gisprompt = "new,dlg,dlg";
    output->description = "DLG-3 Optional format output map";

    if (G_parser(argc, argv))
        return 1;

    char *name = input->answer;
    char *mapset = G_find_vector2(name, "");
    if (!mapset)
        G_fatal_error("Could not find vector map <%s>", name);

    /* Check for dig_cats file for this map */
    struct Categories cats = {};
    if (G_read_vector_cats(name, mapset, &cats) < 0)
        G_fatal_error("Unable to read vector categories for <%s>", name);

    /* Do initial read of input DIGIT file */
    struct Map_info map = {};
    if (Vect_open_old(&map, name, mapset) < 2 || !map.all_areas || !map.all_isles)
        G_fatal_error("Vector map <%s> needs topology. Run v.support first.", name);
    if (map.n_lines == 0)
        G_fatal_error("Vector map <%s> has no geometry to export", name);

    FILE *dlg = G_fopen_new("dlg", output->answer);
    if (!dlg)
        G_fatal_error("Unable to write DLG output <%s>", output->answer);

    build_area_one(&map);
    shuffle_dots(&map);
    std::vector<std::string> labels;
    write_scs_dlg_head(&map, dlg);
    write_dlg_nodes(&map, dlg);
    write_scs_dlg_areas(&map, dlg, &cats, labels);
    write_scs_dlg_lines(&map, dlg, &cats, labels);

    const bool dlg_error = std::ferror(dlg) != 0;
    if (std::fclose(dlg) != 0 || dlg_error)
        G_fatal_error("Unable to finish DLG output <%s>", output->answer);

    Vect_close(&map);
    G_free_cats(&cats);

    /* Keep the sorted attribute file without invoking an external sort. */
    std::string attribute_name = std::string(output->answer) + ".att";
    FILE *attributes = G_fopen_new("dlg", attribute_name.data());
    if (!attributes)
        G_fatal_error("Unable to write DLG attributes <%s>", attribute_name.c_str());
    std::sort(labels.begin(), labels.end());
    for (const std::string &label : labels)
        if (std::fputs(label.c_str(), attributes) == EOF)
            G_fatal_error("Unable to write DLG attributes <%s>", attribute_name.c_str());
    if (std::fclose(attributes) != 0)
        G_fatal_error("Unable to finish DLG attributes <%s>", attribute_name.c_str());

    return 0;
}
