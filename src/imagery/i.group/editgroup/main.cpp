#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "imagery.h"
#include "vask.h"

namespace
{
using Raster = std::pair<std::string, std::string>;
constexpr int rows_per_page = 10;

bool mark_rasters(const std::vector<Raster> &rasters, const std::vector<bool> &defaults,
                  const char *instruction, std::vector<int> &marked)
{
    for (std::size_t first = 0; first < rasters.size(); first += rows_per_page)
    {
        const int count = static_cast<int>(std::min<std::size_t>(rows_per_page, rasters.size() - first));
        char choices[rows_per_page][3]{}, labels[rows_per_page][120]{};
        V_clear();
        V_line(2, instruction);
        if (first + count < rasters.size())
            V_line(3, "More rasters on the next page");
        for (int index = 0; index < count; index++)
        {
            const Raster &raster = rasters[first + index];
            if (!defaults.empty() && defaults[first + index])
                choices[index][0] = 'x';
            snprintf(labels[index], sizeof(labels[index]), "%s in %s",
                     raster.first.c_str(), raster.second.c_str());
            V_const(labels[index], 's', index + 6, 3, 70);
            V_ques(choices[index], 's', index + 6, 0, 2);
        }

        char end[4]{};
        V_line(count + 8, "Enter 'end' to finish marking rasters:");
        V_ques(end, 's', count + 8, 39, 3);
        V_intrpt_ok();
        if (!V_call())
            return false;

        for (int index = 0; index < count; index++)
            if (choices[index][0] == 'x' || choices[index][0] == 'X')
                marked.push_back(static_cast<int>(first) + index);
        if (strcmp(end, "end") == 0)
            break;
    }
    return true;
}

std::vector<Raster> available_rasters(const std::set<Raster> &existing)
{
    namespace fs = std::filesystem;
    std::vector<Raster> results;
    const fs::path location(G_location_path());

    for (int index = 0; const char *mapset = G_mapset_name(index); index++)
    {
        std::error_code error;
        const fs::path directory = location / mapset / "cellhd";
        fs::directory_iterator entries(directory, error);
        if (error)
            continue;
        std::vector<std::string> names;
        for (const fs::directory_entry &entry : entries)
            if (entry.is_regular_file(error) && !error)
                names.push_back(entry.path().filename().string());
        std::sort(names.begin(), names.end());
        for (const std::string &name : names)
            if (!existing.count({name, mapset}))
                results.emplace_back(name, mapset);
    }
    return results;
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
    if (G_legal_filename(group) < 0)
    {
        G_warning("Invalid imagery group name [%s]", group);
        return EXIT_FAILURE;
    }

    const bool existing = I_find_group(group);
    Ref original{};
    I_init_group_ref(&original);
    const std::unique_ptr<Ref, decltype(&I_free_group_ref)> old_group(&original, I_free_group_ref);
    if (existing)
        I_get_group_ref(group, &original);

    std::vector<Raster> current;
    std::vector<bool> keep;
    for (int index = 0; index < original.nfiles; index++)
    {
        Ref_Files &raster = original.file[index];
        current.emplace_back(raster.name, raster.mapset);
        keep.push_back(G_find_cell(raster.name, raster.mapset) != nullptr);
    }
    const std::set<Raster> existing_rasters(current.begin(), current.end());
    const std::vector<Raster> available = available_rasters(existing_rasters);

    while (true)
    {
        std::vector<int> retained, added;
        if (!mark_rasters(current, keep, "Remove the 'x' from rasters to remove from the group", retained) ||
            !mark_rasters(available, {}, "Mark an 'x' by rasters to add to the group", added))
            return EXIT_SUCCESS;
        if (retained.size() == current.size() && added.empty())
        {
            fprintf(stderr, "No changes to group [%s]\n", group);
            return EXIT_SUCCESS;
        }

        Ref updated{};
        I_init_group_ref(&updated);
        const std::unique_ptr<Ref, decltype(&I_free_group_ref)> new_group(&updated, I_free_group_ref);
        /* Transfer the existing color assignments with the retained rasters. */
        for (const int index : retained)
            I_transfer_group_ref_file(&original, index, &updated);
        for (const int index : added)
        {
            Raster raster = available[index];
            I_add_file_to_group_ref(raster.first.data(), raster.second.data(), &updated);
        }

        fprintf(stderr, "Group [%s] contains %d rasters\n", group, updated.nfiles);
        for (int index = 0; index < updated.nfiles; index++)
            fprintf(stderr, "  %s in %s\n", updated.file[index].name, updated.file[index].mapset);
        char confirmation[] = "Look ok? ";
        if (!G_yes(confirmation, -1))
            continue;
        if (!I_put_group_ref(group, &updated))
        {
            G_warning("Cannot save imagery group [%s]", group);
            return EXIT_FAILURE;
        }
        fprintf(stderr, "Group [%s] %s\n", group, existing ? "updated" : "created");
        return EXIT_SUCCESS;
    }
}
