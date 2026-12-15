#include <paint/protocol.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "interface.h"

static int rfd;
static int wfd;
static pid_t xchild;
static char *xpgm ;
static unsigned char xbuf[512];
static int xcount ;

int P_closedev (void)
{
    int status;
    pid_t pid;

    P_flushdev();
    close (rfd);
    close (wfd);	/* child will read EOF */
    do {
        pid = waitpid(xchild, &status, 0);
    } while (pid < 0 && errno == EINTR);
    free(xpgm);
    xpgm = NULL;
    return (pid > 0 ? 1 : 0);
}

int P_errordev (const char *err)
{
    fprintf (stderr, "ERROR %s ", err);
    if (xpgm != NULL)
	fprintf (stderr, "%s ", xpgm);
    fprintf (stderr, "driver\n");
    exit(1);
}

int P_flushdev (void)
{
    int sent = 0;
    while (sent < xcount) {
        const ssize_t count = write(wfd, xbuf + sent, xcount - sent);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            P_errordev("error writing to");
        sent += static_cast<int>(count);
    }
    xcount = 0;

    return 0;
}

/*************************************************
 * P_opendev (pgm, argv, painter)
 *	start up a child process and open a two way pipe to/from child
 *	child will read/write stdin/stdout
 * note: can not tell if the exec of pgm succeeded.
 *       the first writedev should fail in this case
 *************************************************/


#define READ  0
#define WRITE 1

int P_opendev (char *pgm, char *argv[], char *name)
{
    int p1[2], p2[2];
    pid_t pid;

/* save the program name */
    xpgm = static_cast<char *>(malloc(strlen(name) + 1));
    if (xpgm != NULL)
	strcpy (xpgm, name);

/* open the pipes */
    if ((pipe(p1) < 0 ) || (pipe(p2) < 0 )) 
	P_errordev ("can't open any pipes to");

/* create a child */
    if ((pid = fork()) < 0) 
	P_errordev ("can't create fork to");

    if (pid > 0) 	/* parent */
    {
	close(p1[READ]);
	close(p2[WRITE]);

	rfd = p2[READ];
	wfd = p1[WRITE];
	xchild = pid;
	xcount = 0;
    } 
    else 	/* child process */
    {
	close(p1[WRITE]);
	close(p2[READ]);

	if (dup2(p1[READ], STDIN_FILENO) < 0 || dup2(p2[WRITE], STDOUT_FILENO) < 0) {
	    perror("P_opendev: dup2");
	    _exit(127);
	}
	if (p1[READ] != STDIN_FILENO)
	    close(p1[READ]);
	if (p2[WRITE] != STDOUT_FILENO)
	    close(p2[WRITE]);

	execvp(pgm, argv);
    /* if we get here, the exec failed */
	fprintf (stderr,"can't execute ");
	perror (pgm);
	_exit(127);
    }

    return 0;
}

int P_readdev (void *vbuf, int n)
{
    char *buf = static_cast<char *>(vbuf);

    P_flushdev ();
    while (n > 0)
    {
	const ssize_t i = read(rfd, buf, n);
	if (i < 0 && errno == EINTR)
	    continue;
	if (i <= 0)
	    P_errordev ("can't read from");
	buf += i;
	n -= static_cast<int>(i);
    }

    return 0;
}

int P_writedev (const void *vbuf, int n)
{
    int count;
    int nleft;
    unsigned char *b;
    int i ;
    const unsigned char *buf = static_cast<const unsigned char *>(vbuf);

    for (nleft = n; nleft > 0; nleft -= count)
    {

/* first flush the buffer if full */
	if (xcount >= sizeof (xbuf))
	    P_flushdev ();

/* copy as much user data as will fit into device buf */
	count = sizeof (xbuf)  - xcount ;
	if(count > nleft)
	    count = nleft;
	b = &xbuf[xcount] ;
	for (i = 0; i < count; i++)
	    *b++ = *buf++;
	xcount += count;
    }

    return 0;
}
