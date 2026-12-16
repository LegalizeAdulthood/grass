/*
**  Written by Dave Gerdes  6/89
**  US Army Construction Engineering Research Lab
**
**  modified for new command parser, dec 90 - dks
*/

#include <string>
#include <utility>
#include <vector>

#include "vector_interchange.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);

    char input[4096], output[4096];
    char input_prompt[] = "Vector file to prune";
    char output_prompt[] = "Resultant pruned file";
    const char *mapset = G_ask_vector_old(input_prompt, input);
    if (!mapset)
        return 0;
    const std::string source = std::string(input) + "@" + mapset;
    if (!G_ask_vector_new(output_prompt, output))
        return 0;

    puts("\nEnter the threshold in ground units or in inches at the map scale.");
    const bool inches = G_yes("Threshold value in inches? ", 0) != 0;

    std::string threshold;
    if (!interchange_reply("Enter threshold value: ", threshold))
        return 0;

    /* The staged command applies the threshold and writes the vector. */
    std::vector<std::string> arguments = {"input=" + source,
        std::string("output=") + output, "thresh=" + threshold};
    if (inches)
        arguments.push_back("-i");
    return run_vector_interchange("v.prune", std::move(arguments));
}
