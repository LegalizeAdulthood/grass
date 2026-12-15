#include <paint/protocol.h>
#include "interface.h"
#include <stdio.h>

Pcolortable (red, grn, blu, table, n)
    unsigned char *red, *grn, *blu;
    unsigned char *table;
{
    int i;

    while (n > 0)
    {
	i = n;
	if (i > TABLE_SIZE)
	    i = TABLE_SIZE;
	P_opcode (COLORTABLE);
	P_sendi (i);
	P_internal_send (red, i);
	P_internal_send (grn, i);
	P_internal_send (blu, i);
	P_get (table, i);

	red += i;
	grn += i;
	blu += i;
	table += i;
	n -= i;
    }
}
