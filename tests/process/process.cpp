#include <csignal>
#include <string>
#include "config.h"
#include "gis.h"

#ifdef HAVE_FORK_EXECL_WAIT
#include <sys/wait.h>
#endif

namespace
{
volatile std::sig_atomic_t interrupted;

void mark_interrupted(int signum)
{
    interrupted = 1;
}
}

int main(int argc, char *argv[])
{
    if (argc != 2 && argc != 3)
        return 1;
    std::string command = std::string("\"") + argv[1] + "\"";
#ifdef HAVE_CRT_POPEN
    command = '"' + command + '"';
#endif
    if (argc == 3)
    {
        FILE *child = G_popen(command.c_str(), "r");
        if (!child)
            return 1;
        if (std::signal(SIGINT, mark_interrupted) == SIG_ERR)
            return 1;
        G_pclose(child);
        return std::raise(SIGINT) == 0 && interrupted ? 0 : 1;
    }

    const int status = G_system(command.data());
#ifdef HAVE_FORK_EXECL_WAIT
    return status >= 0 && WIFEXITED(status) && WEXITSTATUS(status) == 37 ? 0 : 1;
#else
    return status == 37 ? 0 : 1;
#endif
}
