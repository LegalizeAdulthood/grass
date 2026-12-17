#include "imagery_frontend.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    char group[1024], subgroup[1024], signature[1024], output[1024];
    char prompt[] = "";
    char output_prompt[] = "Enter resultant output raster map";

    if (!I_ask_group_old(prompt, group))
        return 0;
    if (std::strlen(group) >= 50)
    {
        G_warning("Imagery group name is too long");
        return 1;
    }
    if (!I_ask_subgroup_old(prompt, group, subgroup))
        return 0;
    if (std::strlen(subgroup) >= 50)
    {
        G_warning("Imagery subgroup name is too long");
        return 1;
    }
    if (!I_ask_sigset_file_old(prompt, group, subgroup, signature) ||
        !G_ask_cell_new(output_prompt, output))
        return 0;

    return run_imagery_command("i.smap", {std::string("group=") + group,
                                          std::string("subgroup=") + subgroup,
                                          std::string("signaturefile=") + signature,
                                          std::string("output=") + output});
}
