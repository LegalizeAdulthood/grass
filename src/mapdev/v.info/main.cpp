#include "gis.h"
#include "Vect.h"
#include <string.h>
#include <stdlib.h>

#define printline(x) fprintf (stdout, " | %-74.74s |\n", x)
#define divider(x) \
	fprintf (stdout, " %c", x); \
	for (i = 0; i < 76; i++ ) \
		fprintf ( stdout, "-" ); \
	fprintf (stdout, "%c\n", x)


int main (
int argc,
char *argv[])
{
  struct GModule *module;
  struct Option *input;
  struct Map_info map;
  struct Categories cats;
  struct dig_head v_head;
  char *mapset, *name, line[200], temp[50], err_msg[200];
  int cats_ok, i;

  G_gisinit (argv[0]);

  module = G_define_module();
  static char module_description[] = "Outputs basic information about a user-specified vector map layer.";
  module->description = module_description;

  input = G_define_option();
  static char input_key[] = "input";
  input->key = input_key;
  input->type = TYPE_STRING;
  input->required = YES;
  static char input_description[] = "Name of existing vector file";
  input->description = input_description;
  static char input_gisprompt[] = "old,dig,vector";
  input->gisprompt = input_gisprompt;

  if (G_parser(argc,argv))
    exit(1);

  name = input->answer;

  char element[] = "dig";
  char any_mapset[] = "";
  mapset = G_find_file(element, name, any_mapset);
  if (mapset == NULL) {
    sprintf (err_msg, "Could not find vector file [%s]", name);
    G_fatal_error("%s", err_msg);
    }
    
  if (0 > Vect_open_old (&map, name, mapset)) {
    sprintf (err_msg, "Could not open vector file [%s]\n", name);
    G_fatal_error("%s", err_msg);
    }

  cats_ok = G_read_vector_cats (name, mapset, &cats) >= 0;
  v_head = map.head;

  divider ('+');

  sprintf (line, "Layer:    %-29.29s  Date: %s", name, v_head.date );
  printline (line);
  sprintf (line, "Mapset:   %-29.29s  Organization: %s", mapset, v_head.organization );
  printline (line);
  sprintf (line, "Location: %-29.29s  Name of creator: %s", G_location (), v_head.your_name);
  printline (line);
  sprintf (line, "DataBase: %s", G_gisdbase ());
  printline (line);
  if (cats_ok)
    sprintf (line, "Title:    %s ( %s) ", cats.title, name);
  else
    sprintf (line, "Title:    %s ", name);

  printline (line);

  divider ('|');
  printline ("");

  sprintf (line, "  Type of Map:  %s (level: %i)        ", "Vector", Vect_level (&map));

  strcat (line, "Number of Categories: ");

  if (cats_ok)
  {
    sprintf (temp, "%-9ld", (long)cats.num);
    strcat (line, temp);
  }
  else
    strcat (line, "??");
  printline (line);

  if ( Vect_level (&map) > 1)
  {
    sprintf (line, "                                         Number of lines:      %-9ld", (long)V2_num_lines (&map));
    printline (line);
    sprintf (line, "                                         Number of areas:      %-9ld", (long)V2_num_areas (&map));
    printline (line);
    sprintf (line, "                                         Number of islands:    %-9ld", (long)V2_num_islands (&map));
    printline (line);
  }
  else
  {
    sprintf (line, "                No topology present.");
    printline (line);
  }

  printline ("");
  sprintf (line, "  Projection: %s (zone %d)", G_database_projection_name(), G_zone());
  printline (line);

  sprintf (line, "           N: %10.0f    S: %10.0f", v_head.N, v_head.S); 
  printline (line);
  sprintf (line, "           E: %10.0f    W: %10.0f", v_head.E, v_head.W);
  printline (line);

  printline ("");
  sprintf (line, "  Source date:      %s", v_head.source_date);
  printline (line);
  sprintf (line, "  Original scale 1:%ld", v_head.orig_scale);
  printline (line);
  sprintf (line, "  Map threshold: %.5f", v_head.map_thresh);
  printline (line);
  sprintf (line, "  Comments:");
  printline (line);
  sprintf (line, "    %s", v_head.line_3);
  printline (line);
  printline ("");
  divider ('+');
  fprintf (stdout, "\n");
 
  Vect_close (&map);

  return (0);
}
