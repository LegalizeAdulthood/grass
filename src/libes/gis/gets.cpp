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

int gis_read_prompt(char *buffer, int capacity)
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

    const char *line = fgets(buffer, capacity, stdin);

#ifdef HAVE_TERMINAL_JOB_CONTROL
    if (terminal)
        signal(SIGTSTP, sigtstp);
#endif

    if (line)
    {
        /* strip the EOL character */
        buffer[strcspn(buffer, "\n")] = '\0';
        return 1;
    }

#ifdef HAVE_TERMINAL_JOB_CONTROL
    if (ctrlz)
    {
        clearerr(stdin);
        return 0;
    }
#endif
    return -1;
}

int G_gets(char *buf)
{
    char input[100];
    const int result = gis_read_prompt(input, sizeof input);
    if (result < 0)
        exit(1);
    /* buf could be any length. Any overflow will occur here. */
    if (result)
        strcpy(buf, input);
    return result;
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
