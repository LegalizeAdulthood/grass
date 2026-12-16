#include <string.h>
#include <stdlib.h>
#include    <stdio.h>
#include <chrono>
#include <filesystem>
#include <thread>
#include <utility>
#include "run_command.h"
#include    "gis.h"

/**  data directories   **/
#define	B_DIG	"dig"
#define	A_DIG	"dig_ascii"
#define	B_DLG	"bdlg"
#define	A_DLG	"dlg"
#define	ATT	"dig_att"
#define	PLUS	"dig_plus"
#define BUILD_OPT  1
#define EDIT_OPT 2

static const char *PROG;

static int go_interactive();
static int run_cats(char *name);
static int ask_which_level(char *map);
static int run_support_vect(char *name);

static int run_helper(const char *name, std::vector<std::string> arguments)
{
    const std::filesystem::path path = std::filesystem::path(G_gisbase()) /
        "etc" / (std::string(name) + GRASS_EXECUTABLE_SUFFIX);
    const std::string program = path.string();
    arguments.insert(arguments.begin(), program);
    const int status = run_command(program, std::move(arguments));
    return status < 0 ? 1 : status;
}

int
main (int argc, char *argv[])
{

	struct GModule *module;
	struct Option *option, *map, *s_val, *err;
	int opt;
	struct Flag *s_flag, *p_flag, *r_flag;
	/*    struct Flag *s_flag, *c_flag, *t_flag, *p_flag;*/
	int Interactive = 0;

	char *mapset = NULL;
	char *current_mapset = NULL;

	/*  store filename and path  */

	G_gisinit(argv[0]) ;

	module = G_define_module();
	module->description =
		"Creates GRASS support files for "
		"(binary) GRASS vector data.";

	/*****************************COMMAND PARSER******************************/

	map = G_define_option();
	map->key                    = "map";
	map->type                   = TYPE_STRING;
	map->required               = YES;
	map->multiple               = NO;
	map->gisprompt              = "old,dig,vector";
	map->description            = "vector file name";

	err = G_define_option();
	err->key                    = "err";
	err->type                   = TYPE_STRING;
	err->required               = NO;
	err->multiple               = NO;
	err->gisprompt              = "new,dig,vector";
	err->description            = "error vector file name";

	option = G_define_option();
	option->key                    = "option";
	option->type                   = TYPE_STRING;
	option->options				   = "build,edit";
	option->required               = NO;
	option->multiple               = NO;
	option->description            = "Build topology info (default) OR Edit categories";

	/*
    c_flag = G_define_flag ();
    c_flag->key = 'c';
    c_flag->description = "Edit Category information";

    t_flag = G_define_flag ();
    t_flag->key = 't';
    t_flag->description = "Build file Topology               (Default)";
*/

	s_flag = G_define_flag();
	s_flag->key = 's';
	s_flag->description = "Snap nodes                        (Valid only with Build option)";

	p_flag = G_define_flag();
	p_flag->key = 'p';
	p_flag->description = "Prompt user for threshold         (Valid only with Build option)";

#ifdef MEMORY_IO
	ram_flag = G_define_flag();
	ram_flag->key = 'r';
	ram_flag->description = "read data into memory";
#endif

	r_flag = G_define_flag();
	r_flag->key = 'r';
	r_flag->description = "Set map region from data          (Valid only with Build option)";

	s_val = G_define_option();
	s_val->key          = "threshold";
	s_val->type         = TYPE_DOUBLE;
	s_val->required     = NO;
	s_val->multiple     = NO;
	s_val->description  = "Snap Threshold value       (Valid only with Build option and -s)";

	Interactive = 0;
	if (argc < 2)
		Interactive = 1;
	else
	{
		if (G_parser (argc, argv))
			exit (-1);


		if ( !map->answer || !*(map->answer) )
		{
			G_usage();

			fprintf (stderr, "\n%s: Command line error: missing map name.\n\n", argv[0]);
			exit (-1);
		}
	}


	/* Get program name */
	/* PROG = argv[0] ; */
	const std::string program = std::filesystem::path(argv[0]).filename().string();
	PROG = program.c_str();

	/*****************************Command line  ******************************/

	if (Interactive)
		return go_interactive();

	current_mapset = G_mapset();
	if ((mapset = G_find_file(B_DIG, map->answer,current_mapset)) == NULL)
	{
		G_fatal_error("Vector [%s] not found in current mapset.",
				map->answer);
	}
	if (strcmp(mapset, current_mapset) != 0)
	{
	        /* do we ever reach this? G_fatal_error() above */
		G_fatal_error("Vector [%s] must be in current mapset",
				map->answer);
	}
	if (option->answer != NULL && (strcmp (option->answer, "edit") == 0))
		opt = EDIT_OPT;
	else
		opt = BUILD_OPT;

	if (opt == EDIT_OPT)
	{
		if (p_flag->answer || s_flag->answer || s_val->answer)
		{     				/* ERROR both options specified */
			fprintf (stderr, "\n%s--COMMAND LINE ERROR: 'threshold', -p, and -s apply only to `Build Topology' option\n", PROG);
			G_usage();
			exit (-1);
		}

		return run_cats (map->answer);
	}
	std::vector<std::string> arguments{std::string("map=") + map->answer};
	if (s_flag->answer)
		arguments.emplace_back("-s");
	if (p_flag->answer)
		arguments.emplace_back("-p");
	if (r_flag->answer)
		arguments.emplace_back("-r");
	if (s_val->answer)
		arguments.emplace_back(std::string("thresh=") + s_val->answer);
	if (err->answer)
		arguments.emplace_back(std::string("err=") + err->answer);

	return run_helper("v.build", std::move(arguments));
}


/*****************************Interactive ********************************/
static int go_interactive()
{
	int level;  /* how many levels to convert to digit vector format */
	char name[4096];
	char buf[BUFSIZ];
	char element[] = B_DIG;

	/* store filename and path */
	char *current_mapset = G_mapset();
	char *mapset = nullptr;

	if (!G_ask_in_mapset(" VECTOR (DIGIT) FILENAME ", name, element, "binary vector"))
		return 0;

	if ((mapset = G_find_file(B_DIG, name,current_mapset)) == NULL)
	{
		G_fatal_error("Vector [%s] not found.",
				name);
	}
	if (strcmp(mapset, current_mapset) != 0)
	{
		G_fatal_error("Vector [%s] must be in current mapset",
				name);
	}
	while (1)
	{
		G_clear_screen();
		level = ask_which_level(name) ;


		/* The legacy RAM override only applied to the retired RAM mode. */

		/*  setup the args on the command line for build.vect  */
		switch (level) {
		case 1:
		{
			const int status = run_support_vect(name);
			if (status != 0)
				return status;
			break;
		}
		case 2:
			return run_cats(name);
		default:
			return 0;
		}
		/**********************  build.vect  ***********************/
		std::this_thread::sleep_for(std::chrono::seconds(2));
		fprintf (stdout,"hit RETURN to continue -->");
		if (!fgets(buf, sizeof(buf), stdin))
			return 0;
	}

	/* NOTREACHED */

}	/*  main()  */

static int run_cats(char *name)
{
	return run_helper("modcats", {"-v", name});
}


static int ask_which_level(char *map)
{
	int	num ;
	char    buf[80] ;

	fprintf (stdout,"Selected file is [%s]\n\n", map);
	fprintf (stdout,"     1  -   Build topology information (Needed for digit)\n") ;
	fprintf (stdout,"     \n") ;
	fprintf (stdout,"     2  -   Edit the category file\n") ;
	fprintf (stdout,"     \n") ;
	fprintf (stdout,"\n\n Enter a number <1-2>\n anything else to quit: ") ;

	if (!fgets(buf, sizeof(buf), stdin))
		return 0;

	num = atoi(buf) ;
	if( num < 1  ||  num > 2)
		fprintf(stderr, "\n\n ...Leaving %s\n\n", PROG);

	return(num) ;
}


/* run from go_interactive */
static int run_support_vect(char *name)
{
	int snap;

	snap=  G_yes(" Do you want to snap nodes to other nodes within a threshold ", 0)  ;

	G_make_mapset_element(ATT) ;
	G_make_mapset_element(PLUS) ;

/* OLD
*  Usage:  build.vect  mapset  file_name snap=["yes", "no"] ram=["yes", "no"]
*    snap:    "no" to leave nodes as they are,
*	     "yes" to snap nodes
*    ram:     "no" to read/write strictly from file
*	     "yes" read everything into memory
*    thresh:  "no" use the default thresh value
*	     "yes" user wants to set own thresh value for snapping
*  NEW
*    if snap = yes, then set flags to -sp, which means:
*                snap nodes, prompt user for thresh value
*/


	std::vector<std::string> arguments{std::string("map=") + name};
	if (snap)
		arguments.emplace_back("-sp");

	const int status = run_helper("v.build", std::move(arguments));
	if (status != 0)
		fprintf(stderr, "ERROR(%s): Could not build vector file: '%s'\n", PROG, name);
	return status;
}
