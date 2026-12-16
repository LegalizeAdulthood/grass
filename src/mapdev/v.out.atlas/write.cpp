/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       v.out.atlas 
 * AUTHOR(S):    R. L. Glenn, unknown GRASS author
 * PURPOSE:      write out vectors
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *   	    	 License (>=v2). Read the file COPYING that comes with GRASS
 *   	    	 for details.
 *
 *****************************************************************************/

#include "gis.h"
#include "Vect.h"
#include "atlas_export.h"
#include <cstring>

int write_lines(char *name, char *mapset, FILE *lines_file, const char *ctype)
{
  struct Map_info map;
  double E, N;
  double *xptr, *yptr;
  int area, line, att_num;
  int catflag;
  int NumAreas, NumLines, typ;
  struct Categories cats;
  struct line_pnts *Points;

  if ((catflag=G_read_vector_cats(name,mapset,&cats)) == -1)
    G_warning("   error %d reading vector cats\n",catflag);
  
  if(Vect_open_old(&map, name, mapset) != 2)
    G_fatal_error("Vector file was not opened at level 2.");

  Points = Vect_new_line_struct();
  
  /* LOOP through all lines in the dig file */
  const int type = ctype[0] == 'A' || ctype[0] == 'a' ? AREA : LINE;
  switch(type)
    {
    case AREA: 
      NumAreas = V2_num_areas(&map);
      for (area = 1; area <= NumAreas; area++)
	{
	  att_num = V2_area_att( &map, area);
	  const char *att = catflag == -1 ? "" : G_get_cat(att_num, &cats);
	  typ = Vect_get_area_points(&map, area, Points);
	  if(typ==-1)
	    G_fatal_error("Out of Memory.\n");
	  if(typ==-2) continue;
	  
	  fprintf(lines_file,"\"%s\",\"\",", att);
	  fprintf(lines_file,"%d\n", Points->n_points);
	  xptr = Points->x;
	  yptr = Points->y;
	  for (int vertex = 0; vertex < Points->n_points; ++vertex) {
	    E = *xptr;
	    N = *yptr;
	    fprintf(lines_file, "%.4lf,%.4lf\n", E, N);
	    xptr++;
	    yptr++;
	  }
	}
      break;
      
    case LINE:
      NumLines = V2_num_lines(&map);
      for (line= 1; line <= NumLines; line++)
	{
	  att_num = V2_line_att(&map, line);
	  const char *att = catflag == -1 ? "" : G_get_cat(att_num, &cats);
	  typ = V2_read_line(&map, Points, line);
	  if(typ==-1)
	    G_fatal_error("Out of Memory.\n");
	  if(typ==-2) continue;
	  fprintf(lines_file,"\"%s\",\"\",", att);
	  fprintf(lines_file,"-%d\n", Points->n_points);
	  xptr = Points->x;
	  yptr = Points->y;
	  for (int vertex = 0; vertex < Points->n_points; ++vertex) {
	    E = *xptr;
	    N = *yptr;
	    fprintf(lines_file, "%.4lf,%.4lf\n", E, N);
	    xptr++;
	    yptr++;
	  }
	}
      break;
    }
  Vect_destroy_line_struct(Points);
  Vect_close(&map);
  if (catflag != -1)
    G_free_cats(&cats);
  return ferror(lines_file) ? -1 : 0;
}
