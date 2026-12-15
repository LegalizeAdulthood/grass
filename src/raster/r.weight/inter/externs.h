#include <signal.h>

struct signalflag
{
    volatile sig_atomic_t interrupt;
};
extern struct signalflag signalflag;
