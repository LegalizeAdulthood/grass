/*-
 * s.sample - GRASS program to sample a raster file at site locations.
 * Copyright (C) 1994. James Darrell McCauley.
 *
 * Author: James Darrell McCauley darrell@mccauley-usa.com
 * 	                          http://mccauley-usa.com/
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * Modification History:
 * <04 Jan 1994> - began coding (jdm)
 * <06 Jan 1994> - announced version 0.1B on pasture.ecn.purdue.edu (jdm)
 * <21 Jan 1994> - changed wording on help screen. Revised to 0.2B (jdm)
 * <24 Jan 1994> - got rid of diagnostic messages. Revised to 0.3B (jdm)
 * ?? Revised to 0.4B (jdm)
 * <19 Dec 1994> - fixed bug in readsites, added html. Revised to 0.5B (jdm)
 * <02 Jan 1995> - cleaned Gmakefile, man page, html.
 *                 fixed memory error in bilinear and cubic 0.6B (jdm)
 * <25 Feb 1995> - cleaned 'gcc -Wall' warnings 0.7B (jdm)
 * <15 Jun 1995> - fixed pointer error for G_{col,row}_to_{easting,northing}.
 *                 0.8B (jdm)
 * <13 Sep 2000> - released under GPL
 *
 */

// s.sample v 0.8B <15 Jun 1995>; Copyright (c) 1994-1995. James Darrell McCauley

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include "gis.h"
#include "site.h"
#include "methods.h"
#include "site_file.h"

static const char *const methodnames[NMETHODS+1] = {
        "(undefined)",
        "Nearest Cell",
        "Bilinear Interpolation",
        "Cubic Convolution Interpolation" };

int main(int argc, char **argv)
{
  char *isiteslist, *ositeslist, *raster, *mapset;
  double scale = 1.0;
  int b, c, verbose, sfield, sindex;
  int method = 0;    /* one of NEAREST, BILINEAR, or CUBIC */
  int usesitecat, usecelldesc, dodiff; /* indicator variables */
  int fdrast;    /* file descriptor for raster file is int */
  Cell_head window{};
  GModule *module;
  Categories cats{};
  RASTER_MAP_TYPE map_type = -1;
  int strs, dbls, dims;
  struct
  {
    struct Option *input, *output, *rast, *z, *sfield, *sindex;
  } parm;
  struct
  {
    struct Flag *B, *C, *l, *q;
  } flag;

  G_gisinit (argv[0]);

  module = G_define_module();
  module->description =
                  "Sample a raster file at site locations.";

  parm.input = G_define_option ();
  parm.input->key = "input";
  parm.input->type = TYPE_STRING;
  parm.input->required = YES;
  parm.input->description = "sites list defining sample points";
  parm.input->gisprompt = "old,site_lists,sites";

  parm.sfield = G_define_option();
  parm.sfield->key = "attr";
  parm.sfield->type = TYPE_STRING;
  parm.sfield->required = NO;
  parm.sfield->description = "Calculate difference between site attribute and "
	  "cell value";
  parm.sfield->options = "none,cat,dim,decimal";
  parm.sfield->answer  = "none";

  parm.sindex = G_define_option();
  parm.sindex->key = "field";
  parm.sindex->type = TYPE_INTEGER;
  parm.sindex->required = NO;
  parm.sindex->description = "Site attribute field for dim or decimal fields";
  parm.sindex->answer = "1";

  parm.output = G_define_option ();
  parm.output->key = "output";
  parm.output->type = TYPE_STRING;
  parm.output->required = NO;
  parm.output->description = "sites list to store differences";
  parm.output->gisprompt = "new,site_lists,sites";

  parm.rast = G_define_option ();
  parm.rast->key = "rast";
  parm.rast->type = TYPE_STRING;
  parm.rast->required = YES;
  parm.rast->description = "raster file to be sampled";
  parm.rast->gisprompt = "old,cell,raster";

  parm.z = G_define_option ();
  parm.z->key = "z";
  parm.z->type = TYPE_DOUBLE;
  parm.z->required = NO;
  parm.z->description = "raster scaling factor";
  parm.z->options = NULL;

  flag.B = G_define_flag ();
  flag.B->key = 'B';
  flag.B->description = "Bilinear interpolation [default is nearest neighbor]";

  flag.C = G_define_flag ();
  flag.C->key = 'C';
  flag.C->description = "Cubic convolution interpolation [default is nearest neighbor]";

  flag.l = G_define_flag ();
  flag.l->key = 'l';
  flag.l->description = "Use raster category labels (instead of category values)";

  flag.q = G_define_flag ();
  flag.q->key = 'q';
  flag.q->description = "Quiet";

  if (G_parser (argc, argv))
    exit (1);

  isiteslist=parm.input->answer;
  ositeslist=parm.output->answer;
  raster=parm.rast->answer;
  if (parm.z->answer == NULL)
    scale = 1.0;
  else
    sscanf (parm.z->answer, "%lf", &scale);
  if (!std::isfinite(scale))
    G_fatal_error("Raster scale must be finite");
  if (!scale)
    scale = 1.0;

  b = (flag.B->answer == (char)NULL) ? 0 : 1;
  c = (flag.C->answer == (char)NULL) ? 0 : 1;
  if (b || c)
  {
    if (c)
      method = CUBIC;
    if (b)
      method = BILINEAR;
    if (b && c)
      G_warning ("Flags -B & -C mutually exclusive. Bilinear method used.");
  }
  else
    method = NEAREST;

#ifdef DEBUG
  G_warning("Nearest forced");
  method = NEAREST;
#endif

  dodiff = usesitecat = 0;
  if (strncmp(parm.sfield->answer, "none", 4) == 0)
    sfield = SITE_COL_NUL;
  else if (strncmp(parm.sfield->answer, "dim", 3) == 0) {
    dodiff = 1;
    sfield = SITE_COL_DIM;
  }
  else if (strncmp(parm.sfield->answer, "cat", 3) == 0) {
    sfield = SITE_COL_NUL;
    usesitecat = 1;
    dodiff = 1;
  }
  else if (strncmp(parm.sfield->answer, "decimal", 7) == 0) {
    sfield = SITE_COL_DBL;
    dodiff = 1;
  }
  else { /* G_parser() shouldn't let this happen */
    G_fatal_error("%s: Unknown attribute type %s", G_program_name(),
        parm.sfield->answer);
  }

  if (sfield == SITE_COL_DBL || sfield == SITE_COL_DIM) {
    sindex = atoi(parm.sindex->answer);
    if (sfield == SITE_COL_DIM) {
      if (sindex < 3)
        G_fatal_error("%s: Site dimension attribute must be greater than 2",
            G_program_name());
      sindex -= 2;
    }
    else if (sfield == SITE_COL_DBL) {
      if (sindex < 1)
        G_fatal_error("%s: Site decimal attribute must be greater than 0",
            G_program_name());
    }
  }
  else
    sindex = -1;

  usecelldesc = (flag.l->answer == (char)NULL) ? 0 : 1;
  verbose = (flag.q->answer == (char)NULL) ? 1 : 0;

  G_get_window (&window);

  mapset = G_find_file2("site_lists", isiteslist, "");
  if (!mapset)
    G_fatal_error("Sites list [%s] not found", isiteslist);
  const std::unique_ptr<FILE, decltype(&fclose)> fdisite(
      G_fopen_sites_old(isiteslist, mapset), fclose);
  if (!fdisite)
    G_fatal_error("Cannot open sites list [%s]", isiteslist);

  /* mapset may be different for rast, input, and output */
  mapset = G_find_cell2(raster, "");
  if (!mapset)
    G_fatal_error("Raster [%s] not found", raster);
  if ((fdrast = G_open_cell_old(raster, mapset)) < 0)
    G_fatal_error("Cannot open raster [%s]", raster);

  const std::unique_ptr<Categories, decltype(&G_free_cats)> categories(
      usecelldesc ? &cats : nullptr, G_free_cats);
  if (usecelldesc && G_read_cats(raster, mapset, &cats) < 0)
    G_fatal_error("Cannot open category file for [%s]", raster);

  if (G_site_describe(fdisite.get(), &dims, &map_type, &strs, &dbls) != 0)
    G_fatal_error("Cannot identify the source sites format");
  if ((sfield == SITE_COL_DIM && sindex > dims - 2) ||
      (sfield == SITE_COL_DBL && sindex > dbls))
    G_fatal_error("Site attribute index out of range");

  const std::unique_ptr<Site, decltype(&G_site_free_struct)> input_site(
      G_site_new_struct(map_type, dims, strs, dbls), G_site_free_struct);
  const std::unique_ptr<Site, decltype(&G_site_free_struct)> outSite(
      G_site_new_struct(map_type, 2, 0, 1), G_site_free_struct);
  if (!input_site || !outSite)
    G_fatal_error("Unable to allocate sites records");

  const int footprint = method == CUBIC ? 4 : method == BILINEAR ? 2 : 1;
  if (window.rows < footprint || window.cols < footprint)
    G_fatal_error("%s requires at least %d rows and columns", methodnames[method], footprint);

  try
  {
    std::unique_ptr<SiteFile> output_list;
    FILE *fdosite = stdout;
    if (ositeslist)
    {
      output_list = std::make_unique<SiteFile>(ositeslist);
      fdosite = output_list->stream();
      const std::string source = std::string(raster) + "[rast]";
      const std::string points = std::string(isiteslist) + "[sites]";
      const std::string description = (dodiff ? "error:" + source + "-" + points :
                                               source + " sampled at " + points) +
                                      " by " + methodnames[method];
      output_list->write_header(description, nullptr);
    }
    if (verbose)
      fprintf(stderr, "Checking sites ...\n");

    int sequence = 0;
    int result = 0;
    while ((result = G_site_get(fdisite.get(), input_site.get())) == 0)
    {
      if (!G_site_in_region(input_site.get(), &window))
        continue;

      ++sequence;
      /* Set output Site east & north and cat (if any) */
      outSite->east = input_site->east;
      outSite->north = input_site->north;
      outSite->cattype = input_site->cattype;
      double source_category = 0;
      switch(input_site->cattype)
      {
        case CELL_TYPE: source_category = outSite->ccat = input_site->ccat; break;
        case FCELL_TYPE: source_category = outSite->fcat = input_site->fcat; break;
        case DCELL_TYPE: source_category = outSite->dcat = input_site->dcat; break;
        default: /* No cattype, use the site sequence. */
          outSite->cattype = CELL_TYPE;
          outSite->ccat = sequence;
          if (usesitecat)
            throw std::runtime_error("Input site has no category for the difference");
      }

      /* find predicted value */
      using Sample = double (*)(int fd, Cell_head window, Categories &cats,
                                double north, double east, int usedesc);
      const Sample sample = method == CUBIC ? cubic : method == BILINEAR ? bilinear : nearest;
      const double predicted = scale *
          sample(fdrast, window, cats, input_site->north, input_site->east, usecelldesc);

      /* find actual value */
      double actual = 0.0;
      if (usesitecat)
        actual = source_category;
      else if (sfield == SITE_COL_DIM)
        actual = input_site->dim[sindex - 1];
      else if (sfield == SITE_COL_DBL)
        actual = input_site->dbl_att[sindex - 1];
      outSite->dbl_att[0] = predicted - actual;
      if (G_site_put(fdosite, outSite.get()) != 0 || ferror(fdosite))
        throw std::runtime_error("Cannot write sampled site");
    }
    if (result != EOF || ferror(fdisite.get()))
      throw std::runtime_error("Cannot read input sites record");
    if (output_list)
      output_list->publish();
    else if (fflush(stdout) == EOF)
      throw std::runtime_error("Cannot flush sampled sites");
  }
  catch (const std::exception &error)
  {
    G_close_cell(fdrast);
    G_warning("%s", error.what());
    return EXIT_FAILURE;
  }

  G_close_cell(fdrast);
  return EXIT_SUCCESS;
}
