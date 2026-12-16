/* program to grow image one cell */

#include <string.h>
#include <stdlib.h>
#include "gis.h"
#include "run_command.h"
#include <filesystem>

static const char *const intro[] =
{
"GROW ",
" ",
"The grow command accepts an input map layer and creates an",
"output map layer by enlarging all continguous areas by one",
"cell (around the perimeter).  All added cells are assigned a",
"category value of one.",
" ",
"An option is available for complete binary output; otherwise,",
"nonzero category values for all cells in the input map layer",
"will be preserved.",
NULL
};

int main(int argc, char *argv[])
{
    int i;
    char input[256];
    char *mapset;
    char output[256];

    G_gisinit(argv[0]);

    for (i=0; intro[i]; i++)
      fprintf (stdout,"%s\n",intro[i]);

    char input_prompt[] = "Name of map to be grown";
    mapset = G_ask_cell_old(input_prompt, input);
    if (!mapset)
        return 2;

    char output_prompt[] = "Name of result map";
    if (!G_ask_cell_new(output_prompt, output))
        return 2;

    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_COMMAND_DIRECTORY;
    const std::string program = (directory / ("r.grow" GRASS_EXECUTABLE_SUFFIX)).string();
    char *qualified = G_fully_qualified_name(input, mapset);
    std::vector<std::string> arguments{
        program, std::string("input=") + qualified, std::string("output=") + output};
    G_free(qualified);
    char binary_prompt[] = "Should the result be a 0/1 map? (non-zero values would become 1)";
    if (G_yes(binary_prompt, -1))
        arguments.emplace_back("-b");
    if (run_command(program, arguments) != 0)
        G_fatal_error("Error running r.grow");
    return 0;
}
