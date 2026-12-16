/*
** Written by Dave Gerdes 11/90
** US Army Construction Engineering Research Lab
**
** Last modified by Dave Gerdes 12/90 to add dig_plus support
*/
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "Vect.h"
#include "gis.h"

namespace fs = std::filesystem;

namespace {

struct StagedGeometry
{
    fs::path file;

    ~StagedGeometry()
    {
        std::error_code ignored;
        fs::remove(file, ignored);
    }
};

/* Stage the replacement instead of truncating the open source file. */
void copy_legacy_records(Map_info &source, Map_info &destination, long size)
{
    Vect_copy_head_data(&source.head, &destination.head);
    const std::unique_ptr<line_pnts, decltype(&Vect_destroy_line_struct)> points(
        Vect_new_line_struct(), Vect_destroy_line_struct);

    /* Read by offset so the sequential reader cannot filter deleted lines. */
    for (;;) {
        const long offset = ftell(source.dig_fp);
        if (offset == size)
            return;
        if (offset < 0 || offset > size)
            throw std::runtime_error("Unable to locate a legacy vector record");

        const int type = V1_read_line(&source, points.get(), offset);
        if (type <= 0 || ftell(source.dig_fp) <= offset)
            throw std::runtime_error("Unable to read a legacy vector record");
        if (Vect_write_line(&destination, type, points.get()) < 0 || ferror(destination.dig_fp))
            throw std::runtime_error("Unable to write a portable vector record");
    }
}

void replace_geometry(const StagedGeometry &staged, const fs::path &geometry,
                      const fs::path &topology, const fs::path &topology_backup)
{
    /* Offsets and checks in the old topology describe the old digit file. */
    const bool had_topology = fs::exists(topology);
    if (had_topology)
        fs::rename(topology, topology_backup);

    std::error_code error;
    fs::rename(staged.file, geometry, error);
    if (error) {
        if (had_topology)
            fs::rename(topology_backup, topology);
        throw fs::filesystem_error("Unable to install the upgraded vector", staged.file, geometry, error);
    }

    if (had_topology)
        fs::remove(topology_backup);
}

int upgrade(const char *requested_name)
{
    std::string name = requested_name;
    const std::string::size_type at = name.find('@');
    if (at != std::string::npos) {
        if (name.substr(at + 1) != G_mapset())
            throw std::runtime_error("Only vectors in the current mapset can be upgraded");
        name.resize(at);
    }
    if (name.find_first_of("/\\:") != std::string::npos || G_legal_filename(name.data()) != 1)
        throw std::runtime_error("Illegal vector name");

    const fs::path mapset = fs::path(G_location_path()) / G_mapset();
    const fs::path geometry = mapset / "dig" / name;
    const fs::path topology = mapset / "dig_plus" / name;
    const std::uintmax_t size = fs::file_size(geometry);
    const fs::file_time_type modified = fs::last_write_time(geometry);
    if (size > static_cast<std::uintmax_t>(std::numeric_limits<long>::max()))
        throw std::runtime_error("Legacy vector exceeds the supported record offset range");

    /* Check the header version before creating any output. */
    Map_info source = {};
    Vect_set_open_level(1);
    const int level = Vect_open_old(&source, name.data(), G_mapset());
    std::unique_ptr<Map_info, decltype(&Vect_close)> input(
        source.dig_fp && source.level == 1 ? &source : nullptr, Vect_close);
    if (level < 1)
        throw std::runtime_error("Unable to open the legacy vector");
    if (source.head.Version_Major >= 4)
        return 1;

    const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
    std::string stage_name = "vfrom3-" + fs::path(temporary.get()).filename().string();
    const fs::path staged_path = geometry.parent_path() / stage_name;
    const fs::path saved_topology = topology.parent_path() / (stage_name + ".old");
    if (fs::exists(staged_path) || fs::exists(saved_topology) ||
        fs::exists(topology.parent_path() / stage_name))
        throw std::runtime_error("Temporary vector name is already in use");

    const StagedGeometry staged = {staged_path};
    Map_info destination = {};
    if (Vect_open_new(&destination, stage_name.data()) < 1)
        throw std::runtime_error("Unable to open the staged vector");
    std::unique_ptr<Map_info, decltype(&Vect_close)> output(&destination, Vect_close);

    copy_legacy_records(source, destination, static_cast<long>(size));
    if (Vect_close(output.release()) != 0)
        throw std::runtime_error("Unable to finish writing the portable vector");
    input.reset();

    if (fs::file_size(geometry) != size || fs::last_write_time(geometry) != modified)
        throw std::runtime_error("The legacy vector changed during conversion");
    replace_geometry(staged, geometry, topology, saved_topology);
    return 0;
}

}

int Vect_upgrade_from_3(const char *name)
{
    try {
        return upgrade(name);
    }
    catch (const std::exception &error) {
        G_warning("%s", error.what());
        return -1;
    }
}
