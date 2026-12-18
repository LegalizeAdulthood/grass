#include <cstdlib>
#include <filesystem>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "globals.h"
#include "local_proto.h"

/*
 * run i.find in background to find all cell, vect files
 * in the target location.
 */
int
find_target_files (void)
{
    int pid, w, status;

    select_target_env();
    pid = G_fork();	/* use G_fork() to inhibit signals */
    if (pid < 0)
    {
	perror ("fork");
	exit(1);
    }

/*
 * parent waits for child. this wait will be short since child
 * simply forks and exits. The grandchild runs in background
 * and grandma continues
 */
    if (pid)
    {
	while ((w=wait(&status)) != pid && w != -1)
		;
    }
    else
    {
        const std::filesystem::path base(G_gisbase());
        std::filesystem::path command = base / "etc/bin/cmd/i.find";
        if (!std::filesystem::is_regular_file(command))
            command = base / "cmd/i.find";
	if (fork())
	    exit(0);	/* go into background */
	execl (command.c_str(), "i.find",
		G_location(), G_mapset(),
		"cell", cell_list,
		"dig", vect_list,
		(char *) 0);
	_exit(127);
    }
    select_current_env();

    return 0;
}
