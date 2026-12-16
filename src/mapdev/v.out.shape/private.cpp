/******************************************************************************
 * private.c
 * static storage locations for parameters.

 * @Copyright David D.Gray <ddgray@armadce.demon.co.uk>`
 * 1st. Jul. 2000
 * Last updated 1st. Jul. 2000
 *

 * This file is part of GRASS GIS. It is free software. You can 
 * redistribute it and/or modify it under the terms of 
 * the GNU General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option)
 * any later version.

 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 ******************************************************************************/

#include <stdlib.h>
#include <string>
#include "gis.h"
#include "Vect.h"
#include <shapefil.h>
#include "local_structs.h"
#include "local_proto.h"

/* Set or get the value of a filename */
static std::string logfile;

void set_logfile(const char *filename)
{
    /* Set the filename used by the polygon exporter. */
    logfile = filename;
}

const char *get_logfile()
{
    return logfile.c_str();
}
