#include "imagery.h"
#include <cstdlib>
#include <cstring>
#include "dted_records.h"
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "local_proto.h"
static int tape = -1;
static int profile_size;

int opentape (char *dev)
{
    tape = I_tape_open(dev);
    if (tape < 0)
    {
	perror (dev);
	exit(1);
    }

    return 0;
}

int readtape (char *buf, int n)
{
    int x;

    x = read_dted_record(tape, buf, n, profile_size);
    if (x >= 0) return x;

    perror ("error reading tape");
    exit(1);
}

int closetape (void)
{
    I_tape_close(tape);
    tape = -1;

    return 0;
}
