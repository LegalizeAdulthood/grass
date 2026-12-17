#include <cstdlib>
/************************************************************
*
*     v.sdts.dq
*
*     Usage:
*      v.sdts.dq_cmd [-f] map=name
		   [HL=name] [PA=name] [AA=name] [LC=name] [CG=name]
*
*
*     Flags:
*       -f   force overwriting existing files

*     Parameters:
*          map   vector file associated with these data quality files
*           HL   lineage (HL) data quality input file
*           PA   positional accuracy (PA) data quality input file
*           AA   attribute accuracy (AA) data quality input file
*           LC   logical consistency (LC) data quality input file
*           CG   completeness (CG) data quality input file

*
*        each specified data quality input file, if found, will be
*        copied into the dig_misc/<vector_name>/sdts_meta/

*
*
************************************************************/
#include <string.h>
#include "gis.h"
#include <filesystem>
#include <string>

#define DQ_MODULES 5
#define MAX_FILENAME 11

enum dq_module
{ lineage, position, attribute, consistency, completeness};

const char *dq_prefix[] =
{
  "HL", "PA", "AA", "LC", "CG", NULL
  };

const char *dq_name[] =
{
  "Lineage", "Positional Accuracy", "Attribute Accuracy",
  "Logical Consistency", "Completeness", NULL
  };

struct Option *opt[DQ_MODULES];
struct Flag *flag;

int
main (int argc, char *argv[])
{
  struct Option *p_opt, *map_opt;
  char errmsg[1000];
  char *mapset;
  struct GModule *module;

  G_gisinit (argv[0]);
  /* Set description */
  module              = G_define_module();
  module->description = ""\
  "Installs SDTS data quality reports.";

  map_opt = G_define_option ();
  map_opt->key		= "map";
  map_opt->description	= "vector file associated with the data quality files";
  map_opt->required	= YES;
  map_opt->type		= TYPE_STRING;
  map_opt->gisprompt	= "old, dig, vector";

  p_opt = opt[lineage] = G_define_option ();
  p_opt->key		= "HL";
  p_opt->description 	= "lineage (HL) data quality input file";
  p_opt->type 		= TYPE_STRING;

  p_opt = opt[position] = G_define_option ();
  p_opt->key		= "PA";
  p_opt->description 	= "positional accuracy (PA) data quality input file";
  p_opt->type		= TYPE_STRING;

  p_opt = opt[attribute] = G_define_option ();
  p_opt->key		= "AA";
  p_opt->description	= "attribute accuracy (AA) data quality input file";
  p_opt->type 		= TYPE_STRING;

  p_opt = opt[consistency] = G_define_option ();
  p_opt->key		= "LC";
  p_opt->description	= "logical consistency (LC) data quality input file";
  p_opt->type		= TYPE_STRING;

  p_opt = opt[completeness] = G_define_option ();
  p_opt->key		= "CG";
  p_opt->description	= "completeness (CG) data quality input file";
  p_opt->type		= TYPE_STRING;


  flag = G_define_flag ();
  flag->key		= 'f';
  flag->description	= "force overwriting existing files";


    if (G_parser (argc, argv))
      exit (-1);


    if ((mapset = G_find_vector (map_opt->answer, "")) == NULL)
    {
      sprintf (errmsg, "Could not find Vector file %s\n", map_opt->answer);
      G_fatal_error("%s", errmsg);
    }

    if (strcmp (mapset, G_mapset()) != 0)
    {
        sprintf (errmsg, "Currently, only files proper to your mapset can be part of an SDTS transfer.\n   DQ reports for <%s> in <%s> cannot be exported.\n", map_opt->answer, mapset);
        G_fatal_error("%s", errmsg);
    }

    const std::filesystem::path directory = std::filesystem::path(G_location_path()) /
        G_mapset() / "dig_misc" / map_opt->answer / "sdts_meta";
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error)
        G_fatal_error("Cannot create data quality directory: %s", error.message().c_str());

    int status = 0;
    for (int i = lineage; i <= completeness; ++i) {
        const char *filename = opt[i]->answer;
        if (!filename) /* file name was given on command line */
            continue;
        if (!std::filesystem::is_regular_file(filename)) {
            fprintf(stderr, "'%s' is an invalid file.\n", filename);
            status = 1;
            continue;
        }

        /* DQ filenames = 2-char prefix + '_' + vector_name; e.g. "HL_streams". */
        const std::filesystem::path target = directory /
            (std::string(dq_prefix[i]) + '_' + std::string(map_opt->answer).substr(0, MAX_FILENAME));
        if (!flag->answer && std::filesystem::exists(target)) {
            fprintf(stderr, "%s Data Quality file already exists. Use -f to replace it.\n",
                    dq_name[i]);
            status = 1;
            continue;
        }
        if (!std::filesystem::copy_file(filename, target,
                flag->answer ? std::filesystem::copy_options::overwrite_existing :
                               std::filesystem::copy_options::none, error)) {
            fprintf(stderr, "Cannot install %s data quality file: %s\n",
                    dq_name[i], error.message().c_str());
            status = 1;
            continue;
        }
        fprintf(stderr, "%s Data Quality file for <%s> installed.\n",
                dq_name[i], map_opt->answer);
    }
    return status;
}
