#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <filesystem>
#include <memory>
#include <string>

#include "imagery.h"
#include "run_command.h"

namespace
{
struct MenuItem
{
    const char *label;
    const char *program;
};

constexpr std::array<MenuItem, 8> items{{
    {"Select or modify imagery group", "i.group"},
    {"Select or modify imagery group target", "photo.target"},
    {"Select or modify target elevation model", "photo.elev"},
    {"Select or modify imagery group camera", "photo.camera"},
    {"Compute image-to-photo transformation", "photo.2image"},
    {"Initialize exposure station parameters", "photo.init"},
    {"Compute orthophoto rectification parameters", "photo.2target"},
    {"Rectify imagery files", "photo.rectify"}
}};

bool active_group(char *group)
{
    Ref reference{};
    I_init_group_ref(&reference);
    const std::unique_ptr<Ref, decltype(&I_free_group_ref)> files(&reference, I_free_group_ref);
    return I_get_group_ref(group, &reference) > 0 && reference.nfiles > 0;
}

bool select_group(char *group)
{
    char prompt[] = "Enter imagery group for orthophoto rectification";
    if (!I_ask_group_old(prompt, group))
        return false;
    if (!active_group(group))
    {
        G_warning("Group [%s] has no rasters", group);
        return false;
    }
    return I_put_group(group) > 0;
}

void run_menu_item(std::size_t index, char *group)
{
    const std::filesystem::path base(G_gisbase());
    const char *folder = index == 0 ? "etc/bin/inter" : "etc/imagery";
    const std::string name = items[index].program;
    const std::filesystem::path path = base / folder / (name + GRASS_EXECUTABLE_SUFFIX);
    if (!std::filesystem::exists(path))
    {
        if (index == 0)
            select_group(group);
        else
            G_warning("The staged program %s is unavailable", name.c_str());
        return;
    }

    const std::string program = path.string();
    std::vector<std::string> arguments{program};
    if (index > 0)
        arguments.emplace_back(group);
    if (run_command(program, arguments) != 0)
        G_warning("The program %s returned an error", name.c_str());
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char group[1024]{};
    if ((!I_get_group(group) || !active_group(group)) && !select_group(group))
        return EXIT_SUCCESS;

    while (I_get_group(group) && active_group(group))
    {
        fprintf(stderr, "\ni.ortho.photo - Imagery group %s\n\n", group);
        for (std::size_t index = 0; index < items.size(); index++)
            fprintf(stderr, "%zu. %s\n", index + 1, items[index].label);
        fprintf(stderr, "\nRETURN exits the menu\n> ");
        char choice[100];
        if (!fgets(choice, sizeof(choice), stdin))
            return EXIT_SUCCESS;
        choice[strcspn(choice, "\r\n")] = '\0';
        G_strip(choice);
        if (!*choice)
            return EXIT_SUCCESS;
        if (choice[1] == '\0' && choice[0] >= '1' &&
            choice[0] <= '0' + static_cast<int>(items.size()))
            run_menu_item(static_cast<std::size_t>(choice[0] - '1'), group);
    }
    return EXIT_SUCCESS;
}
