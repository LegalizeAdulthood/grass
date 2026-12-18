#include "session.h"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <stdexcept>
#include <system_error>

#include <sys/wait.h>
#include <unistd.h>

namespace {

volatile std::sig_atomic_t interrupted = 0;

void note_interrupt(int signal)
{
    interrupted = signal;
}

void handle_signal(int signal, void (*handler)(int))
{
    struct sigaction action{};
    action.sa_handler = handler;
    sigemptyset(&action.sa_mask);
    if (sigaction(signal, &action, nullptr) != 0)
        throw std::system_error(errno, std::generic_category(), "sigaction");
}

} // namespace

std::filesystem::path session_base()
{
    const char *base = std::getenv("GISBASE");
    return base ? base : "";
}

std::filesystem::path create_session_directory()
{
    std::string pattern = (std::filesystem::temp_directory_path() / "grass-XXXXXX").string();
    if (!mkdtemp(pattern.data()))
        throw std::system_error(errno, std::generic_category(), "mkdtemp");
    return pattern;
}

void session_setenv(const char *name, const std::string &value)
{
    if (setenv(name, value.c_str(), 1) != 0)
        throw std::system_error(errno, std::generic_category(), name);
}

std::string session_pid()
{
    return std::to_string(getpid());
}

std::string session_shell()
{
    const char *shell = std::getenv("SHELL");
    return shell && *shell ? shell : "/bin/sh";
}

char session_path_separator()
{
    return ':';
}

int session_run(const std::vector<std::string> &arguments, bool interactive)
{
    std::vector<char *> argv;
    for (const std::string &argument : arguments)
        argv.push_back(const_cast<char *>(argument.c_str()));
    argv.push_back(nullptr);

    handle_signal(SIGHUP, note_interrupt);
    handle_signal(SIGTERM, note_interrupt);
    handle_signal(SIGINT, interactive ? SIG_IGN : note_interrupt);
    const pid_t child = fork();
    if (child < 0)
        throw std::system_error(errno, std::generic_category(), "fork");
    if (child == 0) {
        if (!interactive && setpgid(0, 0) < 0)
            _exit(126);
        signal(SIGINT, SIG_DFL);
        signal(SIGTERM, SIG_DFL);
        signal(SIGHUP, SIG_DFL);
        execvp(argv[0], argv.data());
        _exit(errno == ENOENT ? 127 : 126);
    }

    if (!interactive)
        setpgid(child, child);
    const pid_t group = interactive ? child : -child;
    int status = 0;
    for (;;) {
        if (interrupted)
            kill(group, interrupted);
        if (waitpid(child, &status, 0) == child)
            break;
        if (errno != EINTR)
            throw std::system_error(errno, std::generic_category(), "waitpid");
    }

    // The batch child can leave descendants in its process group.
    if (!interactive)
        kill(group, SIGTERM);
    if (interrupted)
        return 128 + interrupted;
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}
