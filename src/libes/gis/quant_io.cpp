/**********************************************************************
 *
 *  int
 *  G_internal_quant_import (name, mapset, quant)
 *
 *      char *name;
 *      char *mapset;
 *      struct Quant *quant;
 *
 *  reads quantization rules for "name" in "mapset" and stores them
 *  in the quantization structure "quant". If the map is in another
 *  mapset, first checks for quant2 table for this map in current
 *  mapset.
 *
 *  returns: -2 if raster map is of type integer.
 *           -1 if the map qualifier disagrees with the mapset.
 *            0 if quantization file does not exist, or the file is empty,
 *            1 if non-empty quantization file exists.
 *                 read.
 *
 *  note: in the case of negative return value, the result of using the
 *        quantization structure is not defined.
 *        in case of return value 0, calls to G_quant_perform_d ()
 *        and G_quant_perform_f () return NO_DATA (see description of
 *        G_quant_perform_d () for more details). in case of
 *        historical return values 2 and 3, a rule was derived from the ranges.
 *        The integer range for a floating map is now defined by its rules.
 *
 *  note: use G_quant_init () to allocate and initialize the quantization
 *        staructure quant before the first usage of G_quant_import ().
 *
 *  note: this function uses G_quant_free () to clear all previously
 *        stored rules in quant.
 *
 **********************************************************************
 *
 *  int
 *  G_quant_export (name, mapset, quant)
 *
 *     char *name, *mapset;
 *     struct Quant *quant;
 *
 *  writes the quantization rules stored in "quant" for "name" . if the
 *  mapset is the same as the current mapset, the quant file is created
 *  in cell_misc/name directory, otherwise it is created in quant2/mapset
 *  directory, much like writing colors for map in another mapset.
 *  The rules are written in decreasing order
 *  of priority (i.e. rules added earlier are written later).
 *
 *  returns: -1 if the name or mapset is invalid, or writing fails.
 *            1 otherwise.
 *
 *  note: if no rules are defined an empty file is created.
 *
 **********************************************************************/

/*--------------------------------------------------------------------------*/

#include <gis/implementation.h>
#include "gis.h"
#include "glocale.h"
#include <cstring>
#include <gis/gis_paths.h>
#include <gis/raster_metadata.h>

/*--------------------------------------------------------------------------*/

#define QUANT_FILE_NAME "f_quant"

/*--------------------------------------------------------------------------*/

static int quant_parse_file(FILE *file, struct Quant *quant);

static bool read_quant_file(FILE *file, struct Quant *quant)
{
    const bool parsed = quant_parse_file(file, quant) != 0;
    const bool read_ok = !ferror(file);
    const int close_status = fclose(file);
    if (parsed && read_ok && close_status == 0)
        return true;

    G_quant_free(quant);
    G_quant_init(quant);
    return false;
}

/*--------------------------------------------------------------------------*/

int G_internal_quant_import(char *name, char *mapset, struct Quant *quant)
{
    G_quant_free(quant);
    G_quant_init(quant);

    if (!gis_raster_mapset_matches(name, mapset))
        return -1;
    const std::string owner = gis_find_raster_mapset(name, mapset);
    if (owner.empty())
        return 0;
    if (gis_raster_map_type(name, owner.c_str()) == CELL_TYPE)
    {
        G_warning("G_internal_quant_import: attempt to open quantization table for CELL_TYPE file [%s] in mapset {%s}",
                  name, owner.c_str());
        return -2;
    }

    // First check for quant2/mapset/name in the current mapset.
    const std::string override_element = "quant2/" + owner;
    if (FILE *file = gis_open_mapset_file(override_element.c_str(), name, G_mapset()))
        if (read_quant_file(file, quant))
            return 1;

    // Then try the raster's own cell_misc/name/f_quant file.
    // The integer range for a floating-point raster is defined by its
    // quant rules, so there is no fallback that derives a rule from it.
    const std::string element = gis_raster_misc(name);
    const char *error = "missing";
    if (FILE *file = gis_open_mapset_file(element.c_str(), QUANT_FILE_NAME, owner.c_str()))
    {
        if (read_quant_file(file, quant))
            return 1;
        error = "empty";
    }

    G_warning(_("quantization file [%s] in mapset [%s] %s"), name, owner.c_str(), error);
    return 0;
}

/*--------------------------------------------------------------------------*/

/* parse input lines with the following formats
 *
 *   d_high:d_low:c_high:c_low
 *   d_high:d_low:c_val          (i.e. c_high == c_low)
 *   *:d_val:c_val               (interval [inf, d_val])  (**)
 *   d_val:*:c_val               (interval [d_val, inf])  (**)
 *
 *   all other lines are ignored
 *
 *  (**) only the first appearances in the file are considered.
 *
 */

/*--------------------------------------------------------------------------*/

static int quant_parse_file (FILE *fd, struct Quant *quant)
{
  CELL cLow, cHigh;
  DCELL dLow, dHigh;
  char buf[1024];
  int foundNegInf = 0, foundPosInf = 0;

  while (fgets (buf, sizeof (buf), fd))
  {
    if(strncmp(buf, "truncate", 8) == 0)
    {
	quant->truncate_only = 1;
	return 1;
    }
    if(strncmp(buf, "round", 5) == 0)
    {
	quant->round_only = 1;
	return 1;
    }
    switch (sscanf (buf, "%lf:%lf:%d:%d", &dLow, &dHigh, &cLow, &cHigh)) {
      case 3: G_quant_add_rule (quant, dLow, dHigh, cLow, cLow); break;
      case 4: G_quant_add_rule (quant, dLow, dHigh, cLow, cHigh); break;
      default:
	switch (sscanf (buf, "*:%lf:%d", &dLow, &cLow)) {
	  case 2:
	    if (! foundNegInf) {
	      G_quant_set_neg_infinite_rule (quant, dLow, cLow);
	      foundNegInf = 1;
	    }
	    break;
	  default:
	    switch (sscanf (buf, "%lf:*:%d", &dLow, &cLow)) {
	      case 2:
	        if (! foundPosInf) {
		  G_quant_set_pos_infinite_rule (quant, dLow, cLow);
		  foundPosInf = 1;
		}
		break;
	      default: continue;	/* other lines are ignored */
	    }
	}
    }
  }

  if (G_quant_nof_rules (quant) > 0) G_quant_reverse_rule_order (quant);

  return ((G_quant_nof_rules (quant) > 0) ||
	  (G_quant_get_neg_infinite_rule (quant, &dLow, &cLow) > 0) ||
	  (G_quant_get_pos_infinite_rule (quant, &dLow, &cLow) > 0));
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/

static void
quant_write(FILE *fd, struct Quant *quant)
{
  DCELL dLow, dHigh;
  CELL cLow, cHigh;
  int i;

  if(quant->truncate_only)
  {
    fprintf (fd, "truncate");
    return;
  }
  if(quant->round_only)
  {
    fprintf (fd, "round");
    return;
  }
  if (G_quant_get_neg_infinite_rule (quant, &dLow, &cLow) > 0)
    fprintf (fd, "*:%.20g:%d\n", dLow, cLow);

  if (G_quant_get_pos_infinite_rule (quant, &dLow, &cLow) > 0)
    fprintf (fd, "%.20g:*:%d\n", dLow, cLow);

  for (i = G_quant_nof_rules (quant) - 1; i >= 0; i--) {
    G_quant_get_ith_rule (quant, i, &dLow, &dHigh, &cLow, &cHigh);
    fprintf (fd, "%.20g:%.20g:%d", dLow, dHigh, cLow);
    if (cLow != cHigh) fprintf (fd, ":%d", cHigh);
    fprintf (fd, "\n");
  }
}

/*--------------------------------------------------------------------------*/

int G_quant_export(char *name, char *mapset, struct Quant *quant)
{
    const char *current = G_mapset();
    std::string owner = mapset && *mapset ? mapset : current;
    const std::string filename = gis_raster_name(name, owner.c_str());
    if (filename.empty() || G_legal_filename(owner.data()) == -1)
        return -1;

    const bool local = owner == current;
    const std::string element = local ? gis_raster_misc(filename.c_str()) :
                                       "quant2/" + owner;
    const char *leaf = local ? QUANT_FILE_NAME : filename.c_str();
    FILE *file = gis_create_mapset_file(element.c_str(), leaf);
    if (!file)
        return -1;

    quant_write(file, quant);
    const bool written = !ferror(file);
    const int close_status = fclose(file);
    if (written && close_status == 0)
        return 1;

    std::remove(gis_file_path(element.c_str(), leaf, current).c_str());
    return -1;
}

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
