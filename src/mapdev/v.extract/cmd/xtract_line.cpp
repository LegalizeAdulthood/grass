/* %W% %G% */
/*  @(#)xtract_lines.c    1.0  9/29/89
 *  created by:         R.L.Glenn, SCS
 *
 * Program will read vector line records, outputting lines
 * which match the user list of names/categories.
 * The resulting map attribute is arbitarily set to first category
 * of the user list or a user selected category number (cat_new).
 */

#include <string.h>
#include <stdlib.h>
#include  "gis.h"
#include "Vect.h"
#include "local_proto.h"

#define		DIG_DIR		"dig"
#define		ATT_DIR		"dig_att"
#define         DEBUG           0



int
xtract_line (int num_index, int num_array[], char *in_name, char *out_name, int cat_new, int select)
{
	struct Map_info Map = {}, Out_Map = {};
	struct line_pnts *Points;
	FILE *outa;
	int cat, cat1;
	int max_att=0;

        int day, yr, vect_read;
	int i, ii, jj;
	char date[40], mon[4];
	char  *mapset ;


        P_LINE *Lines;


        char search_mapset[] = "";
        if ((mapset = G_find_file(DIG_DIR, in_name, search_mapset)) == NULL)
                {
		G_fatal_error("Can't find input file <%s>.",in_name) ;
		return(-1) ;
                }

        fprintf(stderr,"\nLoading vector information.\n");

                     /* Do initial read of input DIGIT file */
	if ((vect_read = Vect_open_old(&Map,in_name, mapset)) < 0 )
                {
		G_fatal_error("Reading input file.") ;
		return(-1) ;
                }
        if (vect_read < 2)
                {
		G_fatal_error("You must run v.support on this file.") ;
		return(-1) ;
                }

                     /* Open output "dig" and "dig_att" files */
	G_make_mapset_element(DIG_DIR) ;
                     /* Open output "dig" file */
	if ( Vect_open_new(&Out_Map, out_name) < 0)
	   {
	   fprintf(stderr,"Can't create output vector file <%s> \n", out_name) ;
	   return (-1);
	   }

	G_make_mapset_element(ATT_DIR) ;
	if ((outa = G_fopen_new(ATT_DIR, out_name)) == NULL)
	   {
	   fprintf(stderr,"Can't create output attribute file <%s> \n", out_name) ;
	   return (-1);
	   }

                     /* Initialize the Point structure, ONCE */
        Points = Vect_new_line_struct();

                     /* Read and write header info */
        const int date_fields = sscanf(G_date(), "%*s%3s%d%*s%d", mon, &day, &yr);
        if (date_fields == 3)
            snprintf(date, sizeof(date), "%s %d %d", mon, day, yr % 100);
        Vect_copy_head_data(&Map.head, &Out_Map.head);
	if (date_fields == 3)
	    G_strncpy(Out_Map.head.date, date, sizeof(Out_Map.head.date) - 1);
	G_strncpy(Out_Map.head.your_name, out_name, sizeof(Out_Map.head.your_name) - 1);

/* --------------------- Lines Section ------------------------------- */
                     /* Cycle through all lines */
        for (ii=1; ii <= Map.n_lines; ii++)
	     {
	     Lines = &(Map.Line[ii]);
	            /* skip anything other than the selected line type */
	     if (Lines->type != select || Lines->att <= 0) continue;

	            /* get the category */
	     cat = Map.Att[Lines->att].cat;

	       /* check against the user category list */
             for ( i = 0 ; i < num_index ; i++)
	       {
               if (cat == num_array[i])
                 {
if (DEBUG == 1) fprintf (stdout,"\tline qualified, label= %d\n",
                                    cat_new ? cat_new : num_array[0]);

                                 /* read and write line */
if (DEBUG == 2) fprintf (stdout,"\t\t\twrite line # %d, offset= %ld\n",ii,Map.Line[ii].offset);
                 if (0 > V1_read_line(&Map, Points, Map.Line[ii].offset))
			    fprintf (stderr, "Out of Memory\n"), exit (-1);
		 if (Vect_write_line(&Out_Map, Map.Line[ii].type, Points) < 0)
		     G_fatal_error("Unable to write vector feature %d", ii);

		         /* put out the attribute info for this line */
                 jj = Map.Line[ii].att;
                 cat1 = cat_new ? cat_new : num_array[i];
if (DEBUG == 2) fprintf (stdout,"\t\t\tatt : %c    %10.2f   %10.2f    %6d\n",
                     codes(Map.Att[jj].type), Map.Att[jj].x,
                     Map.Att[jj].y,cat1);
	         fprintf( outa, "%c    %10.2f   %10.2f    %6d\n",
                     codes(Map.Att[jj].type), Map.Att[jj].x,
                     Map.Att[jj].y,cat1);

                       /* capture the highest attribute value */
                 if (cat1 > max_att) max_att = cat1;
                 break;
	         }
               } /* end for num_index */
             }  /* end lines section */

	Vect_destroy_line_struct(Points);
	const bool attributes_ok = fclose(outa) == 0;
	const bool geometry_ok = Vect_close(&Out_Map) == 0;
	Vect_close(&Map);
	return attributes_ok && geometry_ok ? max_att : -1;
}
