
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mapcalc.h"

/****************************************************************************/

int overflow_occurred;

volatile int floating_point_exception;
volatile int floating_point_exception_occurred;

/****************************************************************************/

#ifdef GRASS_MAPCALC_VOLUME
static const char help_text[] =
"r3.mapcalc - 3D raster map layer data calculator\n"
"\n"
"usage: r3.mapcalc '<map>=<expression>'\n"
"\n"
"New 3D raster map layers can contain expressions involving existing\n"
"3D raster maps, integer or floating point constants, and functions.\n";
#else
static const char help_text[] =
"r.mapcalc - Raster map layer data calculator\n"
"\n"
"usage: r.mapcalc '<map>=<expression>'\n"
"\n"
"r.mapcalc performs arithmetic on raster map layers.\n"
"\n"
"New raster map layers can be created which are arithmetic expressions\n"
"involving existing raster map layers, integer or floating point constants,\n"
"and functions.\n"
"\n"
"For more information use 'g.manual r.mapcalc'\n";
#endif

/****************************************************************************/

static expr_list *result;

/****************************************************************************/

static void
handle_fpe(int signal_number)
{
	(void)signal_number;
	floating_point_exception = 1;
	floating_point_exception_occurred = 1;
}

static void
pre_exec(void)
{
#if defined(HAVE_SIGACTION) && defined(SIGFPE)
	struct sigaction act;

	act.sa_handler = &handle_fpe;
	act.sa_flags = 0;
	sigemptyset(&act.sa_mask);

	sigaction(SIGFPE, &act, NULL);
#elif defined(SIGFPE)
	signal(SIGFPE, &handle_fpe);
#endif

	floating_point_exception_occurred = 0;
	overflow_occurred = 0;
}

static void
post_exec(void)
{
#if defined(HAVE_SIGACTION) && defined(SIGFPE)
	struct sigaction act;

	act.sa_handler = SIG_DFL;
	act.sa_flags = 0;
	sigemptyset(&act.sa_mask);

	sigaction(SIGFPE, &act, NULL);
#elif defined(SIGFPE)
	signal(SIGFPE, SIG_DFL);
#endif
}

/****************************************************************************/

static const char *
join(int argc, char **argv)
{
	int size = 0;
	char *buf;
	int i;

	for (i = 0; i < argc; i++)
		size += strlen(argv[i]) + 1;

	buf = static_cast<char *>(G_malloc(size));
	*buf = '\0';
	for (i = 0; i < argc; i++)
	{
		if (i)
			strcat(buf, " ");
		strcat(buf, argv[i]);
	}

	return buf;
}

/****************************************************************************/

int 
main(int argc, char **argv)
{
	int all_ok;

	G_gisinit(argv[0]);

	if (argc > 1 && strcmp(argv[1], "help") == 0)
	{
		fputs(help_text, stderr);
		return 0;
	}

#ifdef GRASS_MAPCALC_VOLUME
	setup_region();
#endif

	result = (argc >= 2)
		? parse_string(join(argc - 1, argv + 1))
		: parse_stream(stdin);

	if (!result)
		return 1;

	pre_exec();
	execute(result);
	post_exec();

	all_ok = 1;

	if (floating_point_exception_occurred)
	{
		fprintf(stderr, "NOTE: floating point error(s) occured in the calculation\n");
		all_ok = 0;
	}

	if (overflow_occurred)
	{
		fprintf(stderr, "NOTE: overflow occured in the calculation\n");
		all_ok = 0;
	}

	return all_ok ? 0 : 1;
}

/****************************************************************************/
