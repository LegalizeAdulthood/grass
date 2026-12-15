#include <paint/protocol.h>
#include "interface.h"
#include <stdio.h>

int Pcolortable (
    unsigned char *red, unsigned char *grn, unsigned char *blu,
    unsigned char *table, int n)
{
    int i;

    while (n > 0)
    {
	i = n;
	if (i > TABLE_SIZE)
	    i = TABLE_SIZE;
	P_opcode (COLORTABLE);
	P_sendi (i);
	P_internal_send ((char *) red, i);
	P_internal_send ((char *) grn, i);
	P_internal_send ((char *) blu, i);
	P_get ((char *) table, i);

	red += i;
	grn += i;
	blu += i;
	table += i;
	n -= i;
    }

    return 0;
}
