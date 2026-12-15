#include "externs.h"
#include <signal.h>

struct signalflag signalflag;

static void catch_interrupt(int signal_number);

int set_signals (int on)
{
    static void (*sigint)(int signal_number) = SIG_DFL;
    static void (*sigtstp)(int signal_number) = SIG_DFL;


/* set the ctrlz ignore */
#ifdef SIGTSTP
    if (on)
	sigtstp = signal (SIGTSTP, SIG_IGN);
    else
	signal (SIGTSTP, sigtstp);
#endif

/* set other signal catches */

    signalflag.interrupt = 0;

    if (on)
	sigint = signal (SIGINT, catch_interrupt);
    else
	signal (SIGINT, sigint);

    return 0;
}

static void catch_interrupt(int n)
{
    signal (n,catch_interrupt);
    signalflag.interrupt = n;
}
