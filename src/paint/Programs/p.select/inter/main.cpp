#include <cstdlib>
#include <cstring>

#include "gis.h"
#include "painter_selection.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    while (true)
    {
        for (const std::string &name : list_painters())
            fprintf(stdout, "%s\n", name.c_str());
        fprintf(stdout, "\n");
        if (show_current_painter())
            fprintf(stdout, "Hit RETURN to continue, or select a new painter> ");
        else
            fprintf(stdout, "Select a painter, or hit RETURN to quit> ");
        fflush(stdout);
        char name[1024];
        if (!fgets(name, sizeof(name), stdin))
            return EXIT_SUCCESS;
        name[strcspn(name, "\r\n")] = '\0';
        G_strip(name);
        if (!*name || select_painter(name, false) == 0)
            return EXIT_SUCCESS;
    }
}
