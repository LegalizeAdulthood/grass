#include "process.h"

#include <cerrno>
#include <cstdio>
#include <unistd.h>
#include <string>
#include <sys/wait.h>

int run_monitor_program(const char *program, const char *first, const char *second)
{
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
}
