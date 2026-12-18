#ifndef GRASS_GENERAL_RUN_COMMAND_H
#define GRASS_GENERAL_RUN_COMMAND_H

#include <cerrno>
#include <cstdio>
#include <string>
#include <vector>

#ifdef GRASS_COMMAND_DIRECTORY
#include <filesystem>

inline std::string grass_command_path(const char *base, const char *name)
{
    const std::filesystem::path root(base);
    const std::string file = std::string(name) + GRASS_EXECUTABLE_SUFFIX;
    const std::filesystem::path installed = root / "etc/bin/cmd" / file;
    if (std::filesystem::is_regular_file(installed))
        return installed.string();
    return (root / GRASS_COMMAND_DIRECTORY / file).string();
}
#endif

#ifdef HAVE_FORK_EXEC_WAIT
#include <sys/wait.h>
#include <unistd.h>
#elif defined(HAVE_SPAWNVP)
#include <process.h>
#ifdef HAVE_SPAWNVP_STDOUT
#include <io.h>
#endif
#include "process_argument.h"
#endif

inline int run_command(const std::string &program,
                              std::vector<std::string> arguments, FILE *child_stdout = nullptr)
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
#ifdef HAVE_DUP2
        if (child_stdout && dup2(fileno(child_stdout), STDOUT_FILENO) < 0)
            _exit(126);
#else
        if (child_stdout)
            _exit(126);
#endif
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
    if (!child_stdout)
        return static_cast<int>(_spawnvp(_P_WAIT, program.c_str(), argv.data()));

#ifdef HAVE_SPAWNVP_STDOUT
    if (fflush(stdout) != 0)
        return -1;

    const int descriptor = _fileno(stdout);
    const int saved = _dup(descriptor);
    if (saved < 0)
        return -1;
    if (_dup2(_fileno(child_stdout), descriptor) < 0) {
        _close(saved);
        return -1;
    }

    const int status = static_cast<int>(_spawnvp(_P_WAIT, program.c_str(), argv.data()));
    const int restored = _dup2(saved, descriptor);
    _close(saved);
    return restored == 0 ? status : -1;
#else
    return -1;
#endif
#else
    return -1;
#endif
}

#endif
