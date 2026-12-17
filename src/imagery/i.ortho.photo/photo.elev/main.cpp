/* Read the imagery target and select the elevation raster in its mapset. */
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "imagery.h"
#include "ortholib.h"
#include "vask.h"

namespace
{
bool choose_elevation(const char *group, char *elevation, char *raster, char *mapset)
{
    char title[80];
    snprintf(title, sizeof(title), "Please select the elevation raster for group <%s>", group);
    V_clear();
    V_line(1, title);
    V_line(4, "Elevation raster file:");
    V_line(6, "Enter list to see available raster files.");
    V_ques(elevation, 's', 4, 28, 20);

    while (true)
    {
        V_intrpt_ok();
        if (!V_call() || !*elevation)
            return false;
        if (strcmp(elevation, "list") == 0)
        {
            I_list_elev(0);
            *elevation = 0;
            continue;
        }

        char name[1024], requested[1024]{};
        if (!G_name_is_fully_qualified(elevation, name, requested))
            strcpy(name, elevation);
        char *found = G_find_cell(name, requested);
        if (found && strlen(name) < 40 && strlen(found) < 40)
        {
            strcpy(raster, name);
            strcpy(mapset, found);
            return true;
        }
        G_warning("Raster file [%s] is unavailable in the target location", elevation);
        *elevation = 0;
    }
}
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s group\n", argv[0]);
        return EXIT_FAILURE;
    }
    G_gisinit(argv[0]);
    char *group = argv[1];
    if (G_legal_filename(group) < 0 || !I_find_group(group))
    {
        G_warning("Imagery group [%s] does not exist", group);
        return EXIT_FAILURE;
    }

    char location[1024]{}, target_mapset[1024]{};
    if (!I_get_target(group, location, target_mapset))
    {
        G_warning("Select a target for group [%s] first", group);
        return EXIT_FAILURE;
    }

    char raster[40]{}, mapset[40]{}, previous_location[80]{};
    char expression[80]{}, units[80] = "METERS", null_value[80] = "*";
    I_get_group_elev(group, raster, mapset, previous_location, expression, units, null_value);

    G_create_alt_env();
    G_setenv_in_memory("LOCATION_NAME", location);
    if (G_mapset_permissions(target_mapset) <= 0)
    {
        G_switch_env();
        G_warning("Cannot open target mapset [%s] in location [%s]", target_mapset, location);
        return EXIT_FAILURE;
    }
    G_setenv_in_memory("MAPSET", target_mapset);
    G_create_alt_search_path();

    /* Resolve the elevation map in the target search path. */
    char elevation[1024]{};
    if (*raster && strcmp(previous_location, location) == 0)
        G_strncpy(elevation, raster, sizeof(elevation) - 1);
    const bool selected = choose_elevation(group, elevation, raster, mapset);
    G_switch_env();
    G_switch_search_path();
    if (!selected)
        return EXIT_SUCCESS;

    if (!I_put_group_elev(group, raster, mapset, location, expression, units, null_value))
    {
        G_warning("Cannot store elevation reference for group [%s]", group);
        return EXIT_FAILURE;
    }
    fprintf(stderr, "Group [%s] uses elevation [%s@%s] in location [%s]\n",
            group, raster, mapset, location);
    return EXIT_SUCCESS;
}
