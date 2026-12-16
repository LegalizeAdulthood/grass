/*
*
*  THIS PROGRAM CONVERTS GRASS VECTOR DATA INTO MAPINFO IMPORT FORMAT.
*  ONLY ONE DATA TYPE CAN BE CONVERTED AT A TIME (SITE, LINE, OR AREA),
*  PRODUCING A MAPINFO IMPORT FILE IN THE MAPSET ELEMENT MAPINFO.
*
*  WRITTEN BY:
*  R.L. Glenn, USDA, NRCS, 9/19/95
*/

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

#include "gis.h"
#include "mapinfo_export.h"
#include "mapinfo_header.h"

namespace {

int current_datum()
{
    const std::filesystem::path permanent = std::filesystem::path(G_location_path()) / "PERMANENT";
    std::string datum_file = (permanent / "DATUM_INFO").string();
    char name[32] = {};
    /* Check for a legacy DATUM_INFO file, then the current location metadata. */
    std::error_code error;
    if (std::filesystem::is_regular_file(datum_file, error))
        G_lookup_key_value_from_file(datum_file.data(), "datum", name, sizeof(name));
    else if (std::filesystem::is_regular_file(permanent / "PROJ_INFO", error)) {
        const char *datum = G_database_datum_name();
        if (datum)
            std::snprintf(name, sizeof(name), "%s", datum);
    }

    if (G_strcasecmp(name, "nad27") == 0)
        return 27;
    if (G_strcasecmp(name, "nad83") == 0)
        return 83;
    return G_yes("Is this data NAD27? ", 1) ? 27 : 83;
}

bool choose_feature(MapInfoFeature &feature)
{
    puts("\nData type to be converted:\n  1  Site\n  2  Line\n  3  Area");
    fputs("Enter a number (1-3, or RETURN to quit): ", stdout);
    fflush(stdout);

    char answer[64];
    if (!std::fgets(answer, sizeof(answer), stdin))
        return false;
    if (answer[0] == '2')
        feature = MapInfoFeature::line;
    else if (answer[0] == '3')
        feature = MapInfoFeature::area;
    else if (answer[0] == '1') {
        /* GRASS supports sites in both the site lists and digit files. */
        puts("\nSource of site data:\n  1  Site list\n  2  Digit file");
        fputs("Enter a number (1-2, or RETURN to quit): ", stdout);
        fflush(stdout);
        if (!std::fgets(answer, sizeof(answer), stdin))
            return false;
        if (answer[0] == '1')
            feature = MapInfoFeature::site;
        else if (answer[0] == '2')
            feature = MapInfoFeature::point;
        else
            return false;
    }
    else
        return false;
    return true;
}

}

int main(int argc, char **argv)
{
    /* Initialize the GIS library. */
    G_gisinit(argv[0]);
    if (argc > 1 && (std::strcmp(argv[1], "help") == 0 || std::strcmp(argv[1], "--help") == 0)) {
        puts("v.out.mapinfo exports a site list or vector features to MapInfo exchange files.\n"
             "Choose the datum, feature type and source when prompted. Output goes in mpinfo.");
        return 0;
    }

    /* Get the projection type before asking for files. */
    const int projection = G_projection();
    if (projection != PROJECTION_LL && projection != PROJECTION_UTM && projection != PROJECTION_SP)
        G_fatal_error("MapInfo export requires geographic, UTM, or State Plane coordinates");
    const int datum = current_datum();
    const int zone = projection == PROJECTION_LL ? 0 : G_zone();
    const std::string coordinate_system = mapinfo_projection(projection, datum, zone);
    if (coordinate_system.empty())
        G_fatal_error("No MapInfo definition for projection %d, datum NAD%d, and zone %d",
                      projection, datum, zone);

    char element[] = "mpinfo";
    do {
        MapInfoFeature feature = MapInfoFeature::site;
        if (!choose_feature(feature))
            return 0;
        const bool sites = feature == MapInfoFeature::site;
        char name[4096];
        char site_prompt[] = "Site file to convert";
        char vector_prompt[] = "Vector file to convert";
        char *mapset = sites ? G_ask_sites_old(site_prompt, name) : G_ask_vector_old(vector_prompt, name);
        if (!mapset)
            return 0;

        char output[4096];
        if (!G_ask_new("MapInfo exchange filename", output, element, "MapInfo exchange"))
            return 0;
        std::string mif_name = std::string(output) + ".mif";
        std::string mid_name = std::string(output) + ".mid";
        if ((G_find_file(element, mif_name.data(), G_mapset()) ||
             G_find_file(element, mid_name.data(), G_mapset())) &&
            !G_yes("Overwrite the existing exchange files? ", 0))
            return 0;

        /* Initialize the sites or vector reader, including the categories. */
        std::FILE *site = nullptr;
        struct Map_info map = {};
        struct Categories labels = {};
        if (sites) {
            site = G_fopen_sites_old(name, mapset);
            if (!site)
                G_fatal_error("Unable to open site list <%s>", name);
        }
        else {
            if (Vect_open_old(&map, name, mapset) < 2)
                G_fatal_error("Vector file <%s> needs topology. Run v.support first.", name);
            if (G_read_vector_cats(name, mapset, &labels) < 0)
                G_init_cats(0, "", &labels);
        }

        std::FILE *mif = G_fopen_new(element, mif_name.data());
        if (!mif)
            G_fatal_error("Unable to open MapInfo exchange file <%s>", mif_name.c_str());
        std::FILE *mid = G_fopen_new(element, mid_name.data());
        if (!mid)
            G_fatal_error("Unable to open MapInfo exchange file <%s>", mid_name.c_str());

        /* Convert the selected feature type to MIF geometry and MID attributes. */
        if (!write_mapinfo_header(mif, coordinate_system, !sites))
            G_fatal_error("Unable to write the MapInfo header");
        if (sites) {
            write_mapinfo_sites(site, mif, mid);
            std::fclose(site);
        }
        else {
            if (feature == MapInfoFeature::area)
                write_mapinfo_areas(map, labels, mif, mid);
            else {
                const bool edges = feature == MapInfoFeature::line &&
                    G_yes("Convert area edges as lines? ", 0);
                write_mapinfo_lines(map, labels, mif, mid, feature, edges);
            }
            Vect_close(&map);
            G_free_cats(&labels);
        }
        const bool write_error = std::ferror(mif) || std::ferror(mid);
        const bool mif_closed = std::fclose(mif) == 0;
        const bool mid_closed = std::fclose(mid) == 0;
        if (write_error || !mif_closed || !mid_closed)
            G_fatal_error("Unable to finish MapInfo exchange files <%s>", output);
    } while (G_yes("Convert another file? ", 1));

    return 0;
}
