#include "gis.h"
#include <gis/gis_terminal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
/**********************************************************
 * G_gets (buf)
 *    char *buf      buffer to receive data
 *
 *  does a gets() from stdin. exits upon EOF.
 *  if stdin is a tty (ie, not a pipe or redirected)
 *  then ctrl-z is detected
 *
 * returns
 *  1 read ok
 *  0 ctrl-z entered. calling routine should re-print a prompt
 *    and call G_gets() again
 *
 * note: This is very useful for allowing a program to 
 *       reprompt after the program is restarted after
 *       being stopped with a ctrl-Z.
 *
 * sample use:
 *   do {
 *      fprintf (stderr, "Enter some input:  ") ;
 *   } while ( ! G_gets(buff) )  ;
 *
 *   If the user suspends the process at this prompt G_gets will return
 *   "0" causing the reprompting.
 ***********************************************************/

#ifdef HAVE_TERMINAL_JOB_CONTROL
static volatile sig_atomic_t ctrlz = 0;
static void catch_ctrlz(int signal_number);
static void catch_int(int signal_number);
#endif

int G_gets(char *buf)
{
#ifdef HAVE_TERMINAL_JOB_CONTROL
    ctrlz = 0;
    const bool terminal = gis_isatty(0);
    void (*sigtstp)(int) = SIG_DFL;
    if (terminal)
    {
        sigtstp = signal(SIGTSTP, catch_ctrlz);
        if (sigtstp != SIG_DFL)
            signal(SIGTSTP, sigtstp);
    }
#endif

    char input[100];
    const char *line = fgets(input, sizeof input, stdin);

#ifdef HAVE_TERMINAL_JOB_CONTROL
    if (terminal)
        signal(SIGTSTP, sigtstp);
#endif

    if (line)
    {
        /* strip the EOL character */
        input[strcspn(input, "\n")] = '\0';
        /* buf could be any length. Any overflow will occur here. */
        strcpy(buf, input);
        return 1;
    }

#ifdef HAVE_TERMINAL_JOB_CONTROL
    if (ctrlz)
    {
        clearerr(stdin);
        return 0;
    }
#endif
    exit(1);
}

#ifdef HAVE_TERMINAL_JOB_CONTROL
static void catch_ctrlz(int n)
{
    /* having caught ctrlz - effect a ctrl-z using kill */
    ctrlz = 1;
    signal(n, SIG_DFL);
    kill(0, n);

    /* for berkley systems, ctrlz will not cause eof on read */
    void (*sigint)(int) = signal(SIGINT, catch_int);
    kill(getpid(), SIGINT);
    signal(SIGINT, sigint);
}

static void catch_int(int)
{
}
#endif
