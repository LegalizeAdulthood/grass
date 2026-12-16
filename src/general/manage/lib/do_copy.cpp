#include <filesystem>
#include <string>
#include <system_error>
#include <vector>
#include "list.h"
#include "file_transfer.h"

namespace fs = std::filesystem;

static bool copy_element(const fs::path &source, const fs::path &destination,
                         bool skip_reclass_references, std::error_code &error)
{
    const fs::file_status status = fs::symlink_status(source, error);
    if (error)
        return false;
    if (fs::is_symlink(status))
    {
        fs::copy_symlink(source, destination, error);
        return !error;
    }
    if (!fs::is_directory(status))
        return fs::copy_file(source, destination, error);

    if (!fs::create_directory(destination, error))
        return false;
    const fs::directory_iterator end;
    for (fs::directory_iterator entry(source, error); !error && entry != end;
         entry.increment(error))
    {
        const fs::path filename = entry->path().filename();
        const std::string name = filename.string();
        /* Match the old copy script's omission of hidden files. */
        if (name.front() == '.' ||
            (skip_reclass_references && name == "reclassed_to"))
            continue;
        if (!copy_element(entry->path(), destination / filename, false, error))
            return false;
    }
    return !error;
}

int do_copy(int index, char *source, char *mapset, char *target)
{
    const fs::path location(G_internal_location_path());
    const fs::path from = location / mapset;
    const fs::path to = location / G_mapset();
    const bool raster = std::string(list[index].element[0]) == "cell";
    std::vector<ManageFileTransfer> elements;
    std::error_code error;

    char *temporary = G_tempfile();
    const fs::path scratch(temporary);
    G_free(temporary);
    if (!fs::create_directory(scratch, error))
    {
        G_warning("Cannot stage copy for <%s>", target);
        return -1;
    }

    fprintf(stdout, "COPY [%s@%s] to [%s]\n", source, mapset, target);
    const int len = get_description_len(index);
    bool completed = true;
    for (int i = 0; i < list[index].nelem; ++i)
    {
        const fs::path element(list[index].element[i]);
        const fs::path input = from / element / source;
        const std::string id = std::to_string(i);
        const fs::path staged = scratch / id;

        const bool present = fs::exists(input, error);
        if (error || (present &&
                      !copy_element(input, staged, raster && element == "cell_misc", error)))
        {
            G_warning("Cannot copy <%s>", input.string().c_str());
            completed = false;
            break;
        }
        fprintf(stdout, " %-*s %s\n", len, list[index].desc[i],
                present ? "" : "MISSING");
        elements.push_back({present ? staged : fs::path(), to / element / target,
                            scratch / (id + ".old")});
    }

    /* Remove the secondary color table if it exists, as in the legacy copy. */
    if (raster)
        elements.push_back({{}, to / "colr2" / G_mapset() / target, scratch / "colr2.old"});

    if (completed)
        return transfer_map_files(elements, scratch);
    fs::remove_all(scratch, error);
    if (error)
        G_warning("Cannot clean up staged files in <%s>", scratch.string().c_str());
    return -1;
}
