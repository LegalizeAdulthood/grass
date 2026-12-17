#include <cstdio>
#include <string>
#include <unistd.h>
#include "gis.h"

int main()
{
    std::string monitor = "grass-socket-test-" + std::to_string(getpid());
    char *path = G_sock_get_fname(monitor.data());
    if (!path)
        return 1;

    const int listener = G_sock_bind(path);
    int sender = -1;
    int receiver = -1;
    bool received = false;
    if (listener >= 0 && G_sock_listen(listener, 1) == 0)
        sender = G_sock_connect(path);
    if (sender >= 0)
        receiver = G_sock_accept(listener);
    if (receiver >= 0)
    {
        const char value = 47;
        const bool sent = write(sender, &value, 1) == 1;
        close(sender);
        sender = -1;
        char actual = 0;
        received = sent && read(receiver, &actual, 1) == 1 && actual == value &&
            read(receiver, &actual, 1) == 0;
        close(receiver);
    }
    if (sender >= 0)
        close(sender);
    if (listener >= 0)
    {
        close(listener);
        unlink(path);
    }
    G_free(path);
    return received ? 0 : 1;
}
