#include <paint/protocol.h>
static int ascii_int = 0 ;
static int ascii_float = 0 ;

P_opcode (c)
{
    unsigned char opcode;

    opcode = c;

    P_writedev (&opcode, 1);
}

P_get (buf, n)
    char *buf;
{
    P_readdev (buf, n);
}

P_gets (buf)
    char *buf;
{
    do
	P_readdev (buf, 1) ;
    while (*buf++);
}

P_geti ()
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

double
P_getf ()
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

P_internal_send (buf, n)
    char *buf;
{
    P_writedev (buf, n);
}

P_sendi (i)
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
}

P_sendf (f)
    double f;
{
    if (ascii_float)
    {
	char buf[100];
	sprintf (buf, "%lf", f);
	P_sends (buf) ;
    }
    else
    {
	double ff;
	ff = f;
	P_writedev (&ff, sizeof ff);
    }
}

P_sends (buf)
    char *buf;
{
    while (*buf >= 040 && *buf < 0177)
	P_writedev (buf++, 1);
    P_writedev ("",1);
}

P_transparent (t)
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
}
