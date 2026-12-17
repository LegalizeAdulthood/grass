#include <cmath>
#include "gis.h"
#include "site.h"
#include "volume_sites.h"

std::vector<VolumeSite> read_volume_sites(char *name, int field)
{
    char *mapset = G_find_file2("site_lists", name, "");
    FILE *input = mapset ? G_sites_open_old(name, mapset) : nullptr;
    if (!input)
        G_fatal_error("Cannot open sites <%s>", name);

    int dimensions, category, strings, attributes;
    if (G_site_describe(input, &dimensions, &category, &strings, &attributes) != 0 ||
        dimensions < 3 || field < 1 || field > attributes)
        G_fatal_error("Sites <%s> need elevation and numeric field %d", name, field);
    Site *sample = G_site_new_struct(category, dimensions, strings, attributes);
    std::vector<VolumeSite> sites;
    /* One-based field indices select an attribute beyond the coordinate fields. */
    int status;
    while ((status = G_site_get(input, sample)) != -1) {
        if (status < 0)
            G_fatal_error("Invalid record in sites <%s>", name);
        const double z = sample->dim[0];
        const double value = sample->dbl_att[field - 1];
        if (std::isfinite(sample->east) && std::isfinite(sample->north) &&
            std::isfinite(z) && std::isfinite(value))
            sites.push_back({sample->east, sample->north, z, value});
    }
    G_site_free_struct(sample);
    fclose(input);
    if (sites.empty())
        G_fatal_error("No valid points found in sites <%s>", name);
    return sites;
}
