#include <string>
#include "glob.h"

int set_cat(CELL result, CELL *cat, struct Categories *categories)
{
    if (result == 0)
        return 1;
    std::string label;
    for (int index = 0; index < nfiles; ++index) {
        if (index)
            label += "; ";
        const char *part = G_get_cat(cat[index], &labels[index]);
        if (part && *part)
            label += part;
        else
            label += "category " + std::to_string(cat[index]);
    }
    G_set_cat(result, label.data(), categories);
    return 0;
}
