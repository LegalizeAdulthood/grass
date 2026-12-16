#include <filesystem>
#include <string>
#include <system_error>
#include <vector>
#include "list.h"

namespace fs = std::filesystem;

struct CopyElement
{
    fs::path destination;
    fs::path staged;
    fs::path backup;
    bool present = false;
    bool saved = false;
    bool written = false;
};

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
    std::vector<CopyElement> elements;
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
        CopyElement item{to / element / target, scratch / id, scratch / (id + ".old")};

        item.present = fs::exists(input, error);
        if (error || (item.present &&
                      !copy_element(input, item.staged, raster && element == "cell_misc", error)))
        {
            G_warning("Cannot copy <%s>", input.string().c_str());
            completed = false;
            break;
        }
        fprintf(stdout, " %-*s %s\n", len, list[index].desc[i],
                item.present ? "" : "MISSING");
        elements.push_back(item);
    }

    /* Remove the secondary color table if it exists, as in the legacy copy. */
    if (raster)
        elements.push_back({to / "colr2" / G_mapset() / target, {}, scratch / "colr2.old"});

    if (completed)
    {
        hold_signals(1);
        for (CopyElement &item : elements)
        {
            if (fs::exists(item.destination, error))
            {
                fs::rename(item.destination, item.backup, error);
                item.saved = !error;
            }
            if (!error && item.present)
            {
                fs::create_directories(item.destination.parent_path(), error);
                if (!error)
                {
                    fs::rename(item.staged, item.destination, error);
                    item.written = !error;
                }
            }
            if (error)
            {
                G_warning("Cannot update <%s>: %s", item.destination.string().c_str(),
                          error.message().c_str());
                completed = false;
                break;
            }
        }
        hold_signals(0);
    }

    bool restored = true;
    if (!completed)
    {
        for (std::vector<CopyElement>::reverse_iterator item = elements.rbegin();
             item != elements.rend(); ++item)
        {
            if (item->written)
            {
                fs::remove_all(item->destination, error);
                if (error)
                    restored = false;
            }
            if (item->saved)
            {
                fs::rename(item->backup, item->destination, error);
                if (error)
                    restored = false;
            }
        }
    }
    if (restored)
        fs::remove_all(scratch, error);
    if (!restored || error)
        G_warning("Cannot clean up staged files in <%s>", scratch.string().c_str());

    return completed ? 0 : -1;
}
