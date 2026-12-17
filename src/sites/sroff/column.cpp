#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "local_proto.h"

#define NCOLS 30

static int ncols = 0;
static int width[NCOLS];
static char column_separator[2] = {' ','\0'};

int setcols (char *buf)
{
	char *argv[NCOLS];
	int i;

	ncols = parse (buf, argv, NCOLS, " \t");
	for (i = 0; i < ncols; i++)
		width[i] = atoi (argv[i]);
	return 0;
}

int setcolsep (char *buf)
{
	column_separator[0] = buf[0];
	return 0;
}

int columns (char *buf)
{
	char field[300];
	std::string line;
	int i,n;
	int pad;
	char fill[2];

	for (i = 0; fgets(buf,1024,stdin); i++)
	{
		buf[strcspn(buf, "\r\n")] = '\0';
		if (strcmp(buf, ".end") == 0)
			break;
		if (i >= ncols)
			continue;
		if ((n = width[i]) <= 0)
			continue;
		if (n >= sizeof(field))
			n = sizeof(field) - 1;
		if (buf[0] == 0)
			buf[1] = 0;

		switch (buf[0])
		{
		case 'f':
		case 'F':
			if ((fill[0] = buf[1]) == 0)
				fill[0] = ' ';
			fill[1] = 0;
			field[0] = 0;
			for (pad = 0; pad < n; pad++)
				strcat (field, fill);
			break;
		case 'l':
		case 'L':
			sprintf (field, "%-*.*s", n, n, buf+1);
			break;
		case 'c':
		case 'C':
			if ((pad = (n - static_cast<int>(strlen(buf+1)))/2) > 0)
			{
				n -= pad;
				sprintf(field, "%*s%-*.*s",
					pad, " ", n, n, buf+1);
				break;
			}
			/*FALLTHROUGH*/
		default:
			sprintf(field,"%*.*s", n, n, buf+1);
			break;
		}
		if (i > 0)
			line += column_separator;
		line += field;
	}
	snprintf(buf, 1024, "%s", line.c_str());
	return 0;
}
