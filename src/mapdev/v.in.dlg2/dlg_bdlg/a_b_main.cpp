/*  @(#)a_b_main.c	2.1  6/26/87  */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "local_proto.h"
#define MAIN
#include "dlghead.h"
#include "format.h"

/*
*	old version is for 1.0 release dlg files
*	new version is for 2.0 release and beyond
*/

int main(int argc, char *argv[])
{
	int i ;
	FILE *dlg ;
	FILE *bin ;




	setbuf(stdout, 0) ;

/* Print warning */
	if (argc != 3 && argc != 4)
	{
		fprintf (stdout,"\nUsage: %s old-dlg-ascii-file new-dlg-binary-file\n",
			argv[0]) ;
		fprintf (stdout,"  or : %s old-dlg-ascii-file new-dlg-binary-file -o\n",
			argv[0]) ;
		exit(-1) ;
	}

	if ( argc == 4)
	 {
		if ( strcmp ( argv[3], "-o"))
		 {
			fprintf (stdout,"\nUsage: %s old-dlg-ascii-file new-dlg-binary-file\n",
				argv[0]) ;
			fprintf (stdout,"  or : %s old-dlg-ascii-file new-dlg-binary-file -o\n\n",
				argv[0]) ;
			exit(-1) ;
		 }

		new_format = 0 ;
	 }
	else
		new_format = 1 ;


/* Print warning */
	if ( (dlg = fopen(argv[1], "r")) == NULL)
	{
		fprintf (stdout,"Can't find %s\n", "dlg") ;
		exit(-1) ;
	}



    /*
	fprintf (stdout,"\n\n Ascii DLG to binary DLG conversion routine\n") ;
	fprintf (stdout,"\nConverting the ascii format file: %s\n", ascii);
	fprintf (stdout,"     to the %sbinary file format: %s\n\n",
		new_format ? "": "OLD " , binary);
    */

/* Read the header section */
	if (read_dlg_head(dlg) != 0)
	{
		fprintf (stdout,"Error in reading header\n") ;
		exit (-1) ;
	}

/* Check to see if we are going to make multiple files.  Binary
 * files contain only one category per file while "optional" DLG
 * files can contain up to 32 category overlays.
 */

	if (num_cats == 1)
	{
	/* Open file for writing */
		if ( (bin = fopen(argv[2], "wb")) == NULL)
		{
			fprintf (stdout,"Can't open %s\n", "bin") ;
			exit(-1) ;
		}

	/* Write binary dlg head */
		if (write_bdlg_head(bin, 0) == -1)
		{
			fprintf (stdout,"Error in writing binary dlg header\n") ;
			exit (-1) ;
		}

	/* Read and write the main body */
		if (a_b_dlg(dlg, bin) == -1)
		{
			fprintf (stdout,"Error in translating header\n") ;
			exit (-1) ;
		}

		fclose (dlg) ;
		if (fclose(bin) != 0)
			return EXIT_FAILURE;
	}
	else
	{
		fprintf (stdout,"This dlg file contains %d overlays.  Each overlay will be\n",
			num_cats) ;
		fprintf (stdout,"written to a different file\n") ;

		for (i=1; i<=num_cats; i++)
		{
		/* Open file for writing */
			const std::string filename = std::string(argv[2]) + "_" + std::to_string(i);
			if ( (bin = fopen(filename.c_str(), "wb")) == NULL)
			{
				fprintf (stdout,"Can't open %s\n", "bin") ;
				exit(-1) ;
			}

			fprintf (stdout,"\nWriting file [%s]", filename.c_str()) ;

		/* Write binary dlg head */
			if (write_bdlg_head(bin, i-1) == -1)
			{
				fprintf (stdout,"Error in writing binary dlg header\n") ;
				exit (-1) ;
			}

		/* Read and write the main body */
			if (a_b_dlg(dlg, bin) == -1)
			{
				fprintf (stdout,"Error in translating header\n") ;
				exit (-1) ;
			}

			if (fclose(bin) != 0)
				return EXIT_FAILURE;
		}
		fclose (dlg) ;
	}
	exit(0);
}
