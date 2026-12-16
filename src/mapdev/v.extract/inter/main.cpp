/* updated by Roger Miller <rgrmill@rt66.com> 4/02 */
/* updated for GRASS 5 9/99 */
/*  @(#)do_select.c     1.1  2/26/90    RLG */
/*  @(#)main.c          1.0  2/26/91    RLG , for 4.0*/

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include "vector_interchange.h"

namespace {

void add_selection(std::string &selection, const std::string &value)
{
    if (!selection.empty())
        selection += ',';
    selection += value;
}

/* Resolve a label through its stored category range, including SCS labels
   with fields separated by punctuation. */
bool add_label(struct Categories &categories, const std::string &label, std::string &selection)
{
    bool found = false;
    for (int i = 0; i < categories.ncats; ++i) {
        CELL first, last;
        const char *value = G_get_ith_c_raster_cat(&categories, i, &first, &last);
        if (!value)
            continue;
        const std::string text(value);
        const std::string::const_iterator separator = std::find_if(
            text.begin(), text.end(),
            [](unsigned char letter) { return std::ispunct(letter) != 0; });
        if (text != label && std::string(text.cbegin(), separator) != label)
            continue;

        std::string range = std::to_string(first);
        if (last != first)
            range += "-" + std::to_string(last);
        add_selection(selection, range);
        found = true;
    }
    if (!found)
        fprintf(stderr, "Category label <%s> was not found.\n", label.c_str());
    return found;
}

std::string selection_file(const std::string &name)
{
    namespace fs = std::filesystem;
    const fs::path path(name);
    std::error_code error;
    if (path.has_parent_path() || fs::is_regular_file(path, error))
        return name;
    return (fs::path(G_location_path()) / G_mapset() / path).string();
}

bool read_label_file(const std::string &path, struct Categories &labels, std::string &selection)
{
    std::ifstream input(path);
    if (!input) {
        fprintf(stderr, "Cannot open label file <%s>.\n", path.c_str());
        return false;
    }

    std::string row;
    while (std::getline(input, row)) {
        if (!row.empty() && row.back() == '\r')
            row.pop_back();
        if (!row.empty() && !add_label(labels, row, selection))
            return false;
    }
    return !input.bad();
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    puts("Select vector features by category number or label.");

    std::string type;
    while (type.empty()) {
        std::string reply;
        if (!interchange_reply("Object type (area, edge, line, or site) [area]: ", reply)) {
            if (feof(stdin))
                return 0;
            type = "area";
        }
        else {
            switch (std::tolower(static_cast<unsigned char>(reply.front()))) {
            case 'a': type = "area"; break;
            case 'e': type = "edge"; break;
            case 'l': type = "line"; break;
            case 's': type = "site"; break;
            default: fputs("Choose area, edge, line, or site.\n", stderr);
            }
        }
    }

    const bool dissolve = type == "area" && G_yes("Dissolve common boundaries? ", 0);
    const bool by_label = G_yes("Use category names? ", 0);
    char element[] = "dig", name[4096], output[4096];
    char *mapset = G_ask_old("Enter vector map", name, element, "vector");
    if (!mapset)
        return 0;
    const std::string input = std::string(name) + "@" + mapset;

    struct Categories labels = {};
    if (by_label && G_read_vector_cats(name, mapset, &labels) < 0)
        G_fatal_error("Cannot read labels for <%s>", input.c_str());

    if (!G_ask_any("Enter name for resultant vector map", output, element, "vector", 1)) {
        if (by_label)
            G_free_cats(&labels);
        return 0;
    }

    std::vector<std::string> arguments = {
        "input=" + input, std::string("output=") + output, "type=" + type
    };

    std::string categories;
    const bool from_file = G_yes(by_label ? "Use a file of label names? " :
                                 "Use a file of categories? ", 0) != 0;
    if (from_file) {
        std::string file;
        if (!interchange_reply(by_label ? "Label filename: " : "Category filename: ", file)) {
            if (by_label)
                G_free_cats(&labels);
            return 0;
        }
        const std::string path = selection_file(file);
        if (by_label) {
            if (!read_label_file(path, labels, categories)) {
                G_free_cats(&labels);
                return 1;
            }
        }
        else
            arguments.push_back("file=" + path);
    }
    else {
        std::string selection;
        while (interchange_reply(by_label ? "Enter category label (RETURN to finish): " :
                                  "Enter category number (RETURN to finish): ", selection)) {
            if (by_label)
                add_label(labels, selection, categories);
            else
                add_selection(categories, selection);
        }
    }
    if (by_label)
        G_free_cats(&labels);

    if (by_label || !from_file) {
        if (categories.empty())
            return 0;
        arguments.push_back("list=" + categories);
    }

    /* A dissolved map is assigned one output category. */
    int replacement = 0;
    if (dissolve) {
        std::string value;
        while (interchange_reply("Category number for dissolved areas: ", value)) {
            char *end;
            const long number = std::strtol(value.c_str(), &end, 10);
            if (*end == '\0' && number > 0 && number <= std::numeric_limits<int>::max()) {
                replacement = static_cast<int>(number);
                break;
            }
            fputs("Enter a positive category number.\n", stderr);
        }
        if (replacement == 0)
            return 0;
        arguments.push_back("-d");
    }
    arguments.push_back("new=" + std::to_string(replacement));

    return run_vector_interchange("v.extract", std::move(arguments));
}
