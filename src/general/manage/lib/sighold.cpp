#include "signal.h"

int
hold_signals (int hold)
{

    void (*sig)(int signum) = hold ? SIG_IGN : SIG_DFL;

    signal (SIGINT, sig);
#ifdef SIGQUIT
    signal (SIGQUIT, sig);
#endif
#ifdef SIGTSTP
    signal (SIGTSTP, sig);
#endif

    return 0;
}
