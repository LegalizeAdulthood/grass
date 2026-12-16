/*
 * $Id$
 * updated by Roger Miller <rgrmill@rt66.com> 4/2002
 * updated by David D Gray <ddgray@armadce.demon.co.uk> 4/2000
 * updated GRASS 5 Bill Hughes 9/99
 * main.c    1.0   10/01/89
 * main.c    1.1   1/30/91
*    Created by : R.L.Glenn , Soil Conservation Service, USDA
*    Purpose: Productivity tool
*	      Provides a means of generating vector (digit) files
*             from an existing vector maplayer. Selects all vector
*             boundaries for 1 or several areas of a list of
*             user provided categories.
*
*
*  ------Rev 4.+ arguements --------------------------------------
*    Input arguements:
*             v.extract [-dn]  input=vector file to read
*                              output=vector file to create
*                              list=list of categories
*                                        separated by commas
*                              new=new category value or 0
*                              type=area,line, or site
*                              [file=category label file]
*
*    flags:
*         -d      : dissolve common boundaries
*         -n      : use category names, NOT numbers
*
*/
#include <cerrno>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

#include "gis.h"
#include "Vect.h"
#include "local_proto.h"
#include "vector_interchange.h"

namespace {

bool scan_category(const char *text, int &category, char **end)
{
    errno = 0;
    const long value = std::strtol(text, end, 10);
    if (*end == text || errno == ERANGE || value < std::numeric_limits<int>::min() ||
        value > std::numeric_limits<int>::max())
        return false;

    category = static_cast<int>(value);
    return true;
}

void add_category_range(const char *text, std::vector<int> &selection)
{
    int first, last;
    char *end;
    if (!scan_category(text, first, &end))
        G_fatal_error("Invalid category value <%s>", text);
    last = first;
    if (*end == '-' && !scan_category(end + 1, last, &end))
        G_fatal_error("Invalid category range <%s>", text);
    while (std::isspace(static_cast<unsigned char>(*end)))
        ++end;
    if (*end || first > last)
        G_fatal_error("Invalid category range <%s>", text);

    for (int value = first;; ++value) {
        if (selection.size() == static_cast<size_t>(std::numeric_limits<int>::max()))
            G_fatal_error("Too many categories to select");
        selection.push_back(value);
        if (value == last)
            break;
    }
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description =
        "Creates a vector map containing the selected features.";

    struct Flag *dissolve_flag = G_define_flag();
    dissolve_flag->key = 'd';
    dissolve_flag->description = "Dissolve common boundaries";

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
    output->gisprompt = "any,dig,vector";
    output->description = "Vector output map";

    struct Option *types = G_define_option();
    types->key = "type";
    types->type = TYPE_STRING;
    types->required = YES;
    types->options = "area,edge,line,site";
    types->description = "Select areas, edges, lines, or sites";

    struct Option *replacement = G_define_option();
    replacement->key = "new";
    replacement->type = TYPE_INTEGER;
    replacement->required = YES;
    replacement->description = "Replacement category value (0 keeps existing categories)";

    /* The interactive command resolves text labels to category numbers. */
    struct Option *list = G_define_option();
    list->key = "list";
    list->type = TYPE_STRING;
    list->multiple = YES;
    list->key_desc = "range";
    list->description = "Category numbers and inclusive ranges";

    struct Option *file = G_define_option();
    file->key = "file";
    file->type = TYPE_STRING;
    file->description = "Text file of category numbers or ranges, one per line";

    if (G_parser(argc, argv))
        return 1;

    std::vector<int> selection;
    if (file->answer) {
        std::ifstream categories(file->answer);
        if (!categories)
            G_fatal_error("Cannot open category file <%s>", file->answer);
        std::string line;
        while (std::getline(categories, line)) {
            const std::string::size_type start = line.find_first_not_of(" \t\r");
            if (start != std::string::npos && line[start] != '#')
                add_category_range(line.c_str() + start, selection);
        }
        if (categories.bad())
            G_fatal_error("Cannot read category file <%s>", file->answer);
    }
    else if (list->answers)
        for (char **item = list->answers; *item; ++item)
            add_category_range(*item, selection);
    if (selection.empty())
        G_fatal_error("Specify at least one category with list or file");

    char search_mapset[] = "";
    char *mapset = G_find_vector2(input->answer, search_mapset);
    if (!mapset)
        G_fatal_error("Cannot find vector map <%s>", input->answer);

    std::string source = input->answer;
    const std::string input_name = source.substr(0, source.find('@'));
    std::string output_name = output->answer;
    const std::string::size_type qualifier = output_name.find('@');
    if (qualifier != std::string::npos) {
        if (output_name.substr(qualifier + 1) != G_mapset())
            G_fatal_error("Output vector must be in the current mapset");
        output_name.resize(qualifier);
    }
    if (input_name == output_name && std::string(mapset) == G_mapset())
        G_fatal_error("Input and output vector names must differ");

    const char type = *types->answer;
    const bool dissolve = dissolve_flag->answer && type == 'a';
    const int count = static_cast<int>(selection.size());
    const int new_category = std::atoi(replacement->answer);
    const int maximum = type == 'a'
        ? xtract_area(count, selection.data(), source.data(), output_name.data(), dissolve, new_category)
        : xtract_line(count, selection.data(), source.data(), output_name.data(), new_category,
                      type == 'l' ? LINE : type == 's' ? DOT : AREA);
    if (maximum < 0)
        G_fatal_error("Unable to extract vector features from <%s>", input->answer);

    struct Categories source_labels = {}, output_labels = {};
    std::string resolved_name = input_name;
    const bool have_labels = G_read_vector_cats(resolved_name.data(), mapset, &source_labels) == 0;
    G_init_cats(0, output_name.data(), &output_labels);
    G_set_cat(0, "no data", &output_labels);

    char empty_label[] = "";

    /* Dissolving without an explicit new category uses the first requested category. */
    if (dissolve || new_category != 0) {
        const int category = new_category != 0 ? new_category : selection.front();
        G_set_cat(category, have_labels ? G_get_cat(category, &source_labels) : empty_label,
                  &output_labels);
    }
    else
        for (const int category : selection)
            G_set_cat(category, have_labels ? G_get_cat(category, &source_labels) : empty_label,
                      &output_labels);

    if (G_write_vector_cats(output_name.data(), &output_labels) < 0)
        G_fatal_error("Unable to write categories for <%s>", output_name.c_str());
    if (have_labels)
        G_free_cats(&source_labels);
    G_free_cats(&output_labels);

    return run_vector_interchange("v.support", {"map=" + output_name});
}
