#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "config.h"

#if defined(HAVE_IO_H)
#include <io.h>
#elif defined(HAVE_UNISTD_H)
#include <unistd.h>
#endif
#include "gis.h"

int main (int argc, char *argv[])
{
	struct GModule *module;
    struct Option *pid;
    int p;


    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Creates a temporary file and prints the file name.";

    pid = G_define_option();
    pid->key = "pid";
    pid->type = TYPE_INTEGER;
    pid->required = YES;
    pid->description = "Process id to use when naming the tempfile";

    G_disable_interactive();
    if (G_parser(argc,argv)) exit(1);

    if (sscanf (pid->answer, "%d", &p) != 1)
    {
	G_usage();
	exit(1);
    }
#if defined(HAVE_IO_H)
    _umask(0);
#elif defined(HAVE_UNISTD_H)
    umask(0);
#endif
    /* create tempfile so next run of this program will create a unique name */
    for (;;) {
        char *tempfile = G_internal_tempfile(p);
        FILE *file = fopen(tempfile, "wbx");
        if (file) {
            if (fclose(file) != 0)
                G_fatal_error("Cannot close temporary file <%s>", tempfile);
            fprintf(stdout, "%s\n", tempfile);
            G_free(tempfile);
            return 0;
        }
        if (errno != EEXIST)
            G_fatal_error("Cannot create temporary file <%s>", tempfile);
        G_free(tempfile);
    }
}
