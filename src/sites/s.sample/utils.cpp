/*
 * Copyright (C) 1994. James Darrell McCauley.  (darrell@mccauley-usa.com)
 * 	                                        http://mccauley-usa.com/
 *
 * This program is free software under the GPL (>=v2)
 * Read the file GPL.TXT coming with GRASS for details.
 */

#include "methods.h"

#include <cmath>
#include <cstring>
#include <limits>
#include <string>

FILE *opensites(const char *basename, int i, const char *ext)

{
  FILE *fd;
  std::string filename = std::string(basename) + "-" + ext + "." + std::to_string(i);
  fd = G_fopen_sites_new(filename.data());
  if (fd == NULL)
  {
    G_fatal_error("%s cannot create sites file [%s]", G_program_name(), filename.c_str());
  }
  fprintf (fd, "name|%s\n", filename.c_str());
  fprintf (fd, "desc|%s partition\n", ext);
  return fd;
}


double scancatlabel(const char *str)
{
  double val = 0.0;

  if (std::strcmp(str, "no data") != 0)
  {
    if (sscanf(str, "%lf", &val) != 1)
      G_warning("Non-numeric raster category label. Using zero.");
  }
  else
  {
    G_warning("\"no data\" label found; setting to zero");
    val=0.0;
  }

  return val;
}



double site_raster_value(DCELL value, Categories &cats, bool use_description)
{
    if (G_is_d_null_value(&value))
        return 0.0;
    if (use_description)
    {
        if (!std::isfinite(value) || value < std::numeric_limits<CELL>::min() ||
            value > std::numeric_limits<CELL>::max())
            G_fatal_error("Raster sample is outside the category range");
        return scancatlabel(G_get_cat(static_cast<CELL>(value), &cats));
    }
    return value;
}
