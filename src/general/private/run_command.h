#ifndef GRASS_GENERAL_RUN_COMMAND_H
#define GRASS_GENERAL_RUN_COMMAND_H

#include <cerrno>
#include <string>
#include <vector>

#ifdef HAVE_FORK_EXEC_WAIT
#include <sys/wait.h>
#include <unistd.h>
#elif defined(HAVE_SPAWNVP)
#include <process.h>
#include "process_argument.h"
#endif

inline int run_command(const std::string &program,
                              std::vector<std::string> arguments)
{
#ifdef HAVE_FORK_EXEC_WAIT
    std::vector<char *> argv;
    for (std::string &argument : arguments)
        argv.push_back(argument.data());
    argv.push_back(nullptr);
    const pid_t child = fork();
    if (child < 0)
        return -1;
    if (child == 0) {
        execvp(program.c_str(), argv.data());
        _exit(127);
    }
    int status;
    while (waitpid(child, &status, 0) < 0)
        if (errno != EINTR)
            return -1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
#elif defined(HAVE_SPAWNVP)
    for (std::string &argument : arguments)
        argument = process_argument(argument.c_str());
    std::vector<const char *> argv;
    for (const std::string &argument : arguments)
        argv.push_back(argument.c_str());
    argv.push_back(nullptr);
    return static_cast<int>(_spawnvp(_P_WAIT, program.c_str(), argv.data()));
#else
    return -1;
#endif
}

#endif
