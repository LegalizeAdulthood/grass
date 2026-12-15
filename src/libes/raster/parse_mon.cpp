/* parse_mon - parse monitorcap entry */

#include <stdio.h>
#include <cctype>
#include <chrono>
#include <string>
#include <thread>
#include <stdlib.h>
#include <string.h>
#include "monitors.h"
#include "raster.h"
#include "glocale.h"

static FILE *monitors = NULL;
static struct MON_CAP cap;

static int build_path(char *line, const char *gisbase, size_t size);
static char *substr(const char *string, char *buffer);
static int read_line(FILE *file, char *line, int size);

static bool has_drive_prefix(const char *path)
{
    return std::isalpha(static_cast<unsigned char>(path[0])) && path[1] == ':' &&
           (path[2] == '/' || path[2] == '\\');
}

struct MON_CAP *R_parse_monitorcap(int field, char *key)
{
	int  rewound;
	char line[1024];
	char *p;
	std::string file;
	const char *gisbase;

    if (field == MON_CLOSE)
    {
        if (monitors)
            fclose(monitors);
        monitors = nullptr;
        return nullptr;
    }
    gisbase = getenv("GISBASE");
	if (gisbase == NULL)
	{
		fprintf (stderr, _("ERROR: GISBASE not set\n"));
		std::this_thread::sleep_for(std::chrono::seconds(2));
		exit(1);
	}
	rewound = 0;
	if (!(field == MON_NEXT || field == MON_NAME ||
	    field == MON_PATH || field == MON_LINK))
		return(NULL);
	if (monitors == NULL)
	{
		file = std::string(gisbase) + "/etc/monitorcap";
		if ((monitors = fopen(file.c_str(), "r")) == NULL)
		{
			perror(file.c_str());
			std::this_thread::sleep_for(std::chrono::seconds(2));
			exit(1);
		}
	}
	while (-1)
	{
		if (read_line(monitors,line,sizeof line))
		{
			if (field == MON_NEXT)
				return(NULL);
			rewind(monitors);
			if (read_line(monitors,line,sizeof line) || rewound)
				return(NULL);
			rewound = -1;
		}
        if (build_path(line, gisbase, sizeof(line)) < 0)
            continue;
		cap.path = cap.comment = cap.link = cap.tty = cap.where = NULL;
		if ((cap.name = static_cast<char *>(malloc(strlen(line) + 1))) == NULL)
			return(NULL);
		strcpy(cap.name,line);
		if ((p = substr(":",cap.name)) != NULL)
		{
			*p++ = '\0';
			cap.path = p;
			if ((p = substr(":", has_drive_prefix(p) ? p + 2 : p)) != NULL)
			{
				*p++ = '\0';
				cap.comment = p;
				if ((p = substr(":",p)) != NULL)
				{
					*p++ = '\0';
					cap.link = p;
					if ((p = substr(":",p)) != NULL)
					{
						*p++ = '\0';
						cap.tty = p;
						if ((p = substr(":",p)) != NULL)
						{
							*p++ = 0;
							cap.where = p;
							if ((p = substr("\n",p)) != NULL)
								*p = '\0';
						}
					}
				}
			}
		}
		if( cap.path==NULL || cap.link==NULL || cap.where==NULL|| cap.tty == NULL || cap.comment==NULL)
		   free(cap.name);
                else
		{
  		   if (field == MON_NEXT || (field == MON_NAME && !strcmp(key,cap.name))
		       || (field == MON_PATH && !strcmp(key, cap.path))
		       || (field == MON_LINK && !strcmp(key,cap.link)))
		   	return(&cap);
		   else
		   	free(cap.name);
                }
	}
}

/* read_line - read a line, possibly continued with a "\" into a buffer */

static int read_line(
FILE *file,				/* file from which to read */
char *line,				/* buffer in which to put it */
int size)				/* size of buffer */
{
	int length, full_line, eof, done;
	int c, last_c;

	*line ='\0';
	for (length = full_line = eof = 0; !full_line && !eof; )
	{					/*   one entire line at a time */
		while(1)
		{
			eof = (fgets(line + length,size - length - 1,file) == NULL);
			if (eof)
				break ;
			if (*(line+length) != '#')
				break ;
		}
		length = strlen(line) - 1;
		if (length >= 0 && line[length] == '\n')
		{
			if (length > 0 && line[length - 1] == '\\')
				--length;
			else
				full_line = -1;
		}
		else
		{
			if (length != -1)
			{
				fprintf(stderr,"error:  input line too long\n");
				full_line = -1;
				last_c = c = ' ';
				for (done = 0; !done; )
				{
					if((c = getc(file)) != EOF)
					{
						if (c == '\n' && last_c != '\\')
							done = -1;
						else
							last_c = c;
					}
					else
						eof = done = -1;
				}
			}
		}
	}
	return(eof);
}

/* substr - find substring in a string.  returns pointer to start of */
/* substring or NULL if not found */

static char *substr(const char *string, char *buffer)
{
	int start, i, found;
	char c;

	start = i = found = 0;
	while ((c = *(buffer + start + i)) != '\0' && !found)
	{
		if (c == *(string + i))
		{
			if (*(string + ++i) == '\0')
				found = -1;
		}
		else
		{
			start++;
			i = 0;
		}
	}
	if (found)
		return(buffer + start);
	else
		return(NULL);
}

static int build_path(char *line, const char *gisbase, size_t size)
{
    /* second field is monitor program
     * prepend gisbase to relative program paths
     */
    const char *separator = substr(":", line);
    if (!separator)
        return 1;
    if (separator[1] == '/' || separator[1] == '\\' || has_drive_prefix(separator + 1))
        return 1;    /* already a full path name */

    /* copy up to first : */
    std::string absolute(line, static_cast<size_t>(separator - line + 1));

    /* prepend gisbase */
    absolute += gisbase;
    absolute += '/';

    /* copy rest of line */
    absolute += separator + 1;

    /* now put it all back into the original line */
    if (absolute.size() >= size)
        return -1;
    memcpy(line, absolute.c_str(), absolute.size() + 1);
    return 0;
}
