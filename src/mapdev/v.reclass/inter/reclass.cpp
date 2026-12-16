static const char rcsid[] = "$Header$";

#include <algorithm>
#include <limits>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "edit.h"
#include "geometry.h"
#include "local_proto.h"

int main(int argc, char **argv)
{
    /* Initialize GIS routines. */
    G_gisinit(argv[0]);

    /* Display the program heading. */
    G_clear_screen();
    fprintf(stderr, "\n\nRECLASS:  Program for reassigning category codes\n");

    /* Get names for old and new files. */
    char old_name[4096], new_name[4096];
    const char *found = G_ask_vector_old("Enter name of data layer to be reclassified", old_name);
    if (!found)
        return 0;
    std::string mapset = found;

    const char *output_mapset = G_ask_vector_new("Enter name of NEW RECLASSIFIED map", new_name);
    if (!output_mapset)
        return 0;

    /* Is this an area map? */
    const bool area = G_yes("Is this an AREA map?", 1) != 0;
    const bool dissolve = area && G_yes("Dissolve common boundaries?", 1);

    /* Establish the conversion table from the source labels. */
    Categories cats = {};
    if (G_read_vector_cats(old_name, mapset.data(), &cats) < 0)
        G_fatal_error("Unable to read categories for <%s>", old_name);

    /* The form indexes its conversion table with int category numbers. */
    if (cats.num < 0 || cats.num == std::numeric_limits<CELL>::max())
        G_fatal_error("Too many categories in <%s>", old_name);
    std::vector<long> table(static_cast<std::size_t>(cats.num) + 1);

    /* Let the user build the reclass table. */
    maketable(&cats, table.data(), 0);
    std::vector<ReclassRule> rules;
    CELL largest = -1;
    for (CELL category = 0; category <= cats.num; ++category) {
        const long mapped = table[category];
        if (mapped < std::numeric_limits<CELL>::min() || mapped > std::numeric_limits<CELL>::max())
            G_fatal_error("Category %ld is outside the supported range", mapped);
        if (mapped) {
            ReclassRule rule;
            rule.ranges.push_back({category, category});
            rule.category = static_cast<CELL>(mapped);
            largest = std::max(largest, rule.category);
            rules.push_back(std::move(rule));
        }
    }
    if (largest < 0)
        G_fatal_error("No new categories specified. <%s> was not created", new_name);

    /* Prepare the new category labels, using the first matching old label. */
    Categories new_cats = {};
    char empty_title[] = "";
    G_init_cats(largest, empty_title, &new_cats);
    G_set_cat(0, G_get_cat(0, &cats), &new_cats);
    std::set<CELL> named;
    for (const ReclassRule &rule : rules) {
        if (named.insert(rule.category).second)
            G_set_cat(rule.category, G_get_cat(rule.ranges.front().low, &cats), &new_cats);
    }
    G_free_cats(&cats);
    if (E_edit_cats(new_name, &new_cats, -1) < 0) {
        G_free_cats(&new_cats);
        return 0;
    }

    /* Run the same rule-driven writer as the command-line entry point. */
    if (!write_reclassified_vector(old_name, mapset.data(), new_name, rules, area, dissolve))
        G_fatal_error("Unable to reclassify <%s>", old_name);
    const int written = G_write_vector_cats(new_name, &new_cats);
    G_free_cats(&new_cats);
    if (written < 0)
        G_fatal_error("Unable to create category file for <%s>", new_name);

    /* Tell the user what they have just done. */
    printf("\n\nYou have just reclassified map [%s in %s]\n"
           "into new map [%s in %s]\n\n", old_name, mapset.c_str(), new_name, output_mapset);
    return 0;
}
