/*
**                               
** Filename: main.c
**                                 
**                                  
** Author: Kurt A. Buehler           
** Date: Fri Feb 10 08:41:42 EST 1989
** Version: 1.0                        
**                                      
*/

#include <stdio.h>
#include <stdlib.h>
#define MAIN
#include "symtab.h"
#include "local_proto.h"

/* extern int yylineno; */
extern char *yytext;
extern FILE *yyin;
int verbose;
int probabilitymaps;
int combinedmap;
int colortable;
char *result ;
extern struct symtab table;

int main (int argc, char **argv)
{
    struct symtab *ptr;
	struct GModule *module;

    probabilitymaps = 1;
    combinedmap = 1;
    colortable = Ramp;

    G_gisinit(argv[0]);

	module = G_define_module();
	static char module_description[] = "Bayesian expert system development program.";
	module->description = module_description;

    parse_arglist(argc,argv);
    if(-1 == yyparse()) {
        ptr = &table;
        fclose(yyin);
        fprintf(stderr,"Creating intermediate maps\n");
        const int prepared = do_reclass(ptr);
        if (prepared == 0)
            engine(ptr,result);
        const int cleaned = cleanup_reclass(ptr);
        if (prepared != 0 || cleaned != 0)
            return EXIT_FAILURE;
    }

    exit(0);
}



int yyerror (const char *s)
{
    fprintf(stderr,"\n%s: line number ? at or near \"%s\"\n",s,yytext);
    exit(EXIT_FAILURE);
}


int parse_arglist (int argc, char **argv)
{
	struct Option *infile ;
	struct Option *outfile ;
	struct Flag *verbose_flag ;

	verbose_flag              = G_define_flag() ;
	verbose_flag->key         = 'v' ;
	static char verbose_flag_description[] = "Run verbosely with debugging output";
	verbose_flag->description = verbose_flag_description;

	infile                    = G_define_option() ;
	static char infile_key[] = "input";
	infile->key = infile_key;
	static char infile_description[] = "file containing instructions";
	infile->description = infile_description;
	infile->type              = TYPE_STRING ;
	infile->required          = YES ;

	outfile                   = G_define_option() ;
	static char outfile_key[] = "output";
	outfile->key = outfile_key;
	static char outfile_description[] = "file to capture output information";
	outfile->description = outfile_description;
	outfile->type             = TYPE_STRING ;
	static char outfile_answer[] = "r.binfer.out";
	outfile->answer = outfile_answer;
	outfile->required         = NO ;

	if (G_parser(argc, argv))
		exit(1) ;

    verbose = verbose_flag->answer ;;
	if ((yyin = fopen(infile->answer,"r")) == NULL )
	{
		fprintf(stderr,"Couldn't open scriptfile %s\n",infile->answer);
		G_usage() ;
		exit(1) ;
	}

	result = outfile->answer ;

	return 0;
}
