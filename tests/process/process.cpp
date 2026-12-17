#include <string>
#include "config.h"
#include "gis.h"

#ifdef HAVE_FORK_EXECL_WAIT
#include <sys/wait.h>
#endif

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;
    std::string command = std::string("\"") + argv[1] + "\"";
#ifdef HAVE_CRT_POPEN
    command = '"' + command + '"';
#endif
    const int status = G_system(command.data());
#ifdef HAVE_FORK_EXECL_WAIT
    return status >= 0 && WIFEXITED(status) && WEXITSTATUS(status) == 37 ? 0 : 1;
#else
    return status == 37 ? 0 : 1;
#endif
}
