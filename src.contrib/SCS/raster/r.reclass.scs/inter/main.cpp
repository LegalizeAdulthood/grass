/* %W%   %G% */
/* @(#)main.c	        1.0   02/27/91
*    created - RL.Glenn, SCS
*     to allow names or categories for reclassification
*     to allow file input
*/
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "rule.h"

static bool read_category_list(std::istream &input, bool use_names,
                               struct Categories &categories,
                               std::vector<int> &values)
{
    std::string line;
    while (std::getline(input, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos)
            break;
        if (!use_names) {
            std::istringstream fields(line);
            int value;
            while (fields >> value)
                values.push_back(value);
            if (!fields.eof())
                return false;
            continue;
        }

        /* Look for the SCS label field before the first punctuation. */
        const std::string::size_type first = line.find_first_not_of(" \t\r");
        const std::string label = line.substr(first, line.find_last_not_of(" \t\r") + 1 - first);
        bool found = false;
        for (int category = 0; category <= categories.num; ++category) {
            const std::string stored = G_get_cat(category, &categories);
            const std::string::const_iterator delimiter = std::find_if(
                stored.begin(), stored.end(), [](unsigned char value) {
                    return std::ispunct(value) != 0;
                });
            if (label == std::string(stored.begin(), delimiter)) {
                values.push_back(category);
                found = true;
            }
        }
        if (!found) {
            G_warning("Category name <%s> not found", label.c_str());
            return false;
        }
    }
    return !values.empty() && !input.bad();
}

int main(int argc, char *argv[])
{
    G_gisinit(argv[0]);
    G_clear_screen();

    char cell[] = "cell";
    char current_mapset[4096];
    char input[4096];
    char output[4096];
    char *mapset = G_ask_old("Enter raster map", input, cell, "raster");
    if (!mapset)
        return 0;
    snprintf(current_mapset, sizeof(current_mapset), "%s", mapset);

    struct Categories source_categories{};
    if (G_read_cats(input, current_mapset, &source_categories) < 0)
        G_fatal_error("Cannot read categories for <%s>", input);
    if (!G_ask_any("Enter name for reclass raster map", output, cell, "raster", 1))
        return 0;

    struct Categories target_categories{};
    char empty_title[] = "";
    G_init_cats(0, empty_title, &target_categories);
    RULE *rules = nullptr;
    RULE *last = nullptr;

    /* Reclass data collection. */
    do {
        G_clear_screen();
        fprintf(stderr, "\nRECLASSIFICATION CATEGORY INPUT\n");
        const bool names = G_yes("Do you want to use category names?", 0) != 0;
        const bool from_file = G_yes(names ? "Do you want to use a file of names?"
                                          : "Do you want to use a file of categories?", 0) != 0;
        std::vector<int> values;
        if (from_file) {
            /* Use a category list from a mapset file. */
            char file_name[4096];
            char element[] = "";
            char *list_mapset = G_ask_old(names ? "Enter label file name"
                                              : "Enter category file name",
                                         file_name, element, "ascii");
            if (!list_mapset)
                return 0;
            const std::filesystem::path path =
                std::filesystem::path(G_location_path()) / list_mapset / file_name;
            std::ifstream input_list(path);
            if (!input_list || !read_category_list(input_list, names, source_categories, values))
                G_fatal_error("Cannot read category list <%s>", file_name);
        }
        else {
            /* Use a list of category names or numbers entered at the prompt. */
            fprintf(stderr, "Enter category %s, one per line. End with a blank line.\n",
                    names ? "names" : "numbers");
            std::stringstream input_list;
            char line[1024];
            while (G_getl(line, sizeof(line), stdin) && *line)
                input_list << line << '\n';
            if (!read_category_list(input_list, names, source_categories, values))
                G_fatal_error("No valid categories entered");
        }

        fprintf(stderr, "Enter a reclass category value: ");
        char answer[128];
        int target;
        if (!G_getl(answer, sizeof(answer), stdin) || sscanf(answer, "%d", &target) != 1)
            G_fatal_error("No reclass category entered");
        std::string rule;
        for (int value : values)
            rule += std::to_string(value) + ' ';
        rule += "= " + std::to_string(target);
        if (parse(rule.data(), &rules, &last, &target_categories) < 0)
            G_fatal_error("Invalid reclassification rule");
    } while (G_yes("Do you have another category list?", 0));

    G_clear_screen();
    fprintf(stderr, "Reclass process begins:\n");
    const int status = reclass(input, current_mapset, output, rules, &target_categories, nullptr);
    while (rules) {
        RULE *next = rules->next;
        G_free(rules);
        rules = next;
    }
    G_free_cats(&source_categories);
    G_free_cats(&target_categories);
    return status < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
