/*
* $Id$
*
*****************************************************************************
*
* MODULE:   	front.end
* AUTHOR(S):	Original author unknown - probably CERL
*   	    	Justin Hickey - Thailand - jhickey@hpcc.nectec.or.th
* PURPOSE:  	This program basically determines whether the user is trying
*   	    	to run a Grass command interactively or not. A Grass program
*   	    	can have two different versions; one for interactive use, and
*   	    	one for command line use. This program determines which version
*   	    	should be executed based on the presence of command line
*   	    	arguments. Thus, all Grass programs link to this program so
*   	    	that the proper version is executed.
* COPYRIGHT:    (C) 2000 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*   	    	License (>=v2). Read the file COPYING that comes with GRASS
*   	    	for details.
*
*****************************************************************************/

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "gis.h"
#include "gis_terminal.h"
#include "run_command.h"

int main(int argc, char **argv)
{
    G_no_gisinit();

    std::string name = std::filesystem::path(argv[0]).filename().string();
    const std::string suffix = GRASS_EXECUTABLE_SUFFIX;
    if (!suffix.empty() && name.size() > suffix.size() &&
        name.compare(name.size() - suffix.size(), suffix.size(), suffix) == 0)
        name.resize(name.size() - suffix.size());
    const std::filesystem::path binary = std::filesystem::path(G_gisbase()) / "etc/bin";
    const std::filesystem::path interactive = binary / "inter" / (name + suffix);
    std::filesystem::path command = binary / "cmd" / (name + suffix);
    if (!std::filesystem::is_regular_file(command))
        command = std::filesystem::path(G_gisbase()) / GRASS_FRONT_COMMAND_DIRECTORY / (name + suffix);

    /* Use the command version when an option or piped input was supplied. */
    const bool command_line = argc > 1 || !gis_isatty(0);
    const std::filesystem::path program =
        !command_line && std::filesystem::is_regular_file(interactive) ? interactive : command;
    if (!std::filesystem::is_regular_file(program))
    {
        if (std::filesystem::is_regular_file(interactive))
            G_fatal_error("Usage: %s (this command must be run interactively)", name.c_str());
        G_fatal_error("Program %s cannot be executed", name.c_str());
    }

    std::vector<std::string> arguments;
    arguments.reserve(argc);
    arguments.emplace_back(name);
    for (int index = 1; index < argc; index++)
        arguments.emplace_back(argv[index]);
    const int status = run_command(program.string(), arguments);
    if (status < 0)
        G_fatal_error("Cannot execute %s", program.string().c_str());

    return status;
}
