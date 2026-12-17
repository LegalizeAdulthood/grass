#include "gis.h"
#include "monitor_process.h"
#include <string>
#include <cstring>
#include <stdlib.h>

/* Changed for truecolor 24bit support by
 * Roberto Flor/ITC-Irst, Trento, Italy
 * August 1999
 *
 * added new parameter "nlev" to specify number of colors per color channel
 * example; nlev=8 means 8bit for each R, G, B equal to 24bit truecolor
*/

static int run(const char *helper, const char *name = nullptr,
               const char *flag = nullptr);

int main(int argc, char *argv[])
{
    int error;
    int oops;

	struct GModule *module;
    struct Option *start, *stop, *select, *unlock;
    struct Flag *list, *status, *print, *release, *no_auto_select;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"To establish and control use of a graphics display monitor.";

    start = G_define_option();
    start->key="start";
    start->type=TYPE_STRING;
    start->required=NO;
    start->description="Name of graphics monitor to start";

    stop = G_define_option();
    stop->key="stop";
    stop->type=TYPE_STRING;
    stop->required=NO;
    stop->description="Name of graphics monitor to stop";

    select = G_define_option();
    select->key="select";
    select->type=TYPE_STRING;
    select->required=NO;
    select->description="Name of graphics monitor to select";

    unlock = G_define_option();
    unlock->key="unlock";
    unlock->type=TYPE_STRING;
    unlock->required=NO;
    unlock->description="Name of graphics monitor to unlock";

    list = G_define_flag();
    list->key='l';
    list->description="List all monitors";

    status = G_define_flag();
    status->key='L';
    status->description="List all monitors (with current status)";

    print = G_define_flag();
    print->key='p';
    print->description="Print name of currently selected monitor";

    release = G_define_flag();
    release->key='r';
    release->description="Release currently selected monitor";

    no_auto_select = G_define_flag();
    no_auto_select->key='s';
    no_auto_select->description="Do not automatically select when starting";

    if (G_parser(argc,argv))
	exit(1);

    if (unlock->answer)
	run("release", unlock->answer, "-f");

    if (!select->answer && !no_auto_select->answer)
	select->answer = start->answer;

    G_read_env();
    const char *mon_name = G_getenv_optional("MONITOR");
    const std::string previousMonitor = mon_name ? mon_name : ""; /* remember old monitor name */

    error = 0;
    if (status->answer)
	error += run("status");
    else if (list->answer)
	error += run("list");
    if (release->answer)
	error += run("release");
    if (stop->answer)
	error += run("stop",stop->answer);
    if (start->answer)
    {
	error += run("start",start->answer);
        if(error) /* needed procedure failed */
	{
            if (!previousMonitor.empty())
	    {
		/* restore the previous environ. */
		G_setenv_in_memory("MONITOR", previousMonitor.c_str());
		/* write the name to the .gisrc file */
		G_write_env();
	    }
	}
    }
    if (select->answer)
    {
	oops = run("select", select->answer); /* couldn't select */
	if (oops && start->answer && std::strcmp(start->answer, select->answer) == 0) /* try once more */
	{
	    fprintf (stderr, "Problem selecting %s. Will try once more\n", select->answer);
	    oops = run("select", select->answer); /* couldn't select */
	}
        if(oops) /* needed procedure failed */
          {
            if (!previousMonitor.empty())
              {
		 /* restore the previous environ. */
                 G_setenv_in_memory("MONITOR", previousMonitor.c_str());
                 /* write the name to the .gisrc file */
                 G_write_env();
	       }
           }
	error += oops;
    }
    if (print->answer)
	error += run("which");
    exit(error ? 1 : 0);
}

static int run(const char *helper, const char *name, const char *flag)
{
    const std::string program = std::string(G_gisbase()) + "/etc/mon." + helper;
    return flag ? run_monitor_program(program.c_str(), flag, name)
                : run_monitor_program(program.c_str(), name);
}
