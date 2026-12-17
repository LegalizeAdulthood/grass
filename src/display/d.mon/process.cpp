#include "monitor_process.h"
#include "config.h"

#include <cerrno>
#include <cstdio>
#include <string>
#ifdef USE_MONITOR_NAMED_PIPES
#include <process.h>
#include "process_argument.h"
#else
#include <unistd.h>
#include <sys/wait.h>
#endif

int run_monitor_program(const char *program, const char *first, const char *second)
{
#ifdef USE_MONITOR_NAMED_PIPES
    const std::string executable = std::string(program) + ".exe";
    const std::string program_argument = process_argument(executable.c_str());
    const std::string first_argument = first ? process_argument(first) : "";
    const std::string second_argument = second ? process_argument(second) : "";
    const char *arguments[] = {
        program_argument.c_str(), first ? first_argument.c_str() : nullptr,
        second ? second_argument.c_str() : nullptr, nullptr
    };
    const intptr_t status = _spawnv(_P_WAIT, executable.c_str(), arguments);
    return status >= 0 ? static_cast<int>(status) : 1;
#else
    std::string executable(program);
    std::string firstArgument(first ? first : "");
    std::string secondArgument(second ? second : "");
    char *arguments[] = {
        executable.data(), first ? firstArgument.data() : nullptr,
        second ? secondArgument.data() : nullptr, nullptr
    };

    const pid_t child = fork();
    if (child < 0)
    {
        std::perror("fork");
        return 1;
    }
    if (child == 0)
    {
        execvp(executable.c_str(), arguments);
        std::perror(executable.c_str());
        _exit(127);
    }
    int status = 0;
    pid_t waited;
    do
    {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);

    if (waited < 0)
    {
        std::perror("waitpid");
        return 1;
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
#endif
}
