#include "dbmi.h"
#include "prototypes.h"
#include <dbmi/procs.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "config.h"

#ifdef HAVE_IO_H
#include <io.h>
#endif
#ifdef HAVE_SETMODE
#include <fcntl.h>
#endif

int
db_driver(int argc, char *argv [])
{
    int stat;
    int procnum;
    int i;
    int rfd, wfd;
    FILE *send, *recv;

#ifdef HAVE_UMASK
    umask(0);
#endif

    send = stdout;
    recv = stdin;

/* THIS CODE IS FOR DEBUGGING WITH CODECENTER */
/**********************************************/
    if (argc == 3)
    {
	rfd = wfd = -1;
	sscanf (argv[1], "%d", &rfd);
	sscanf (argv[2], "%d", &wfd);
#ifdef HAVE_IO_H
	send = _fdopen(wfd, "wb");
#else
	send = fdopen(wfd, "wb");
#endif
	if (send == NULL)
	{
	    db_syserror(argv[1]);
	    exit(1);
	}
#ifdef HAVE_IO_H
	recv = _fdopen(rfd, "rb");
#else
	recv = fdopen(rfd, "rb");
#endif
	if (recv == NULL)
	{
	    db_syserror(argv[2]);
	    exit(1);
	}
    }
/**********************************************/

#ifdef HAVE_SETMODE
    if (_setmode(_fileno(send), _O_BINARY) == -1 ||
        _setmode(_fileno(recv), _O_BINARY) == -1)
    {
        db_syserror("cannot open binary driver streams");
        exit(1);
    }
#endif

    db_clear_error();
    db_auto_print_errors(0);
    db_auto_print_protocol_errors(1);
    db_init_driver_state();

#ifndef USE_BUFFERED_IO
    setbuf (recv, NULL);
    setbuf (send, NULL);
#endif
    db_set_protocol_fds (send, recv);

    if(db_driver_init (argc, argv) == DB_OK)
	db_send_success();
    else
    {
	db_send_failure();
	exit(1);
    }


    stat = DB_OK;
    /* get the procedure number */
    while (db_recv_procnum (&procnum) == DB_OK)
    {
	db_clear_error();

    /* find this procedure */
	for (i = 0; procedure[i].routine; i++)
	    if (procedure[i].procnum == procnum)
		break;

     /* if found, call it */
	if (procedure[i].routine)
	{
	    if((stat = db_send_procedure_ok(procnum)) != DB_OK)
		break; /* while loop */
	    if((stat = (*procedure[i].routine)()) != DB_OK)
		break;
	}
	else if ((stat = db_send_procedure_not_implemented(procnum)) != DB_OK)
	    break;
    }

    db_driver_finish();

    exit (stat == DB_OK ? 0 : 1);
}
