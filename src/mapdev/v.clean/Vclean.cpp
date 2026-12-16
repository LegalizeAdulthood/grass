/*
**  Written by Dave Gerdes  11/90
**  US Army Construction Engineering Research Lab
**
**  Last modified by Dave Gerdes  12/90 to add dig_plus support
*/
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "gis.h"
#include "Vect.h"

namespace fs = std::filesystem;

namespace {

struct Stage {
    fs::path geometry;
    fs::path topology;

    ~Stage()
    {
        std::error_code ignored;
        fs::remove(geometry, ignored);
        fs::remove(topology, ignored);
    }
};

bool write_topology(struct Map_info &map, const Stage &stage)
{
    struct Plus_head head = {};
    dig_map_to_head(&map, &head);
    FILE *output = std::fopen(stage.topology.string().c_str(), "wb");
    if (!output)
        return false;

    /* The file checks must describe the staged geometry. */
    char *original = map.digit_file;
    std::string staged_file = stage.geometry.string();
    map.digit_file = staged_file.data();
    const bool written = dig_write_plus_file(output, &map, &head) == 0 && !std::ferror(output);
    map.digit_file = original;
    return std::fclose(output) == 0 && written;
}

void replace_files(const fs::path &geometry, const fs::path &topology,
                   const Stage &stage, bool publish_topology)
{
    /* Remove the old offsets from view before installing the new geometry. */
    const fs::path old_topology = topology.parent_path() / (stage.topology.filename().string() + ".old");
    const bool had_topology = fs::exists(topology);
    if (had_topology)
        fs::rename(topology, old_topology);

    std::error_code error;
    fs::rename(stage.geometry, geometry, error);
    if (error) {
        if (had_topology)
            fs::rename(old_topology, topology);
        throw fs::filesystem_error("Cannot replace vector geometry", stage.geometry, geometry, error);
    }

    /* Old offsets no longer match. A failed topology install leaves a level-one map. */
    if (had_topology)
        fs::remove(old_topology);
    if (publish_topology)
        fs::rename(stage.topology, topology);
}

int compact(char *name, char *mapset)
{
    const fs::path location = fs::path(G_location_path()) / mapset;
    const fs::path geometry = location / "dig" / name;
    const fs::path topology = location / "dig_plus" / name;
    const std::uintmax_t original_size = fs::file_size(geometry);
    const fs::file_time_type modified = fs::last_write_time(geometry);

    struct Map_info input = {}, output = {};
    const int level = Vect_open_old(&input, name, mapset);
    if (level < 1)
        throw std::runtime_error("Cannot open the input vector");

    /* Stage the cleaned records so no in-place truncation is needed. */
    char *temporary = G_tempfile();
    std::string stage_name = "vclean-" + fs::path(temporary).filename().string();
    G_free(temporary);
    const fs::path staged_geometry = geometry.parent_path() / stage_name;
    const fs::path staged_topology = topology.parent_path() / stage_name;
    if (fs::exists(staged_geometry) || fs::exists(staged_topology) ||
        fs::exists(staged_topology.string() + ".old")) {
        Vect_close(&input);
        throw std::runtime_error("Temporary vector name is already in use");
    }
    const Stage stage = {staged_geometry, staged_topology};
    if (Vect_open_new(&output, stage_name.data()) < 1) {
        Vect_close(&input);
        throw std::runtime_error("Cannot open the staged vector");
    }
    Vect_copy_head_data(&input.head, &output.head);

    std::unordered_map<long, int> topology_lines;
    if (level >= 2)
        for (int i = 1; i <= input.n_lines; ++i)
            if (LINE_ALIVE(&input.Line[i]))
                topology_lines.emplace(input.Line[i].offset, i);
    bool publish_topology = level >= 2;
    int removed = 0;
    bool complete = false;
    struct line_pnts *points = Vect_new_line_struct();

    /* The ordinary sequential reader hides dead lines, so read by offset. */
    Vect_rewind(&input);
    for (;;) {
        const long offset = std::ftell(input.dig_fp);
        if (offset < 0)
            break;
        if (static_cast<std::uintmax_t>(offset) == original_size) {
            complete = true;
            break;
        }

        const int type = V1_read_line(&input, points, offset);
        if (type <= 0)
            break;

        if (type >= DEAD_LINE) {
            ++removed;
            continue;
        }

        const long destination = Vect_write_line(&output, type, points);
        if (destination < 0)
            break;
        if (publish_topology) {
            const std::unordered_map<long, int>::iterator entry = topology_lines.find(offset);
            if (entry == topology_lines.end())
                publish_topology = false;
            else {
                input.Line[entry->second].offset = destination;
                topology_lines.erase(entry);
            }
        }
    }
    Vect_destroy_line_struct(points);
    const bool geometry_written = Vect_close(&output) == 0 && complete;
    publish_topology = publish_topology && topology_lines.empty();
    const bool topology_written = !publish_topology ||
        (geometry_written && write_topology(input, stage));
    Vect_close(&input);

    if (!geometry_written || !topology_written)
        throw std::runtime_error("Could not prepare the compacted vector files");

    if (fs::file_size(geometry) != original_size || fs::last_write_time(geometry) != modified)
        throw std::runtime_error("Input vector changed during compaction");

    if (removed > 0)
        replace_files(geometry, topology, stage, publish_topology);
    return removed;
}

}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Removes dead lines from a GRASS vector file.";

    struct Option *map = G_define_option();
    map->key = "map";
    map->type = TYPE_STRING;
    map->required = YES;
    map->description = "Vector file to be cleaned";
    if (G_parser(argc, argv))
        return 1;

    char search_mapset[] = "";
    char *mapset = G_find_vector2(map->answer, search_mapset);
    if (!mapset)
        G_fatal_error("Could not find vector file <%s>", map->answer);
    if (std::string(mapset) != G_mapset())
        G_fatal_error("Only vectors in the current mapset can be cleaned");

    std::string name = map->answer;
    name = name.substr(0, name.find('@'));
    try {
        const int removed = compact(name.data(), mapset);
        std::fprintf(stderr, "%d dead line%s removed\n", removed, removed == 1 ? "" : "s");
    }
    catch (const std::exception &error) {
        std::fprintf(stderr, "Could not clean vector <%s>: %s\n", name.c_str(), error.what());
        return 1;
    }
    return 0;
}
