/**********************************************************
* I_get_group_elev (group, elev_layer, mapset_elev, tl, math_exp, units, nd);
* I_put_group_elev (group, elev_layer, mapset_elev, tl, math_exp, units, nd);
**********************************************************/
#include <array>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>

#include "orthophoto.h"
#include "ortholib.h"

namespace
{
constexpr std::array<const char *, 6> fields{
    "elevation layer", "mapset elevation", "location",
    "math expresion", "units", "no data values"
};
/* Existing callers allocate at least these lengths for the six fields. */
constexpr std::array<std::size_t, 6> limits{40, 40, 80, 80, 80, 80};
}

/* Put the elevation reference into the group file ELEVATION. */
int I_put_group_elev(char *group, char *elev, char *mapset, char *location,
                     char *expression, char *units, char *null_value)
{
    const std::array<const char *, 6> values{elev, mapset, location, expression, units, null_value};
    for (std::size_t field = 0; field < values.size(); field++)
        if (!values[field] || strlen(values[field]) >= limits[field] ||
            strpbrk(values[field], "\r\n"))
            return 0;

    FILE *output = I_fopen_group_elev_new(group);
    if (!output)
        return 0;

    for (std::size_t field = 0; field < values.size(); field++)
        fprintf(output, "%-16s:%s\n", fields[field], values[field]);
    const bool written = ferror(output) == 0;
    return fclose(output) == 0 && written;
}

/* Read the existing labelled format without losing spaces in an expression. */
int I_get_group_elev(char *group, char *elev, char *mapset, char *location,
                     char *expression, char *units, char *null_value)
{
    if (!I_find_group_elev_file(group))
        return 0;
    const std::unique_ptr<FILE, decltype(&fclose)> input(I_fopen_group_elev_old(group), fclose);
    if (!input)
    {
        G_warning("Unable to open the elevation file for group [%s]", group);
        return 0;
    }

    std::array<std::string, 6> values;
    char line[256];
    for (std::size_t field = 0; field < values.size(); field++)
    {
        if (!fgets(line, sizeof(line), input.get()))
            return 0;
        line[strcspn(line, "\r\n")] = '\0';
        char *colon = strchr(line, ':');
        if (!colon)
            return 0;
        *colon++ = '\0';
        G_strip(line);
        G_strip(colon);
        if (strcmp(line, fields[field]) || strlen(colon) >= limits[field])
            return 0;
        values[field] = colon;
    }
    const std::array<char *, 6> result{elev, mapset, location, expression, units, null_value};
    for (std::size_t field = 0; field < values.size(); field++)
        strcpy(result[field], values[field].c_str());
    return 1;
}
