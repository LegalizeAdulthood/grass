#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>

#include "imagery.h"
#include "run_command.h"

namespace
{
constexpr std::array<const char *, 4> helpers{{"title", "editgroup", "colors", "subgroup"}};

void edit_group(const char *name, const char *group)
{
    const std::filesystem::path base(G_gisbase());
    const std::string program =
        (base / "etc/imagery" / (std::string(name) + GRASS_EXECUTABLE_SUFFIX)).string();
    if (run_command(program, {program, group}) != 0)
        G_warning("The program %s returned an error", name);
}

bool has_rasters(char *group)
{
    Ref group_ref{};
    I_init_group_ref(&group_ref);
    const std::unique_ptr<Ref, decltype(&I_free_group_ref)> reference(&group_ref, I_free_group_ref);
    return I_get_group_ref(group, &group_ref) > 0 && group_ref.nfiles > 0;
}

bool choose_action(char *group)
{
    while (true)
    {
        const bool populated = has_rasters(group);
        G_clear_screen();
        fprintf(stderr, "LOCATION: %s  MAPSET: %s  GROUP: %s\n\n", G_location(), G_mapset(), group);
        fprintf(stderr, "1. Select a different group\n\n2. Edit group title\n\n"
                        "3. Add or remove raster files\n\n");
        if (populated)
            fprintf(stderr, "4. Assign colors to the group\n\n5. Create a subgroup\n\n");
        fprintf(stderr, "RETURN exits the menu\n> ");
        char choice[80];
        if (!fgets(choice, sizeof(choice), stdin))
            return false;
        choice[strcspn(choice, "\r\n")] = '\0';
        G_strip(choice);
        if (!*choice)
            return false;
        if (strcmp(choice, "1") == 0)
            return true;
        if (choice[1] == '\0' && choice[0] >= '2' && choice[0] <= (populated ? '5' : '3'))
            edit_group(helpers[choice[0] - '2'], group);
    }
}
}

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char group[1024]{}, title[200];
    char blank[] = "", description[] = "Create an imagery group or edit an existing group.";
    char prompt[] = "Please enter the group to be created or modified", exit_message[] = "EXIT";
    char *info[] = {title, blank, description, blank, prompt, nullptr};
    snprintf(title, sizeof(title), "LOCATION: %s  MAPSET: %s", G_location(), G_mapset());
    while (I_vask_group_new(info, group, exit_message))
    {
        if (!I_find_group(group))
        {
            fprintf(stderr, "Group [%s] does not exist.\n", group);
            char question[] = "Do you wish to create a new group? ";
            if (!G_yes(question, 0))
                continue;
            edit_group("editgroup", group);
            if (!I_find_group(group))
                continue;
        }
        if (I_put_group(group) <= 0)
        {
            G_warning("Cannot save the current imagery group");
            return EXIT_FAILURE;
        }
        if (!choose_action(group))
            break;
    }
    return EXIT_SUCCESS;
}
