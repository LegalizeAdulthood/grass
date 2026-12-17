/*  @(#)a_b_main.c	2.1  6/26/87  */

static char rcsid[]="$Header$";

#include <stdio.h>
#include "local_proto.h"
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include "gis.h"
#define MAIN
#include "dlghead.h"
#include "format.h"

/*
*	old version is for 1.0 release dlg files
*	new version is for 2.0 release and beyond
*/

int main(int argc, char *argv[])
{
	FILE *dlg, *f_cats ;
	FILE *bin ;
	const char *dlgname = argv[1];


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

	G_gisinit(argv[0]);
	if (G_legal_filename(argv[2]) < 0)
		return EXIT_FAILURE;
	G_make_mapset_element("bdlg");
	G_make_mapset_element("dig_cats");
	const std::filesystem::path mapset = std::filesystem::path(G_location_path()) /
		G_mapset();
	const std::string binname = (mapset / "bdlg" / argv[2]).string();
	const std::string catsname = (mapset / "dig_cats" / argv[2]).string();
/* Print warning */
	if ( (dlg = fopen(dlgname, "r")) == NULL)
	{
		fprintf (stdout,"Can't find %s\n", dlgname) ;
		exit(-1) ;
	}
	if ( (f_cats = fopen(catsname.c_str(), "w")) == NULL)
		{
		fprintf (stdout,"Can't open %s\n", catsname.c_str()) ;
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

	{
	/* Open file for writing */
		if ( (bin = fopen(binname.c_str(), "wb")) == NULL)
		{
			fprintf (stdout,"Can't open %s\n", binname.c_str()) ;
			exit(-1) ;
		}

	/* Write binary dlg head */
		if (write_bdlg_head(bin, 0) == -1)
		{
			fprintf (stdout,"Error in writing binary dlg header\n") ;
			exit (-1) ;
		}

	/* Read and write the main body */
		const int status = a_b_dlg(dlg, bin, f_cats);
		const int close_input = fclose(dlg);
		const int close_binary = fclose(bin);
		const int close_categories = fclose(f_cats);
		if (status != 0 || close_input != 0 || close_binary != 0 ||
		    close_categories != 0)
			return EXIT_FAILURE;
	}

	exit(0);
}
