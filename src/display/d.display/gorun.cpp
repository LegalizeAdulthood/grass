#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

#include "gis.h"
#include "lproto.h"
#include "run_command.h"
/*
fprintf(stderr,"Calling: %s\n", command) ;
*/

int gorun(const char *cmd, const char *args)
{
    const std::filesystem::path base(G_gisbase());
    const std::filesystem::path directories[] = {
        base / "cmd", base / "etc" / "bin" / "inter",
        base / "etc", base / "bin", base / "scripts"
    };
    std::filesystem::path executable;
    for (const std::filesystem::path &directory : directories) {
        const std::filesystem::path direct = directory / cmd;
        if (std::filesystem::is_regular_file(direct)) {
            executable = direct;
            break;
        }
        const std::filesystem::path native = directory / (std::string(cmd) + ".exe");
        if (std::filesystem::is_regular_file(native)) {
            executable = native;
            break;
        }
    }
    if (executable.empty()) {
        G_warning("%s not available", cmd);
        return -1;
    }

    std::vector<std::string> arguments{executable.string()};
    std::istringstream input(args);
    for (std::string value; input >> value;)
        arguments.push_back(value);
    if (executable.extension() == ".sh") {
        arguments.insert(arguments.begin(), "sh");
        return run_command("sh", arguments);
    }
    return run_command(executable.string(), arguments);
}
