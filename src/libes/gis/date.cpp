/*
 **********************************************************************
 *
 *   char *
 *   G_date ()
 *
 *   returns pointer to a string containing the current date and time
 *
 **********************************************************************/

#include <ctime>
#include "gis.h"


/*!
 * \brief current date and time
 *
 * Returns a pointer to a string
 * which is the current date and time. The format is the same as that produced by
 * the UNIX <i>date</i> command.
 *
 *  \param ~
 *  \return char *
 */

char *G_date(void)
{
    const time_t clock = time(nullptr);
    struct tm *local = localtime(&clock);
    char *date = local ? asctime(local) : nullptr;
    if (!date)
    {
        static char empty[] = "";
        return empty;
    }

    for (char *end = date; *end; ++end)
        if (*end == '\n')
            *end = '\0';

    return date;
}
