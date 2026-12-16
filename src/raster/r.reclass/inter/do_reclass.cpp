#include <string>
#include "r.reclass.h"
#include "../cmd/rule.h"

int do_reclass(char *old_name, char *old_mapset, char *new_name,
               struct Categories *new_cats, const CELL *table, CELL min, CELL max)
{
    if (std::string(old_name) == new_name && std::string(old_mapset) == G_mapset()) {
        G_warning("Input and output rasters must be different");
        G_free_cats(new_cats);
        return 1;
    }

    RULE *first = nullptr;
    RULE *tail = nullptr;

    /* Translate the terminal table into the rules used by the command. */
    for (CELL category = min; ; ++category) {
        add_rule(&tail, category, category, table[category - min]);
        if (!first)
            first = tail;
        if (category == max)
            break;
    }

    /* Use the same writer for the raster, history, and source reference. */
    std::string title(new_cats->title);
    const int status =
        reclass(old_name, old_mapset, new_name, first, new_cats, title.data());

    while (first) {
        RULE *rule = first;
        first = rule->next;
        G_free(rule);
    }
    return status;
}
