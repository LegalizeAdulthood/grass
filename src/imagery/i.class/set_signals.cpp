#include "globals.h"
#include <signal.h>

#include "local_proto.h"

static void quit_on_signal(int)
{
    quit();
}

int set_signals (void)
{
/* set the ctrlz catch
	signal (SIGTSTP, ctrlz);
*/
	#ifdef SIGTSTP
	signal (SIGTSTP, SIG_IGN); /* ignore ctrl-Z */
#endif
/* set other signal catches */

	signalflag.interrupt = 0;
	signal (SIGINT, sigint);

	signal (SIGTERM, quit_on_signal);

	return 0;
}
