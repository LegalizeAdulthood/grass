/*
*	Created by:  Ken Sibley, Soil Conservation Service, USDA
*	Purpose   :  This program strips the no data, "99", areas
*		     out and replaces them with spaces.  This will
*		     allow the data to be imported with r.in.miads.
*/
#include <cstdlib>
#include <stdio.h>
#include <string.h>
#include "gis.h"

int main( int argc, char **argv)
{

	char line[100];
	FILE *infile, *outfile;
	struct Option *inopt,
		      *outopt;
	struct GModule *module;

	inopt = G_define_option();
	inopt->key	   = "input";
	inopt->description = "input file";
	inopt->type	   = TYPE_STRING;
	inopt->required	   = YES;

	outopt = G_define_option();
	outopt->key	     = "output";
	outopt->description  = "output file";
	outopt->type	     = TYPE_STRING;
	outopt->required     = YES;

	G_gisinit (argv[0]);

	/* Set description */
	module              = G_define_module();
	module->description = ""\
	"strips the no data, '99', areas out and replaces them with spaces "
	"(after raster import with r.in.miads)";

	if(G_parser(argc,argv))
	  exit(-1);

	if(strcmp(inopt->answer, outopt->answer) == 0)
	{
	  G_fatal_error("Input and output files cannot be the same.\n");
	}
	if((infile = fopen(inopt->answer, "r")) == NULL)
	{
	  fprintf (stdout,"input file not available\n");
	  exit(1);
	}
	if((outfile = fopen(outopt->answer, "w")) == NULL)
	{
	  fprintf (stdout,"output file not available\n");
	  exit(1);
	}

    while (fgets(line, sizeof(line), infile))
    {
        if (strcspn(line, "\r\n") != 80)
            G_fatal_error("Each MIADS record must have 80 columns");

        /* Replace "99" in the paired data columns. */
        for (int column = 0; column < 72; column += 2)
        {
            if (line[column] == '9' && line[column + 1] == '9')
                line[column] = line[column + 1] = ' ';
        }
        /* The last eight columns contain the unchanged record identifier. */
        if (fwrite(line, 1, 80, outfile) != 80 || fputc('\n', outfile) == EOF)
            G_fatal_error("Cannot write MIADS output");
    }
    const bool failed = ferror(infile);
    fclose(infile);
    return fclose(outfile) || failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
