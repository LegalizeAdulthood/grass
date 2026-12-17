#pragma once

#include <array>
#include <cstdio>

#include "imagery.h"

struct ImageryColorSelection
{
    char group[1024]{};
    Ref ref{};

    ImageryColorSelection()
    {
        I_init_group_ref(&ref);
    }

    ~ImageryColorSelection()
    {
        for (Ref_Color *color : channels())
        {
            G_free(color->table);
            G_free(color->index);
        }
        I_free_group_ref(&ref);
    }

    ImageryColorSelection(const ImageryColorSelection &) = delete;
    ImageryColorSelection &operator=(const ImageryColorSelection &) = delete;

    std::array<Ref_Color *, 3> channels()
    {
        return {{&ref.red, &ref.grn, &ref.blu}};
    }

    bool select()
    {
        if (!I_ask_group_old("", group))
            return false;
        if (I_get_group_ref(group, &ref) <= 0 || ref.nfiles == 0)
            G_fatal_error("No rasters in imagery group [%s]", group);

        /* Allow changes to the group's color configuration before processing. */
        char title[240];
        snprintf(title, sizeof(title), "LOCATION: %s  MAPSET: %s  GROUP: %s",
                 G_location(), G_mapset(), group);
        if (!I_ask_ref_colors(title, &ref))
            return false;
        if (I_put_group_ref(group, &ref) <= 0)
            G_fatal_error("Cannot save the group color assignments");
        return true;
    }

    void add_output(char *result)
    {
        /* Associate the result with the imagery group. */
        I_add_file_to_group_ref(result, G_mapset(), &ref);
        if (I_put_group_ref(group, &ref) <= 0)
            G_fatal_error("Cannot add the result to imagery group [%s]", group);
    }
};
