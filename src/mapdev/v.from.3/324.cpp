/*
** Written by Dave Gerdes 11/90
** US Army Construction Engineering Research Lab
**
** Last modified by Dave Gerdes 12/90 to add dig_plus support
*/
#include <string>

#include "Vect.h"
#include "vector_interchange.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    G_define_module()->description = "Upgrades a version 3 vector map to portable version 4.";

    Option *input = G_define_option();
    input->key = "map";
    input->type = TYPE_STRING;
    input->required = YES;
    input->description = "Version 3 vector map to upgrade";

    Flag *discard = G_define_flag();
    discard->key = 'p';
    discard->description = "Remove the old topology without rebuilding it";

    if (G_parser(argc, argv))
        return 1;

    char search_mapset[] = "";
    const char *mapset = G_find_vector2(input->answer, search_mapset);
    if (!mapset)
        G_fatal_error("Could not find vector <%s>", input->answer);
    if (std::string(mapset) != G_mapset())
        G_fatal_error("Only vectors in the current mapset can be upgraded");

    std::string name = input->answer;
    const std::string::size_type qualifier = name.find('@');
    if (qualifier != std::string::npos)
        name.resize(qualifier);

    /* Rebuild existing topology unless the caller intends to make it later. */
    const bool rebuild = !discard->answer && G_find_file2("dig_plus", name.data(), G_mapset());
    const int result = Vect_upgrade_from_3(name.c_str());
    if (result == 1) {
        puts("File is already in version 4 format.");
        return 1;
    }
    if (result < 0)
        return 1;

    if (rebuild)
        return run_vector_interchange("v.support", {"map=" + name});
    fputs("Done.\n", stderr);
    return 0;
}
