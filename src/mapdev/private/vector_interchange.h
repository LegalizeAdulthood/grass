#pragma once

#include <cstdio>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

#include "gis.h"
#include "run_command.h"

inline int run_vector_interchange(const char *command, std::vector<std::string> args,
                                  FILE *child_stdout = nullptr)
{
    namespace fs = std::filesystem;
    const fs::path base(G_gisbase());
    const std::string name = std::string(command) + GRASS_EXECUTABLE_SUFFIX;
    const fs::path directories[] = {"etc/bin/cmd", GRASS_COMMAND_BUILD_DIRECTORY, "bin"};
    std::error_code error;
    for (const fs::path &directory : directories) {
        const fs::path path = base / directory / name;
        if (fs::is_regular_file(path, error)) {
            const std::string program = path.string();
            args.insert(args.begin(), program);
            return run_command(program, std::move(args), child_stdout);
        }
    }
    fprintf(stderr, "%s: could not locate staged command %s\n", G_program_name(), command);
    return 1;
}

inline bool interchange_reply(const char *prompt, std::string &answer)
{
    char line[4096];
    fputs(prompt, stdout);
    fflush(stdout);
    if (!fgets(line, sizeof(line), stdin))
        return false;

    answer = line;
    while (!answer.empty() && (answer.back() == '\n' || answer.back() == '\r'))
        answer.pop_back();
    return !answer.empty();
}
