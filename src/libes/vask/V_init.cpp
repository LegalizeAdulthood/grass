/***********************************************************************

NAME:		V_init()

FUNCTION:	Initialize curses and prepare screen

USAGE:		V_init()

PARAMETERS:

RETURNS:	nothing

ALGORITHM:	
		|	Ignore interrupt and quit signals
		|	Initialize curses
		|	set no echo and no new line capabilities of curses
		|       set raw mode for input

CALLS:		
		initscr ()      curses
		raw()           curses
		noecho()        curses
		nonl()          curses

***********************************************************************/
#include <stdlib.h>
#include "config.h"
#include "vask.h"

int V_init_screen(void)
{
#ifdef HAVE_CURSES_SETENV
    // Include host databases when ncurses was built in a package prefix.
    setenv("TERMINFO_DIRS",
           ":/etc/terminfo:/lib/terminfo:/usr/lib/terminfo:/usr/share/terminfo",
           0);
#endif
    return initscr() ? 0 : -1;
}

/*-----------------------------------------------------------------*/
/* Prepare to use Viewform library                                 */
int V_init(void)
{
    static int first = 1;

    if (getenv("TERM"))	/* this is a kludge - xterm has problems
			 * it shows what was on the screen after
			 * endwin is called in V_exit()
			 */
        system("clear");
    if (first)
    {
	if (V_init_screen() < 0)		/* initialize curses and tty */
	    return -1;
	first = 0;
    }

/* the order of these 3 calls is important for
 * Mips' braindead implementation of curses
 */
    noecho() ;
    nonl()   ;
    raw();

    clear()  ;
    refresh();
#ifdef HAVE_KEYPAD
    keypad(stdscr, 1);
#endif

    return(0) ;
}
