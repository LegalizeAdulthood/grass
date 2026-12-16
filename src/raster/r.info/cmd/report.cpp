#include <stdlib.h>
#include <string.h>
#include "gis.h"
#include "local_proto.h"

#include "../report.h"

#define printline(x) fprintf (out," | %-74.74s |\n",x)
#define divider(x) \
    fprintf (out," %c",x);\
    for (i = 0; i < 76; i++)\
        fprintf(out,"-");\
    fprintf (out,"%c\n",x)


int write_raster_report(FILE *out, char *name, char *mapset, bool range_only,
                        bool resolution_only, bool type_only)
{
    char line[200];
    char tmp1[100], tmp2[100], tmp3[100];
    int i;
    CELL mincat, maxcat, cat;
    double zmin, zmax; /* min and max data values */
    struct FPRange range;
    struct Cell_head cellhd;
    struct Categories cats;
    struct History hist;
    int head_ok;
    int cats_ok;
    int hist_ok;
    int is_reclass;
    RASTER_MAP_TYPE data_type;
    struct Reclass reclass;
    head_ok = G_get_cellhd (name, mapset, &cellhd) >= 0;
    cats_ok = G_read_cats (name, mapset, &cats) >= 0;
    hist_ok = G_read_history (name, mapset, &hist) >= 0;
    is_reclass = G_get_reclass (name, mapset, &reclass);
    data_type = G_raster_map_type(name, mapset);

    if (G_read_fp_range (name, mapset, &range) < 0)
        G_fatal_error ("could not read range file");
    G_get_fp_range_min_max(&range,&zmin,&zmax);

  if (!range_only && !resolution_only && !type_only)
  {
    divider ('+');

    snprintf (line, sizeof(line), "Layer:    %-29.29s  Date: %s", name, hist_ok ? hist.mapid : "??");
    printline (line);

    snprintf (line, sizeof(line), "Mapset:   %-29.29s  Login of Creator: %s", mapset, hist_ok ? hist.creator : "??");
    printline (line);

    snprintf (line, sizeof(line), "Location: %s", G_location());
    printline (line);

    snprintf (line, sizeof(line), "DataBase: %s", G_gisdbase());
    printline (line);

    snprintf (line, sizeof(line), "Title:    %s ( %s )", cats_ok ? cats.title : "??", hist_ok ? hist.title : "??");
    printline (line);

    divider ('|');
    printline ("");

    snprintf (line, sizeof(line), "  Type of Map:  %-20.20s", hist_ok ? hist.maptype : "??");
    strcat (line, "Number of Categories: ");
    if (cats_ok)
    {
        char temp[20];
        sprintf (temp, "%-9ld", (long)cats.num);
        strcat (line, temp);
    }
    else
        strcat (line, "??");
    printline (line);

    snprintf (line, sizeof(line), "  Data Type:    %s",
			(data_type ==  CELL_TYPE ?  "CELL" :
			(data_type == DCELL_TYPE ? "DCELL" :
			(data_type == FCELL_TYPE ? "FCELL" : "??"))));
    printline (line);

    if (head_ok)
    {
        snprintf (line, sizeof(line), "  Rows:         %d", cellhd.rows);
	printline (line);

        snprintf (line, sizeof(line), "  Columns:      %d", cellhd.cols);
	printline (line);

        snprintf (line, sizeof(line), "  Total Cells:  %ld", (long)cellhd.rows * cellhd.cols);
	printline (line);

	snprintf (line, sizeof(line), "       Projection: %s (zone %d)",
	    G_database_projection_name(), G_zone());
        printline (line);

	G_format_northing (cellhd.north, tmp1, cellhd.proj);
	G_format_northing (cellhd.south, tmp2, cellhd.proj);
	G_format_resolution (cellhd.ns_res, tmp3, cellhd.proj);
        snprintf (line, sizeof(line), "           N: %10s    S: %10s   Res: %5s",
	    tmp1, tmp2, tmp3);
        printline (line);

	G_format_easting (cellhd.east, tmp1, cellhd.proj);
	G_format_easting (cellhd.west, tmp2, cellhd.proj);
	G_format_resolution (cellhd.ew_res, tmp3, cellhd.proj);
        snprintf (line, sizeof(line), "           E: %10s    W: %10s   Res: %5s",
	    tmp1, tmp2, tmp3);
        printline (line);

        if (data_type ==  CELL_TYPE)
	  sprintf(line, "  Range of data:    min =  %i max = %i", (CELL)zmin, (CELL)zmax);
        else
	  sprintf(line, "  Range of data:    min =  %f max = %f", zmin, zmax);
	printline (line);
    }

    printline ("");

    if (hist_ok)
    {
        printline ("  Data Source:");
        snprintf (line, sizeof(line), "   %s", hist.datsrc_1);
	printline(line);
        snprintf (line, sizeof(line), "   %s", hist.datsrc_2);
	printline(line);
	printline("");

        printline ("  Data Description:");
        snprintf (line, sizeof(line), "   %s", hist.keywrd);
	printline(line);
	printline("");
        if(hist.edlinecnt)
	{
	    printline ("  Comments:  ");

	    for (i = 0; i < hist.edlinecnt; i++)
	    /**************************************/
	    {
		snprintf (line, sizeof(line), "   %s", hist.edhist[i]);
		printline(line);
	    }
        }

        printline ("");
    }

    if (is_reclass > 0)
    {
	int first = 1;

        divider ('|');
        snprintf (line, sizeof(line), "  Reclassification of [%s] in mapset [%s]",
            reclass.name, reclass.mapset);
        printline (line);
        printline ("");
        printline ("        Category        Original categories");
        printline ("");

	for (i = 0; i < reclass.num; i++)
	{
	    CELL x = reclass.table[i];
	    if (G_is_c_null_value(&x))
		continue;
	    if (first || x < mincat)
		mincat = x;
	    if (first || x > maxcat)
		maxcat = x;
	    first = 0;
	}

	if (!first)
        for (cat = mincat; cat <= maxcat; cat++)
        {
            char text[80];
            char num[32];
            int next;

	    if (cat == 0) continue;
            snprintf (num, sizeof(num), "%5ld", (long)cat);
            next = 0;
            do
            {
                next = reclass_text (text, cat, &reclass, next);
                snprintf (line, sizeof(line), "     %5s              %s", num, text);
                printline (line);
                *num = 0;
            }
            while (next >= 0);
        }
    }
    divider ('+');

    fprintf(out,"\n");
   }
   else /* rflag or sflag or tflag */
   {

     if (range_only){
        if (data_type ==  CELL_TYPE)
        {
	  fprintf(out, "min=%i\n", (CELL)zmin);
	  fprintf(out, "max=%i\n", (CELL)zmax);
	}
        else
        {
	  fprintf(out, "min=%f\n", zmin);
	  fprintf(out, "max=%f\n", zmax);
	}
     } else {
      if (resolution_only){
	G_format_resolution (cellhd.ns_res, tmp3, cellhd.proj);
        fprintf (out, "nsres=%s\n", tmp3);

	G_format_resolution (cellhd.ew_res, tmp3, cellhd.proj);
        fprintf (out, "ewres=%s\n", tmp3);
      } else {
      if (type_only){
         fprintf (out, "datatype=%s\n",
			(data_type ==  CELL_TYPE ?  "CELL" :
			(data_type == DCELL_TYPE ? "DCELL" :
			(data_type == FCELL_TYPE ? "FCELL" : "??"))));
      }
     } /* else sflag */
    } /* else rflag */
   } /* else rflag or sflag or tflag */

   if (is_reclass > 0)
       G_free_reclass(&reclass);
   if (cats_ok)
       G_free_cats(&cats);
   return ferror(out) ? 1 : 0;
}
