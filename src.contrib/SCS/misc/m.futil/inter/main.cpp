/* nice menus for futil commands */

#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include <filesystem>
#include <string>
#include "run_command.h"
#include "gis.h"

static int run(const char *program);

int
main (int argc, char *argv[])
{
    char choice[100];

    G_gisinit(argv[0]);
    while (1)
    {
	G_clear_screen();
	fprintf (stderr, "                    FUTIL MENU\n");
	fprintf (stderr, "\n\n");
	fprintf (stderr, "     1 - merge two ascii files\n");
	fprintf (stderr, "     2 - re-arrange the column order of an ascii file\n");
	fprintf (stderr, "     3 - Divide a single record ascii file into multiple records\n");
	fprintf (stderr, "\n");
	fprintf (stderr, "RETURN - quit\n");
	fprintf (stderr, "\n> ");

	if (!G_getl(choice, sizeof(choice), stdin))
	    return 0;
	G_strip (choice);

	if (*choice == 0)
	    exit (0);
	else if (strcmp (choice, "1") == 0)
	    run("merge");
	else if (strcmp (choice, "2") == 0)
	    run("rearng");
	else if (strcmp (choice, "3") == 0)
	    run("rewrite");

    }
}

static int run(const char *program)
{
    const std::string command = (std::filesystem::path(G_gisbase()) / "etc" /
        (std::string(program) + GRASS_EXECUTABLE_SUFFIX)).string();
    const int status = run_command(command, {command});
    if (status != 0)
        G_warning("File utility <%s> returned %d", program, status);
    return status;
}
