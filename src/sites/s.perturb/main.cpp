/*-
 * s.perturb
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
 * 0.1B <18 Feb 1994>  first version (jdm)
 * 0.2B <02 Jan 1995>  clean man page, added html page (jdm)
 * 0.3B <25 Feb 1995>  cleaned up 'gcc -Wall' warnings (jdm)
 * <13 Sept 2000>      released under GPL
 */

// s.perturb v 0.3B <25 Feb 1995>; Copyright (c) 1994-1995. James Darrell McCauley

#include <stdlib.h>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>
#include "gis.h"
#include "site.h"
#include "site_file.h"
#include "zufall.h"

int
main (int argc, char **argv)
{
  char *isiteslist, *ositeslist, *mapset, dist;
  double p1 = 0.0, p2 = 0.0, numbers[1000];
  int (*rng)(int count, double *samples) = nullptr;
  int i, verbose, seed = 0;
  int dims,cat,strs,dbls;
  Site_head shead{};

  struct Cell_head window;
  struct GModule *module;
  struct
  {
    struct Option *in, *out, *dist, *pars;
  } parm;
  struct
  {
    struct Flag *q;
  } flag;

  G_gisinit (argv[0]);

  module = G_define_module();
  module->description =
                  "Random location perturbations of GRASS sites.";

  parm.in = G_define_option ();
  parm.in->key = "input";
  parm.in->type = TYPE_STRING;
  parm.in->required = YES;
  parm.in->description = "sites to be perturbed";
  parm.in->gisprompt = "old,site_lists,sites";

  parm.out = G_define_option ();
  parm.out->key = "output";
  parm.out->type = TYPE_STRING;
  parm.out->required = YES;
  parm.out->description = "sites list to save output";
  parm.out->gisprompt = "new,site_lists,sites";

  parm.dist = G_define_option() ;
  parm.dist->key        = "distribution";
  parm.dist->type       = TYPE_STRING;
  parm.dist->required   = YES;
  parm.dist->description= "uniform or normal";

  parm.pars = G_define_option() ;
  parm.pars->key        = "parameters";
  parm.pars->type       = TYPE_DOUBLE;
  parm.pars->required   = YES;
  parm.pars->multiple   = YES;
  parm.pars->description="parameter(s) of distribution selected";

  flag.q = G_define_flag ();
  flag.q->key = 'q';
  flag.q->description = "Quiet";

  if (G_parser (argc, argv))
    exit (1);

  isiteslist = parm.in->answer;
  ositeslist = parm.out->answer;
  verbose = (!flag.q->answer);
  switch(parm.dist->answer[0])
  {
    case 'u':
    case 'U':
	rng=zufall;
        dist='U';
	break;
/*-
    case 'p':
    case 'P':
        rng=fische;
	break;
*/
    case 'n':
    case 'N':
        dist='N';
	rng=normalen;
	break;
    default :
	G_fatal_error("distribution must be normal or uniform");
	break;
  }
  if (rng == zufall) /* || rng == fische */
  {
    i=sscanf(parm.pars->answer,"%lf",&p1);
    if (i != 1 || !std::isfinite(p1) || parm.pars->answers[1])
      G_fatal_error("Invalid distribution parameters");
    else if (p1 < 0)
      G_fatal_error("maximum of uniform distribution must be >= zero");
  }
  else
  {
    if (sscanf(parm.pars->answer, "%lf,%lf", &p1, &p2) != 2 ||
        !std::isfinite(p1) || !std::isfinite(p2) || parm.pars->answers[2])
      G_fatal_error("Invalid distribution parameters");
    if (p2 < 0)
      G_fatal_error("standard deviation of normal distribution must be >= zero");
  }

  mapset = G_find_file2("site_lists", isiteslist, "");
  if (!mapset)
    G_fatal_error("Sites list [%s] not found", isiteslist);

  G_get_window(&window);
  const std::unique_ptr<FILE, decltype(&fclose)> fdisite(
      G_fopen_sites_old(isiteslist, mapset), fclose);
  if (!fdisite)
    G_fatal_error("Cannot open sites list [%s]", isiteslist);

  if (G_site_describe(fdisite.get(), &dims, &cat, &strs, &dbls) != 0)
    G_fatal_error("Cannot identify the input sites format");
  const std::unique_ptr<Site, decltype(&G_site_free_struct)> mysite(
      G_site_new_struct(cat, dims, strs, dbls), G_site_free_struct);
  if (!mysite)
    G_fatal_error("Cannot allocate sites record");

  G_site_get_head(fdisite.get(), &shead);
  const std::unique_ptr<char, decltype(&G_free)> name(shead.name, G_free);
  const std::unique_ptr<char, decltype(&G_free)> description(shead.desc, G_free);
  const std::unique_ptr<char, decltype(&G_free)> form(shead.form, G_free);
  const std::unique_ptr<char, decltype(&G_free)> labels(shead.labels, G_free);
  const std::unique_ptr<char, decltype(&G_free)> time_string(shead.stime, G_free);
  const std::unique_ptr<TimeStamp, decltype(&G_free)> time(shead.time, G_free);

  try
  {
    SiteFile output(ositeslist);
    std::string output_name = output.name();
    shead.name = output_name.data();
    if (G_site_put_head(output.stream(), &shead) != 0 ||
        fprintf(output.stream(), "#%s locations perturbed using %c(%s)\n",
                isiteslist, dist, parm.pars->answer) < 0)
      throw std::runtime_error("Cannot write sites header");
    if (verbose)
      fprintf(stderr, "Writing output ... ");

    /* Generate a bunch of random numbers */
    zufalli(&seed);
    myrng(numbers, 1000, rng, p1, p2);

    i = 0;
    int result = 0;
    while ((result = G_site_get(fdisite.get(), mysite.get())) == 0)
    {
      if (i >= 997)
      {
        /* Generate some more random numbers */
        myrng(numbers, 1000, rng, p1, p2);
        i = 0;
      }
      if (G_site_in_region(mysite.get(), &window))
      {
        mysite->east += numbers[i++];
        mysite->north += numbers[i++];
        if (G_site_put(output.stream(), mysite.get()) != 0)
          throw std::runtime_error("Cannot write perturbed site");
      }
      if (verbose)
        G_clicker();
    }
    if (result != EOF || ferror(fdisite.get()))
      throw std::runtime_error("Cannot read input sites record");

    output.publish();
    if (verbose)
      G_percent(1, 1, 1);
    return EXIT_SUCCESS;
  }
  catch (const std::exception &error)
  {
    G_warning("%s", error.what());
    return EXIT_FAILURE;
  }
}
