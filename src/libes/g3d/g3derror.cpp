#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 *  This function ignores the error.
 *
 *  \param 
 *  \return void
 */

void
G3d_skipError (const char *msg)
{
}


/*!
 * \brief 
 *
 *  This function prints the
 * error message <em>msg</em> to <em>stderr</em> and returns.
 *
 *  \param 
 *  \return void
 */

void
G3d_printError (const char *msg)
{  
  fprintf (stderr, "ERROR: ");
  fputs(msg, stderr);
  fprintf (stderr, "\n");
}


/*!
 * \brief 
 *
 *  This function prints the
 * error message <em>msg</em> to <em>stderr</em>, flushes <em>stdout</em> 
 * and <em>stderr</em>, and terminates the program with a failure status.
 *
 *  \param 
 *  \return void
 */

void
G3d_fatalError (const char *msg)
{
  fprintf (stderr, "FATAL ERROR: ");
  fputs(msg, stderr);
  fprintf (stderr, "\n");

  fflush (stdout);
  fflush (stderr);

  exit (1);
}

void
G3d_error (const char *msg)
{
  if (g3d_error_fun)
    g3d_error_fun(msg);
}
