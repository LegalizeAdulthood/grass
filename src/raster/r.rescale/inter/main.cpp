#include <string.h>
#include <stdlib.h>
#include "gis.h"
#include "local_proto.h"
#include "run_command.h"
#include <filesystem>

int main (int argc, char *argv[])
{
	char title[200];
	char old_name[256], *old_mapset;
	char new_name[256];
	long old_min, old_max;
	long new_min, new_max;

	G_gisinit (argv[0]);

	G_clear_screen();
	fprintf (stdout,"This program allows you to rescale a data layer so that all\n");
	fprintf (stdout,"the data falls with in a range that you choose\n\n");

	/* ask for map to be rescaled */
	char input_prompt[] = "enter map to be rescaled";
	old_mapset = G_ask_cell_old(input_prompt, old_name);
	if (!old_mapset)
		exit(0);

	/* ask for new map */
	char output_prompt[] = "";
	if (!G_ask_cell_new(output_prompt, new_name))
		exit(0);

	/* should I determine range for user? */
	get_range(old_name, old_mapset, &old_min, &old_max, 0);

	/* ask user for data range to be rescaled, and title */
	*title = 0;
	new_min = 0;
	new_max = 255;

	ask (&old_min, &old_max, &new_min, &new_max, title);

    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_COMMAND_DIRECTORY;
    const std::string program = (directory / ("r.rescale" GRASS_EXECUTABLE_SUFFIX)).string();
    char *qualified = G_fully_qualified_name(old_name, old_mapset);
    std::vector<std::string> arguments{program, std::string("input=") + qualified,
        "from=" + std::to_string(old_min) + ',' + std::to_string(old_max),
        std::string("output=") + new_name,
        "to=" + std::to_string(new_min) + ',' + std::to_string(new_max)};
    G_free(qualified);
    if (*title)
        arguments.push_back(std::string("title=") + title);
    if (run_command(program, arguments) != 0)
        G_fatal_error("Error running r.rescale");
    return 0;
}
