#include "config.h"
#include "gis.h"

#ifdef HAVE_TCGETATTR
#include <termios.h>
#endif

/*!
 * \brief return interrupt char
 *
 * This routine returns the
 * user's keyboard interrupt character. This is the character that generates the
 * SIGINT signal from the keyboard.
 *
 *  \param ~
 *  \return char
 */

char G_intr_char(void)
{
#ifdef HAVE_TCGETATTR
    struct termios settings;
    if (tcgetattr(fileno(stderr), &settings) == 0)
        return static_cast<char>(settings.c_cc[VINTR]);
#endif
    return '\003';
}
