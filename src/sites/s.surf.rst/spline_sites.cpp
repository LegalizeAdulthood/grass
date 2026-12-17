#include "spline_sites.h"

#include <filesystem>
#include <stdexcept>
#include <string>

#include "run_command.h"
#include "site.h"

namespace
{
bool confirm_spline_conversion()
{
    char answer[100];
    for (;;)
    {
        fputs("Convert the legacy spline sites list in place? (y/n) [y] ", stderr);
        fflush(stderr);
        if (!fgets(answer, sizeof(answer), stdin))
            return false;
        G_strip(answer);
        if (!answer[0] || answer[0] == 'y' || answer[0] == 'Y')
            return true;
        if (answer[0] == 'n' || answer[0] == 'N')
            return false;
    }
}
}

SplineSites open_spline_sites(char *name, int elevation, int smoothing)
{
    char *mapset = G_find_file2("site_lists", name, "");
    if (!mapset)
        throw std::runtime_error("Input spline sites list not found");

    SplineSites sites;
    sites.source.reset(G_sites_open_old(name, mapset));
    if (!sites.source)
        throw std::runtime_error("Cannot open input spline sites list");

    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    if (G_site_describe(sites.source.get(), &dimensions, &category, &strings, &numbers) != 0)
        throw std::runtime_error("Cannot identify input spline sites format");

    if (numbers == 0 && category != -1)
    {
        // Offer the existing compatibility conversion only in the current mapset.
        if (!G_find_file2("site_lists", name, G_mapset()))
            throw std::runtime_error("Legacy spline sites must be in the current mapset to convert");
        G_warning("Old sites data format detected");
        if (!confirm_spline_conversion())
            throw std::runtime_error("Legacy sites have no decimal elevation attribute");

        sites.source.reset();
        const std::filesystem::path helper = std::filesystem::path(G_gisbase()) /
            "etc" / (std::string("s.o2n.tps") + GRASS_EXECUTABLE_SUFFIX);
        const std::string program = helper.string();
        if (run_command(program, {program, std::string("sites=") + name}) != 0)
            throw std::runtime_error("Cannot convert the legacy spline sites list");
        sites.source.reset(G_sites_open_old(name, G_mapset()));
        if (!sites.source ||
            G_site_describe(sites.source.get(), &dimensions, &category, &strings, &numbers) != 0)
            throw std::runtime_error("Cannot read the converted spline sites list");
    }

    if (elevation < 1 || elevation > numbers || smoothing < 0 || smoothing > numbers)
        throw std::runtime_error("Selected spline decimal attribute is missing");

    // Capture the source timestamp for residual sites and raster history.
    Site_head header{};
    if (G_site_get_head(sites.source.get(), &header) != 0)
        throw std::runtime_error("Cannot read the spline sites header");
    const std::unique_ptr<char, decltype(&G_free)> old_name(header.name, G_free);
    const std::unique_ptr<char, decltype(&G_free)> description(header.desc, G_free);
    const std::unique_ptr<char, decltype(&G_free)> form(header.form, G_free);
    const std::unique_ptr<char, decltype(&G_free)> labels(header.labels, G_free);
    const std::unique_ptr<char, decltype(&G_free)> time_text(header.stime, G_free);
    const std::unique_ptr<TimeStamp, decltype(&G_free)> timestamp(header.time, G_free);
    if (timestamp)
        sites.timestamp = *timestamp;
    return sites;
}
