#include <stdlib.h>
#include "gis.h"
#include "local_proto.h"
#include "run_command.h"
#include <filesystem>

int main (int argc, char *argv[])
{
    char method[100];
    int nsize;
    char input[256];
    char *mapset;
    char output[256];
    char title[1024];
    char prompt[] = "";

/* get user for mail message and pgm name */
    G_gisinit (argv[0]);

/* explain program to user */
    explain();

/* ask for the input raster file name */
    mapset = G_ask_cell_old(prompt, input);
    if (!mapset)
	exit(0);


/* get the method and the neighborhood size */
    ask_method(method);
    nsize = ask_nsize();

/* ask for new raster file name */
    if(NULL == G_ask_cell_new (prompt, output))
	exit(0);

    ask_title (input, output, method, nsize, title);

    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_COMMAND_DIRECTORY;
    const std::string program =
        (directory / ("r.neighbors" GRASS_EXECUTABLE_SUFFIX)).string();
    char *qualified = G_fully_qualified_name(input, mapset);
    std::vector<std::string> arguments{
        program, std::string("input=") + qualified, std::string("output=") + output,
        std::string("method=") + method, "size=" + std::to_string(nsize),
        std::string("title=") + title};
    G_free(qualified);
    return run_command(program, arguments);
}
