/*
 * $Id$
 *
 ****************************************************************************
 *
 * MODULE:       m.datum.shift
 * AUTHOR(S):    Michael Shapiro, CERL
 *               Andreas Lange - andreas.lange@rhein-main.de
 * PURPOSE:      create a list of all available map datums
 * COPYRIGHT:    (C) 2000 by the GRASS Development Team
 *
 *               This program is free software under the GNU General Public
 *               License (>=v2). Read the file COPYING that comes with GRASS
 *               for details.
 *
 *****************************************************************************/

#include <string>

#include "gis.h"
#include "CC.h"

char *datum_list(void)
{
    std::string list;
    for (int index = 0; const char *name = CC_datum_name(index); index++)
    {
        if (!list.empty())
            list += ',';
        list += name;
    }
    return G_store(list.c_str());
}
