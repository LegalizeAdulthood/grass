/***********************************************************************/
/*
  v.build.polylines   in $GIS/src.contrib/MWL

  *****

  Mark Lake  5/4/00

  University College London
  Institute of Archaeology
  31-34 Gordon Square
  London.  WC1H 0PY

  Email: mark.lake@ucl.ac.uk

  *****

  PURPOSE

  1) Convert lines or mixed lines and polylines to polylines.  Preserve points
  if present.  Allow the user to label the new lines as lines or area edges.

  *****

  METHOD

  1) A line is a single straight line segment defined by one start
  node, one end node and no other nodes.  In contrast, a polyline
  consists of a number of straight line segments each joined by a common
  node which is connected to exactly two lines.  The start and end nodes
  of the polyline are connected to either one line, or three or more
  lines.

  *****

  FILES

  1) main.c - algorithm for ifs.

  2) walk.c - functions to find start of polylines and to pick up their
  coordinates.

  3) line_coords.c - structure for storing coordinates.

  *****

  PORTABILITY

  1) Portable

***********************************************************************/


#define MAIN

#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "gis.h"
#include "Vect.h"
#include "global_vars.h"
#include "line_coords.h"
#include "vector_interchange.h"
#include "walk.h"

/* plus_t is the vector library's type for topology indices. */

namespace {

void copy_vector_element(char *element, const std::string &source, const char *mapset,
                         const std::string &output)
{
    namespace fs = std::filesystem;
    const fs::path location(G_location_path());
    const fs::path input_file = location / mapset / element / source;
    const fs::path output_file = location / G_mapset() / element / output;
    std::error_code error;
    if (!fs::exists(input_file, error) && !error)
        return;

    if (!gQuietly)
        fprintf(stderr, "Copying %s for <%s>\n", element, source.c_str());
    G_make_mapset_element(element);
    if (!fs::copy_file(input_file, output_file, fs::copy_options::overwrite_existing, error))
        G_fatal_error("Unable to copy vector data <%s>: %s",
                      input_file.string().c_str(), error.message().c_str());
}

}

int main(int argc, char **argv)
{
  struct GModule *module;
  struct Option *input, *output, *type;
  struct Flag *copy_atts, *quietly, *overwrite, *asciiout;

  /*  Initialize the GIS calls */

  G_gisinit(argv[0]) ;

  module = G_define_module();
  module->description =
	"Build polylines from lines.";

  /* Define the options */

  input = G_define_option ();
  input->key = "input";
  input->type = TYPE_STRING;
  input->required = YES;
  input->multiple = NO;
  input->gisprompt = "old,dig,vector";
  input->description = "Input binary vector map";

  output = G_define_option ();
  output->key = "output";
  output->type = TYPE_STRING;
  output->required = YES;
  output->multiple = NO;
  output->gisprompt = "new,dig,vector";
  output->description = "Output vector map";

  type = G_define_option ();
  type->key = "type";
  type->type = TYPE_STRING;
  type->required = NO;
  type->multiple = NO;
  type->answer = "source";
  type->options = "source,line,area,point";
  type->description = "Set line types to:   \n             source        same as in binary vector map\n             line          lines\n             area          area edges\n             point         points (sites)\n";


  asciiout = G_define_flag ();
  asciiout->key = 'a';
  asciiout->description = "Output file is ASCII map";

  copy_atts = G_define_flag ();
  copy_atts->key = 'c';
  copy_atts->description = "Copy attributes and category files";

  overwrite = G_define_flag ();
  overwrite->key = 'o';
  overwrite->description = "Overwrite output file";

  quietly = G_define_flag ();
  quietly->key = 'q';
  quietly->description = "Run quietly";

  if (G_parser(argc, argv))
    exit (-1);


  /* Make parser parameters globally available */

  gQuietly = quietly->answer;
  gOverwrite = overwrite->answer;
  gCopy_atts = copy_atts->answer;
  gAsciiout = asciiout->answer;
  if (strcmp (type->answer, "source") == 0)
    gAscii_type = 'S';
  if (strcmp (type->answer, "line") == 0)
    gAscii_type = 'L';
  if (strcmp (type->answer, "area") == 0)
    gAscii_type = 'A';
  if (strcmp (type->answer, "point") == 0)
    gAscii_type = 'P';


  /* Open the input vector at level two. */
  char search_mapset[] = "";
  char *mapset = G_find_vector2(input->answer, search_mapset);
  if (!mapset)
    G_fatal_error("Cannot find vector map <%s>", input->answer);
  std::string input_name = input->answer;
  input_name = input_name.substr(0, input_name.find('@'));

  std::string output_name = output->answer;
  const std::string::size_type qualifier = output_name.find('@');
  if (qualifier != std::string::npos) {
    if (output_name.substr(qualifier + 1) != G_mapset())
      G_fatal_error("Output vector must be in the current mapset");
    output_name.resize(qualifier);
  }
  if (!gAsciiout && input_name == output_name && std::string(mapset) == G_mapset())
    G_fatal_error("Input and binary output vector names must differ");

  char ascii_element[] = "dig_ascii";
  char binary_element[] = "dig";
  if (G_find_file2(gAsciiout ? ascii_element : binary_element, output_name.data(), G_mapset()) &&
      !gOverwrite)
    G_fatal_error("Output map <%s> already exists", output_name.c_str());

  struct Map_info map = {}, binary = {};
  if (Vect_open_old(&map, input_name.data(), mapset) < 2)
    G_fatal_error("Vector map <%s> needs topology. Run v.support first.", input_name.c_str());

  /* Copy the vector header into the requested output representation. */
  FILE *ascii = nullptr;
  if (gAsciiout) {
    ascii = G_fopen_new(ascii_element, output_name.data());
    if (!ascii)
      G_fatal_error("Unable to open the ASCII output map");
    dig_write_head_ascii(ascii, &map.head);
  }
  else {
    if (Vect_open_new(&binary, output_name.data()) < 1)
      G_fatal_error("Unable to open the binary output map");
    Vect_copy_head_data(&map.head, &binary.head);
  }

  /* Keep track of visited lines and reuse the coordinate buffers. */
  std::vector<plus_t> visited(map.n_lines + 1, 0);
  struct line_pnts *points = Vect_new_line_struct();
  struct line_coords *coords = init_line_coords();
  if (!coords)
    G_fatal_error("Unable to allocate the polyline coordinates");

  /* Explicitly constrain the walk to live lines. */
  Vect_set_constraint_type(&map, LINE | AREA | DOT);
  int count = 0;
  for (plus_t line = 1; line <= map.n_lines; ++line) {
    if (visited[line] || !(map.Line[line].type & map.Constraint_type))
      continue;

    if (!reset_line_coords(coords))
      G_fatal_error("Unable to reset the polyline coordinates");

    const plus_t start = walk_back(&map, line);
    char line_type = gAscii_type;
    const plus_t length = walk_forward_and_pick_up_coords(&map, start, points, coords,
                                                          visited.data(), &line_type);
    ++count;
    if (ascii) {
      /* ASCII stores northing before easting. */
      fprintf(ascii, "%c %d\n", line_type, length);
      for (plus_t i = 0; i < length; ++i)
        fprintf(ascii, " %.8f %.8f\n", coords->y[i], coords->x[i]);
    }
    else {
      const int feature = line_type == 'A' ? AREA : line_type == 'P' ? DOT : LINE;
      if (Vect_copy_xy_to_pnts(points, coords->x, coords->y, length) < 0 ||
          Vect_write_line(&binary, feature, points) < 0)
        G_fatal_error("Unable to write a polyline to <%s>", output_name.c_str());
    }
  }

  /* Release the staging buffers and the input topology. */
  Vect_remove_constraints(&map);
  free_line_coords(coords);
  Vect_destroy_line_struct(points);
  Vect_close(&map);
  if (ascii) {
    const bool write_error = std::ferror(ascii) != 0;
    if (std::fclose(ascii) != 0 || write_error)
      G_fatal_error("Unable to finish the ASCII output map");
  }
  else if (Vect_close(&binary) < 0)
    G_fatal_error("Unable to finish the binary output map");

  /* Copy the input attributes and categories before building topology. */
  if (gCopy_atts && (input_name != output_name || std::string(mapset) != G_mapset())) {
    char attribute_element[] = "dig_att";
    char category_element[] = "dig_cats";
    copy_vector_element(attribute_element, input_name, mapset, output_name);
    copy_vector_element(category_element, input_name, mapset, output_name);
  }

  if (!gQuietly)
    fprintf(stderr, "The number of polylines in the output map is %d\n", count);
  if (gAsciiout)
    return 0;

  /* Build topology for the binary vector and honor the quiet flag. */
  std::unique_ptr<FILE, decltype(&std::fclose)> quiet_output(gQuietly ? std::tmpfile() : nullptr,
                                                           std::fclose);
  if (gQuietly && !quiet_output)
    G_fatal_error("Unable to redirect topology output");
  return run_vector_interchange("v.support", {"map=" + output_name, "option=build"},
                                 quiet_output.get());
}
