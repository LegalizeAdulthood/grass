#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>
#include "list.h"
#include "file_transfer.h"

namespace fs = std::filesystem;

static std::vector<std::string> dependents(char *name, char *mapset)
{
    char **maps = nullptr;
    std::vector<std::string> names;
    if (G_is_reclassed_to(name, mapset, nullptr, &maps) > 0)
    {
        for (char **map = maps; *map; ++map)
        {
            names.emplace_back(*map);
            G_free(*map);
        }
        G_free(maps);
    }
    return names;
}

static bool stage_reference_removal(char *name, char *mapset, const fs::path &location,
                                    const fs::path &scratch,
                                    std::vector<ManageFileTransfer> &files)
{
    char parent[256], owner[256];
    if (G_is_reclass(name, mapset, parent, owner) != 1)
        return true;

    const std::vector<std::string> maps = dependents(parent, owner);
    const std::string qualified = std::string(name) + "@" + mapset;
    std::string remaining;
    bool deleted = false;
    for (const std::string &map : maps)
        if (map == qualified)
            deleted = true;
        else
            remaining += map + "\n";
    if (!deleted)
        return true;
    if (G_legal_filename(parent) < 0 || G_legal_filename(owner) < 0)
        return false;

    const fs::path reference = location / owner / "cell_misc" / parent / "reclassed_to";
    fs::path staged;
    if (!remaining.empty())
    {
        staged = scratch / "reclassed_to";
        std::ofstream output(staged);
        output << remaining;
        output.close();
        if (!output)
            return false;
    }
    files.push_back({staged, reference, scratch / "reclassed_to.old"});
    return true;
}

int do_remove(int index, char *name)
{
    char *mapset = G_mapset();
    char unqualified[512], owner[512];
    if (G_name_is_fully_qualified(name, unqualified, owner))
    {
        if (std::strcmp(owner, mapset) != 0)
        {
            G_warning("Cannot remove <%s> outside the current mapset", name);
            return -1;
        }
        name = unqualified;
    }
    if (G_legal_filename(name) < 0)
        return -1;

    const bool raster = std::strcmp(list[index].element[0], "cell") == 0;
    if (raster)
    {
        const std::vector<std::string> children = dependents(name, mapset);
        if (!children.empty())
        {
            fprintf(stderr, "[%s@%s] is a base map. Remove reclassed map%s first:\n",
                    name, mapset, children.size() == 1 ? "" : "s");
            for (const std::string &child : children)
                fprintf(stderr, " %s\n", child.c_str());
            return 0;
        }
    }

    const fs::path location(G_internal_location_path());
    const fs::path directory = location / mapset;
    char *temporary = G_tempfile();
    const fs::path scratch(temporary);
    G_free(temporary);
    std::error_code error;
    if (!fs::create_directory(scratch, error))
    {
        G_warning("Cannot stage removal for <%s>", name);
        return -1;
    }

    std::vector<ManageFileTransfer> files;
    if (raster && !stage_reference_removal(name, mapset, location, scratch, files))
    {
        G_warning("Cannot update the raster reference for <%s>", name);
        fs::remove_all(scratch, error);
        return -1;
    }

    fprintf(stdout, "REMOVE [%s]\n", name);
    const int len = get_description_len(index);
    for (int i = 0; i < list[index].nelem; ++i)
    {
        const fs::path item = directory / list[index].element[i] / name;
        const bool present = fs::exists(item, error);
        if (error)
        {
            G_warning("Cannot inspect <%s>", item.string().c_str());
            fs::remove_all(scratch, error);
            return -1;
        }
        fprintf(stdout, " %-*s %s\n", len, list[index].desc[i], present ? "" : "MISSING");
        if (present)
            files.push_back({{}, item, scratch / std::to_string(i)});
    }
    if (raster)
        files.push_back({{}, directory / "colr2" / mapset / name, scratch / "colr2.old"});

    return transfer_map_files(files, scratch);
}
