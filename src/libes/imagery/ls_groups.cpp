/*************************************************************
* I_list_groups (full)
* I_list_subgroups (group, full)
*************************************************************/
#include <algorithm>
#include <filesystem>
#include <signal.h>
#include <stdlib.h>
#include <string>
#include <vector>

#include "imagery.h"

static std::vector<std::string> group_entries(std::string &element)
{
    G_make_mapset_element(element.data());
    const std::filesystem::path path = std::filesystem::path(G_gisdbase()) /
                                        G_location() / G_mapset() / element;
    std::vector<std::string> names;
    std::error_code error;
    const std::filesystem::directory_iterator end;
    for (std::filesystem::directory_iterator entry(path, error);
         !error && entry != end; entry.increment(error))
    {
        const std::string name = entry->path().filename().string();
        if (!name.empty() && name.front() != '.')
            names.push_back(name);
    }
    std::sort(names.begin(), names.end());
    return names;
}

static void print_columns(FILE *output, const std::vector<std::string> &names)
{
    size_t width = 0;
    for (const std::string &name : names)
        width = std::max(width, name.size() + 2);
    const size_t columns = std::max(size_t{1}, 80 / width);
    const size_t rows = (names.size() + columns - 1) / columns;
    for (size_t row = 0; row < rows; ++row)
    {
        for (size_t index = row; index < names.size(); index += rows)
        {
            if (index + rows < names.size())
                fprintf(output, "%-*s", static_cast<int>(width), names[index].c_str());
            else
                fprintf(output, "%s", names[index].c_str());
        }
        fputc('\n', output);
    }
}

static int list_groups(char *group, int full)
{
    std::string element = "group";
    if (group)
        element += std::string("/") + group + "/subgroup";
    std::vector<std::string> names = group_entries(element);

#ifdef SIGPIPE
    void (*old_signal)(int) = signal(SIGPIPE, SIG_IGN);
#endif
    const char *pager = getenv("GRASS_PAGER");
    FILE *page = pager && *pager ? G_popen(pager, "w") : nullptr;
    FILE *output = page ? page : stdout;

    if (group)
        fprintf(output, "Available subgroups in group %s\n", group);
    else
        fprintf(output, "Available groups\n");
    fprintf(output, "---------------------------------\n");

    if (names.empty())
        fprintf(output, "no %s files available\n", group ? "subgroup" : "group");
    else if (full)
    {
        for (std::string &name : names)
        {
            fprintf(output, "%s", name.c_str());
            Ref ref;
            if (group)
                I_get_subgroup_ref(group, name.data(), &ref);
            else
            {
                char title[50];
                I_get_group_title(name.data(), title, sizeof title);
                if (*title)
                    fprintf(output, " (%s)", title);
                I_get_group_ref(name.data(), &ref);
            }
            fputc('\n', output);
            for (int index = 0; index < ref.nfiles; ++index)
                fprintf(output, "\t%s in %s\n", ref.file[index].name, ref.file[index].mapset);
            if (ref.nfiles <= 0)
                fprintf(output, "\t** empty **\n");
            I_free_group_ref(&ref);
        }
    }
    else
        print_columns(output, names);

    fprintf(output, "---------------------------------\n");
    if (page)
        G_pclose(page);
#ifdef SIGPIPE
    if (old_signal != SIG_ERR)
        signal(SIGPIPE, old_signal);
#endif

    fprintf(stdout, "hit RETURN to continue -->");
    fflush(stdout);
    int input;
    while ((input = getchar()) != '\n' && input != EOF)
        ;
    return 0;
}

int I_list_groups(int full)
{
    return list_groups(nullptr, full);
}

int I_list_subgroups(char *group, int full)
{
    return list_groups(group, full);
}
