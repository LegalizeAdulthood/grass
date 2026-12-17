#include <cstdlib>

#include "gis.h"
#include "painter_selection.h"

int main(int argc, char **argv)
{
    G_no_gisinit();
    G_define_module()->description = "Selects a device for GRASS hardcopy output.";
    const std::vector<std::string> names = list_painters();
    std::string choices;
    for (const std::string &name : names)
    {
        if (!choices.empty())
            choices += ',';
        choices += name;
    }

    Option *painter = G_define_option();
    painter->key = "painter";
    painter->type = TYPE_STRING;
    painter->description = "Name of the painter to select";
    if (!choices.empty())
        painter->options = choices.data();
    Flag *list = G_define_flag(), *print = G_define_flag(), *quiet = G_define_flag();
    list->key = 'l';
    list->description = "List available painters";
    print->key = 'p';
    print->description = "Print the current painter";
    quiet->key = 'q';
    quiet->description = "Select the painter quietly";
    if (G_parser(argc, argv))
        return EXIT_FAILURE;

    const int status = painter->answer ? select_painter(painter->answer, quiet->answer) : EXIT_SUCCESS;
    if (list->answer)
        for (const std::string &name : names)
            fprintf(stdout, "%s\n", name.c_str());
    if (print->answer)
        show_current_painter();
    return status;
}
