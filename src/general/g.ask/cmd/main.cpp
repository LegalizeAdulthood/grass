#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gis.h"
#include "shell_assignment.h"

int main(int   argc, char *argv[])
{
    char file[1024], name[256];
    char *mapset = nullptr;
    char *prompt;
    char *help[2];
    FILE *fd; 
	struct GModule *module;
    struct Option *opt1 ;
    struct Option *opt2 ;
    struct Option *opt3 ;
    struct Option *opt4 ;
    struct Option *opt5 ;			

    G_gisinit (argv[0]);

	module = G_define_module();
	module->description =
		"Prompts the user for the names of GRASS data base files.";

    /* Define the different options */

    opt1 = G_define_option() ;
    opt1->key        = "type";
    opt1->type       = TYPE_STRING;
    opt1->required   = YES;
    opt1->description="The type of query" ;
    opt1->options    ="old,new,any,mapset";

    opt2 = G_define_option() ;
    opt2->key        = "prompt";
    opt2->key_desc   = "\"string\"";
    opt2->type       = TYPE_STRING;
    opt2->required   = NO;
    opt2->description="The prompt to be displayed to the user" ;

    opt3 = G_define_option() ;
    opt3->key        = "element";
    opt3->type       = TYPE_STRING;
    opt3->required   = YES;
    opt3->description="The database element to be queried" ;

    opt4 = G_define_option() ;
    opt4->key        = "desc";
    opt4->key_desc   = "\"string\"";
    opt4->type       = TYPE_STRING;
    opt4->required   = NO;
    opt4->description="A short description of the database element" ;

    opt5 = G_define_option() ;
    opt5->key        = "unixfile";
    opt5->type       = TYPE_STRING;
    opt5->required   = YES;
    opt5->description="The name of a unix file to store the user's response" ;

    if (argc < 2) /* no interactive version allowed */
    {
	help[0]=argv[0];
	help[1] = G_store("help");
	argv = help;
	argc = 2;
    }
    if (G_parser(argc, argv) < 0)
        exit(-1);

    prompt = opt2->answer;

    fd = fopen (opt5->answer, "w");
    if (fd == NULL)
    {
    	fprintf (stderr, "%s - ", argv[0]);
    	perror (opt5->answer);
    	exit(1);
    }
  
    if (strcmp (opt1->answer, "old") == 0)
	mapset = G_ask_old (prompt, name, opt3->answer, opt4->answer);
    else if (strcmp (opt1->answer, "new") == 0)
	mapset = G_ask_new (prompt, name, opt3->answer, opt4->answer);
    else if (strcmp (opt1->answer, "any") == 0)
	mapset = G_ask_any (prompt, name, opt3->answer, opt4->answer, 0);
    else if  (strcmp (opt1->answer, "mapset") == 0)
	mapset = G_ask_in_mapset (prompt, name, opt3->answer, opt4->answer);


    if (mapset)
    {
        write_shell_assignment(fd, "name", name, "\n");
        write_shell_assignment(fd, "mapset", mapset, "\n");
        write_shell_assignment(fd, "fullname", G_fully_qualified_name(name, mapset), "\n");
	G_file_name (file, opt3->answer, name, mapset);
        write_shell_assignment(fd, "file", file, "\n");
	G_make_mapset_element (opt3->answer);
    }
    else
    {
    	fprintf (fd, "name=\n");
    	fprintf (fd, "mapset=\n");
    	fprintf (fd, "file=\n");
    }

    if (fclose(fd) != 0)
        G_fatal_error("Cannot write response file <%s>", opt5->answer);
    exit(0);
}
