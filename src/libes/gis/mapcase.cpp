#include "gis.h"
/*
 * Map uppercase A-Z to lower case a-z
 *
 */
static int ascii_to_upper(char);
static int ascii_to_lower(char);


/*!
 * \brief convert string to lower case
 *
 * Upper case
 * letters in the string <b>s</b> are converted to their lower case equivalent.
 * Returns <b>s.</b>
 *
 *  \param s
 *  \return char * 
 */

char *
G_tolcase (char *string)
{
    char *p;

    for (p = string; *p; p++)
	*p = ascii_to_lower (*p);

    return (string);
}

static int ascii_to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
	c -= 'A' - 'a';
    return c;
}

/*
 * Map lowercase a-z to uppercase A-Z
 *
 */


/*!
 * \brief convert string to upper case
 *
 * Lower case letters in the string <b>s</b> are converted to their upper case equivalent.
 * Returns <b>s.</b>
 *
 *  \param s
 *  \return char * 
 */

char *
G_toucase (char *string)
{
    char *p;

    for (p = string; *p; p++)
	*p = ascii_to_upper (*p);

    return (string);
}

static int ascii_to_upper(char c)
{
    if (c >= 'a' && c <= 'z')
	c += 'A' - 'a';
    return c;
}
