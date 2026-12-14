#include "gis.h"


/*!
 * \brief delimiter
 *
 * position of delimiter
 *
 *  \param str
 *  \param delim
 *  \return char * 
 */

char *
G_index(char *str, int delim)
{
    const char delimiter = static_cast<char>(delim);
    while (*str && *str != delimiter)
	str++;
    if (delimiter == 0)
	return str;
    return (*str ? str : NULL);
}


/*!
 * \brief ???
 *
 * ???
 *
 *  \param str
 *  \param delim
 *  \return char * 
 */

char *
G_rindex(char *str, int delim)
{
    const char delimiter = static_cast<char>(delim);
    char *p;

    p = NULL;
    while (*str)
    {
	if (*str == delimiter)
	    p = str;
	str ++;
    }
    if (delimiter == 0)
	return str;
    return (p);
}
