/*
 *   d.frame [-cps] [frame=name] [at=bottom,top,left,right]
 *
 *   -c create a new frame
 *   -s select a frame
 *   -p print name of the the current frame
 *
 *   frame=name   create/choose with this name
 *   at=...       create frame here (implies -c)
 *       top, bottom, left, and right are % coordinates of window;
 *       0,0 is lower left; 100,100 is upper right
 */

#include "gis.h"
#include "display.h"
#include "D.h"
#include <string.h>
#include <stdlib.h>
#include "raster.h"
#include <errno.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string>


static int check_at(const char *text);

static void run_helper(const char *name, const char *frame, const char *position)
{
    std::string program = std::string(G_gisbase()) + "/etc/" + name;
    std::string frame_option;
    std::string at_option;
    char *args[4];
    int count = 0;
    args[count++] = program.data();
    if (frame) {
        frame_option = std::string("frame=") + frame;
        args[count++] = frame_option.data();
    }
    if (position) {
        at_option = std::string("at=") + position;
        args[count++] = at_option.data();
    }
    args[count] = NULL;

    const pid_t process = fork();
    if (process == -1)
        G_fatal_error("Cannot run %s: %s", name, strerror(errno));
    if (process == 0) {
        execv(program.c_str(), args);
        fprintf(stderr, "Cannot run %s: %s\n", name, strerror(errno));
        _exit(EXIT_FAILURE);
    }

    int status;
    pid_t waited;
    do {
        waited = waitpid(process, &status, 0);
    } while (waited == -1 && errno == EINTR);
    if (waited == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
        exit(EXIT_FAILURE);
}

int
main (int argc, char *argv[])
{
    char buf[1024];
    int create, select, print, debug, list;
	struct GModule *module;
    struct
    {
	struct Option *frame, *at;
    } parm;
    struct
    {
	struct Flag *debug;
	struct Flag *list;
	struct Flag *select;
	struct Flag *print;
	struct Flag *create;
	struct Flag *erase;
    } flag;

    G_gisinit(argv[0]);

	module = G_define_module();
	static char module_description[] = "Manages display frames on the user's graphics monitor.";
	module->description = module_description;

    flag.create = G_define_flag();
    flag.create->key = 'c';
    static char create_description[] = "Create a new frame";
    flag.create->description = create_description;

    flag.erase = G_define_flag();
    flag.erase->key = 'e';
    static char erase_description[] = "Remove all frames and erase the screen";
    flag.erase->description = erase_description;

    flag.print = G_define_flag();
    flag.print->key = 'p';
    static char print_description[] = "Print name of current frame";
    flag.print->description = print_description;

    flag.select = G_define_flag();
    flag.select->key = 's';
    static char select_description[] = "Select a frame";
    flag.select->description = select_description;

    flag.list = G_define_flag();
    flag.list->key = 'l';
    static char list_description[] = "List map names displayed in GRASS monitor";
    flag.list->description = list_description;

    flag.debug = G_define_flag();
    flag.debug->key = 'D';
    static char debug_description[] = "Debugging output";
    flag.debug->description = debug_description;

    parm.frame = G_define_option();
    static char frame_key[] = "frame";
    parm.frame->key = frame_key;
    parm.frame->type = TYPE_STRING;
    parm.frame->required = NO;
    parm.frame->multiple = NO;
    static char frame_description[] = "Frame to be created/selected";
    parm.frame->description = frame_description;

    parm.at = G_define_option();
    static char at_key[] = "at";
    parm.at->key = at_key;
    static char at_key_desc[] = "bottom,top,left,right";
    parm.at->key_desc = at_key_desc;
    parm.at->type = TYPE_DOUBLE;
    parm.at->required = NO;
    parm.at->multiple = NO;
    static char at_description[] = "Where to place the frame (implies -c), values in percent";
    parm.at->description = at_description;
    parm.at->checker = check_at;

    if (G_parser(argc,argv))
	exit(1);

    if (R_open_driver() != 0)
	    G_fatal_error ("No graphics device selected");

    create = flag.create->answer;
    print  = flag.print->answer;
    select = flag.select->answer;
    debug  = flag.debug->answer;
    list   = flag.list->answer;

    if (parm.at->answer)
    {
	create = 1;
    }
    if (flag.erase->answer)
    {
	if (!create)
	    Dscreen();
	else
	    Dclearscreen();
    }
    R_close_driver();
    if (create)
    {
	select = 0;
	run_helper("frame.create", parm.frame->answer, parm.at->answer);
    }
    if (select)
	run_helper("frame.select", parm.frame->answer, NULL);
    if (debug)
	run_helper("frame.dumper", NULL, NULL);
    if (list)
	run_helper("frame.list", NULL, NULL);

    if (print)
    {
	if (R_open_driver() != 0)
		G_fatal_error ("No graphics device selected");
	D_get_cur_wind(buf) ;
	D_set_cur_wind(buf) ;
	R_close_driver() ;
	fprintf (stdout,"%s\n", buf) ;
    }
    exit(0) ;
}

static int check_at(const char *s)
{
    float top, bottom, left, right;


    if (s == NULL) return 0;

    if(4 != sscanf(s,"%f,%f,%f,%f", &bottom, &top, &left, &right)
    ||    bottom < 0.0 || top > 100.0 || bottom >= top
    ||    left < 0.0 || right > 100.0 || left >= right)
    {
	fprintf (stderr, "<at=%s> invalid request\n", s);
	return 1;
    }
    return 0;
}
