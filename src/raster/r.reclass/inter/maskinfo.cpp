#include <string.h>
#include "gis.h"
#include "r.reclass.h"

int maskinfo (void)
{
    struct Reclass reclass;
    char text[96];
    const char *label;
    static const char *mainlabel = "masking category(ies):";
    int next;
    int len;

    len = strlen (mainlabel);
    fprintf (stdout,"%-*s %s\n", len, "current mask:", G_mask_info());

    char mask[] = "MASK";
    if (G_get_reclass(mask, G_mapset(), &reclass) <= 0)
	    return 0;

    next = 0;
    label = mainlabel;
    do
    {
	next = reclass_text (text, &reclass, next);
	if (*label && *text == 0) strcpy (text, "none");
	fprintf (stdout,"%-*s %s\n", len, label, text);
	label = "";
    }
    while (next >= 0);
    G_free_reclass (&reclass);

    return 0;
}

int reclass_text (char *text, struct Reclass *reclass, int next)
{
    int i;
    int n;
    int first;

    *text = 0;

    n = reclass->num ;

    first = -1;
    for (i = next; i < n; i++)
    {
	if (reclass->table[i] && !G_is_c_null_value(&reclass->table[i]))
	{
	    if (first < 0)
		first = i;
	}
	else if (first >= 0)
	{
	    do_text (text, (long)(first+reclass->min),(long)(i-1+reclass->min));
	    first = -1;
	    if (strlen (text) > 60)
		return i;
	}
    }
    if (first >= 0)
	do_text (text, (long)(first+reclass->min), (long)(i-1+reclass->min));
    return -1;
}

int do_text (char *text, long first, long last)
{
    char work[40];

    if (*text)
	strcat (text, " ");

    if (first == last)
	sprintf (work, "%ld", first);
    else
	sprintf (work, "%ld-%ld", first, last);

    strcat (text, work);

    return 0;
}
