#include <paint/protocol.h>
#include <stdio.h>
#include "interface.h"
static int ascii_int = 0 ;
static int ascii_float = 0 ;

int P_opcode (int c)
{
    unsigned char opcode;

    opcode = c;

    P_writedev (&opcode, 1);

    return 0;
}

int P_get (char *buf, int n)
{
    P_readdev (buf, n);

    return 0;
}

int P_gets (char *buf)
{
    do
	P_readdev (buf, 1) ;
    while (*buf++);

    return 0;
}

int P_geti (void)
{
    int i;

    if (ascii_int)
    {
	char buf[100];

	P_gets (buf);
	sscanf (buf, "%d", &i);
    }
    else
	P_readdev (&i, sizeof i);

    return i;
}

double P_getf (void)
{
    double f;

    if (ascii_float)
    {
	char buf[100];

	P_gets (buf);
	sscanf (buf, "%lf", &f);
    }
    else
	P_readdev (&f, sizeof f);
    return f;
}

int P_internal_send (const void *buf, int n)
{
    P_writedev (buf, n);

    return 0;
}

int P_sendi (int i)
{
    if (ascii_int)
    {
	char buf[100];
	sprintf (buf, "%d", i);
	P_sends (buf) ;
    }
    else
    {
	int ii;
	ii = i;
	P_writedev (&ii, sizeof ii );
    }

    return 0;
}

int P_sendf (double f)
{
    if (ascii_float)
    {
	char buf[100];
	sprintf (buf, "%f", f);
	P_sends (buf) ;
    }
    else
    {
	double ff;
	ff = f;
	P_writedev (&ff, sizeof ff);
    }

    return 0;
}

int P_sends (char *buf)
{
    while (*buf >= 040 && *buf < 0177)
	P_writedev (buf++, 1);
    P_writedev ("",1);

    return 0;
}

int P_transparent (int t)
{
    ascii_float = ascii_int = 0;
    switch (t)
    {
    case 'f':
    case 'F':
	ascii_float = 1;
	break;
    case 'i':
    case 'I':
	ascii_int = 1;
	break;
    case 'a':
    case 'A':
	ascii_float = 1;
	ascii_int = 1;
	break;
    }

    return 0;
}
