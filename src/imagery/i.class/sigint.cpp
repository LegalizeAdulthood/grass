#include <signal.h>
#include "globals.h"
#include "local_proto.h"

void sigint (int n)
{
	signal (n,sigint);
	signalflag.interrupt = n;
}
