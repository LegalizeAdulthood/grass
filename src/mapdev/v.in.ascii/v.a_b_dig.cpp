
/*  @(#)a_b_dig.c	2.1 6/26/87 */
/* v.a_b_dig.c renamed 12/90 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <filesystem>
#include <string>

#include "config.h"
#if defined(HAVE_SPAWNVP)
#include <process.h>
#elif defined(HAVE_UNISTD_H)
#include <sys/wait.h>
#include <unistd.h>
#endif
#include "gis.h"
#include "Vect.h"
#include "local_proto.h"

static char A_DIR[] = "dig_ascii";
static char attribute_element[] = "dig_att";


/*
#define DEBUG
*/

static int run_vector_support(const char *name)
{
    char command[] = "v.support";
    char flag[] = "-r";
    std::string argument = std::string("map=") + name;
    char *const args[] = {command, flag, argument.data(), nullptr};
#if defined(HAVE_SPAWNVP)
    return _spawnvp(_P_WAIT, command, args);
#elif defined(HAVE_UNISTD_H)
    const pid_t child = fork();
    if (child < 0)
        return -1;
    if (child == 0) {
        execvp(command, args);
        _exit(127);
    }
    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    return waited < 0 || !WIFEXITED(status) ? -1 : WEXITSTATUS(status);
#else
    return -1;
#endif
}

int 
main (int argc, char *argv[])
{
	FILE *ascii;
	struct dig_head d_head;
	struct GModule *module;
	struct Option *old, *output;
	struct Flag *support;
	char *mapset;
	char errmsg[200];

	struct Map_info Map = {};

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Converts ASCII vector map layers "
		"into binary vector map layers.";

/************************** Command Parser ************************************/
	old = G_define_option();
	old->key			= "input";
	old->type			=  TYPE_STRING;
	old->required		=  YES;
	old->multiple		=  NO;
	old->gisprompt  	= "old,dig_ascii,ascii vector";
	old->description	= "ascii file to be converted to binary vector file";

	output = G_define_option();
	output->key			= "output";
	output->type			=  TYPE_STRING;
	output->required		=  YES;
	output->multiple		=  NO;
	output->gisprompt  	= "new,dig,vector";
	output->description	= "name of resulting vector file";

	support = G_define_flag();
	support->key = 's';
	support->description = "Automatically run 'v.support -r' after import";

	if (G_parser (argc, argv))
		exit(-1);

    if (!*(old->answer)  || !*(output->answer))
    {
        fprintf (stderr, "%s: Command line error: missing input or output name.\n\n", argv[0]);
		G_usage();
        exit (-1);
    }
/*****************************************************************************/

	if ((mapset = G_find_file (A_DIR, old->answer, nullptr)) == NULL)
	{
		sprintf (errmsg, "Could not find ascii file <%s>\n", old->answer);
		G_fatal_error ("%s", errmsg);
	}
	if ( (ascii = G_fopen_old (A_DIR, old->answer, mapset) ) == NULL )
	{
		sprintf(errmsg, "Could not open ascii file <%s>\n", old->answer);
		G_fatal_error ("%s", errmsg);
	}

	/* if ( (binary = G_fopen_vector_new(new->answer) ) == NULL )*/

	if (0 > Vect_open_new (&Map, output->answer))
	{
		sprintf(errmsg, "Not able to open vector file <%s>\n", output->answer) ;
		G_fatal_error ("%s", errmsg);
	}


	if ( dig_read_head_ascii(ascii, &d_head) < 0)
	    G_fatal_error (" Can't read ascii file header");

	Vect_copy_head_data (&d_head, &Map.head);

	if (asc_to_bin(ascii, &Map) < 0)
	    G_fatal_error("Cannot read vector features from <%s>", old->answer);

	fclose(ascii) ;
	Vect_close (&Map);

	if (strcmp (mapset, G_mapset()) || strcmp (output->answer, old->answer))	/* ! same ? */
	{
	    char file1[300], file2[300];

	    G_make_mapset_element(attribute_element) ;

	    G_file_name (file1, attribute_element, old->answer, mapset);
	    std::error_code error;
	    if (std::filesystem::exists(file1, error))
	    {
		G_file_name (file2, attribute_element, output->answer, G_mapset());
		cp_file (file1, file2);
	    }

	    /*
	    sprintf (command, "cp %s %s 2>&1 > /dev/null", file1, file2);
	    system (command);
	    */
	}

	if (support->answer && run_vector_support(output->answer) != 0)
	    G_fatal_error("Cannot create vector support files for <%s>", output->answer);

	exit(0) ;
}



#ifdef DEBUG
#include <stdarg.h>
int debugf (const char *format, ...)
{
    va_list a;

    va_start(format,a);
    vfprintf (stderr, format, a);
    va_end(a);

    return 0;
}
#endif

int cp_file (char *from, char *to)
{
    FILE *in, *out;
    char buf[BUFSIZ];
    int red;
    int no_file = 0;

    if (NULL == (in = fopen (from, "r")))
    {
        no_file = 1;
    }
    if (NULL == (out = fopen (to, "w")))
    {
        if (!no_file)
            fclose (in);
        return (-1);
    }

    if (!no_file)
    {
        while (red = fread (buf, 1, BUFSIZ, in))
            fwrite (buf, 1, red, out);
        fclose (in);
    }
    fclose (out);

    return (0);
}
