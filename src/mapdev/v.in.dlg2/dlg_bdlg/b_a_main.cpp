/*  @(#)b_a_main.c	2.1  6/26/87  */

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include "local_proto.h"
#include "format.h"

/*
*	old version is for 1.0 release dlg files
*	new version is for 2.0 release and beyond
*/

int main(int argc, char *argv[])
{
	FILE *dlg ;
	FILE *bin ;



	if (argc != 3 && argc != 4)
	{
		fprintf (stdout,"\nUsage: %s old-dlg-binary-file new-dlg-ascii-file\n",
			argv[0]) ;
		fprintf (stdout,"  or : %s old-dlg-binary-file new-dlg-ascii-file -o\n",
			argv[0]) ;
		exit(-1) ;
	}

	if ( argc == 4)
	 {
		if ( strcmp ( argv[3], "-o"))
		 {
			fprintf (stdout,"\nUsage: %s old-dlg-binary-file new-dlg-ascii-file\n",
				argv[0]) ;
			fprintf (stdout,"  or : %s old-dlg-binary-file new-dlg-ascii-file -o\n\n",
				argv[0]) ;
			exit(-1) ;
		 }

		new_format = 0 ;
	 }
	else
		new_format = 1 ;



	if ( (bin = fopen(argv[1], "rb")) == NULL)
	{
		fprintf (stdout,"Can't find %s\n", argv[1]) ;
		exit(-1) ;
	}

	if ( (dlg = fopen(argv[2], "w")) == NULL)
	{
		fprintf (stdout,"Can't open %s\n", argv[2]) ;
		exit(-1) ;
	}



/* Print warning */
	fprintf (stdout,"\n\n Binary DLG to ascii DLG conversion routine\n") ;
	fprintf (stdout,"\nConverting the %sbinary format DLG file: %s\n",
		new_format ? "": "OLD " , std::filesystem::path(argv[1]).filename().string().c_str());
	fprintf (stdout,"    to the ascii DLG format file: %s\n", std::filesystem::path(argv[2]).filename().string().c_str());



/* Read the header section */
	if (b_d_head(bin, dlg) == -1)
	{
		fprintf (stdout,"Error in translating header\n") ;
		exit (-1) ;
	}

/* Read the main body */
	if (b_d_dlg(bin, dlg) == -1)
	{
		fprintf (stdout,"Error in translating header\n") ;
		exit (-1) ;
	}

	if (fclose(dlg) != 0)
		return EXIT_FAILURE;
	fclose(bin);
	exit(0);
}
