#include <string.h>
#include <stdlib.h>
#include "gis.h"
#include "local_proto.h"
#include "run_command.h"
#include <filesystem>

int main(int argc, char *argv[])
{
    char input[256], *mapset, output[256];
    double *distances;
    char units[100];
    int i,ndist;

    G_gisinit (argv[0]);

    char source_prompt[] = "Select existing map from which to compute distance buffers";
    char target_prompt[] = "Enter name for new map to contain the distance results";
    char retry_prompt[] = "No distance zones specified. Do you want to try again? ";
    if(!(mapset = G_ask_cell_old (
     source_prompt, input)))
	exit(0);
    if (!G_ask_cell_any (
	target_prompt, output))
	    exit(0);
    while(1)
    {
	distances = getdists(&ndist, units);
	if (ndist > 0) break;
	if(!G_yes(retry_prompt, -1))
	    exit(0);
    }

    /* Build the command-line call. */
    const std::filesystem::path directory =
        std::filesystem::path(G_gisbase()) / GRASS_COMMAND_DIRECTORY;
    const std::string program = (directory / ("r.buffer" GRASS_EXECUTABLE_SUFFIX)).string();
    char *qualified = G_fully_qualified_name(input, mapset);
    std::vector<std::string> arguments{program, std::string("input=") + qualified,
        std::string("output=") + output, std::string("units=") + units};
    G_free(qualified);
    std::string zones = "distances=";
    for (i = 0; i < ndist; ++i) {
        if (i)
            zones += ',';
        char distance[64];
        snprintf(distance, sizeof(distance), "%f", distances[i]);
        G_trim_decimal(distance);
        zones += distance;
    }
    arguments.push_back(zones);
    if (run_command(program, arguments) != 0)
        G_fatal_error("Error running r.buffer");
    return 0;
}
