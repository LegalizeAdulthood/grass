/**
****************************************************************************
*
* MODULE:       s.mask
*
* AUTHOR(S):    Eric G. Miller <egm2@jps.net>
*
* PURPOSE:      Filter a sites lists via a raster mask.  That is, the site
*               must fall within the region, and it must fall within a
*               non-NULL cell.  The region is the current region by default,
*               but may use the raster's region via a flag.
*
* COPYRIGHT:    (C) 2002 by the GRASS Development Team
*
*               This program is free software under the GNU General Public
*               License (>=v2). Read the file COPYING that comes with GRASS
*               for details.
*
*****************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <stdexcept>
#include <string>
#include "gis.h"
#include "site.h"
#include "site_file.h"

int
main (int argc, char *argv[])
{
    struct GModule *module;
    struct Flag    *rflag;
    struct Option  *input, *output, *raster;
    char *mapset_in, *mapset_cur, *mapset_rast;
    char *errmsg;
    struct Cell_head window;
    int  rastfd;
    int row, col;
    RASTER_MAP_TYPE maptype, sitetype;
    void *vptr;
    size_t cellsize;
    int ndims, ndbls, nstrs;
    Site_head header{};
    TimeStamp timestamp{};
    int stotal = 0, skept = 0;
    int error;

    G_gisinit(argv[0]);

    module                  = G_define_module();
    module->description     =
        "Filter sites using a raster mask";

    rflag                   = G_define_flag();
    rflag->key              = 'r';
    rflag->description      = "Use raster's region vs. current region";

    input                   = G_define_option();
    input->key              = "input";
    input->description      = "Name of sites file to filter";
    input->required         = YES;
    input->type             = TYPE_STRING;
    input->gisprompt        = "old,site_lists,sites";

    output                  = G_define_option();
    output->key             = "output";
    output->description     = "Name of resulting sites file";
    output->required        = YES;
    output->type            = TYPE_STRING;
    output->gisprompt       = "new,site_lists,sites";

    raster                  = G_define_option();
    raster->key             = "raster";
    raster->description     = "Name of raster for mask";
    raster->required        = YES;
    raster->type            = TYPE_STRING;
    raster->gisprompt       = "old,cell,raster";

    if (G_parser(argc,argv))
        exit (EXIT_FAILURE);

    mapset_in   = G_find_file ("site_lists", input->answer, "");
    if (!mapset_in)
        G_fatal_error ("sites %s not found", input->answer);

    if (G_legal_filename (output->answer) != 1)
        G_fatal_error ("bad output name %s", output->answer);

    mapset_cur  = G_mapset();
    if (G_find_file ("site_lists", output->answer, mapset_cur))
        G_fatal_error ("output sites %s exists", output->answer);

    mapset_rast = G_find_cell (raster->answer, "");
    if (!mapset_rast)
        G_fatal_error ("raster %s not found", raster->answer);

    const std::unique_ptr<FILE, decltype(&fclose)> ifpsites(
        G_sites_open_old(input->answer, mapset_in), fclose);
    if (!ifpsites)
        G_fatal_error("opening %s", input->answer);

    if (rflag->answer)
    {
        if (G_get_cellhd (raster->answer, mapset_rast, &window) != 0)
            G_fatal_error ("getting raster region");
        errmsg = G_adjust_Cell_head (&window, YES, YES);
        if (errmsg)
            G_fatal_error ("%s", errmsg);
    }
    else
    {
        G_get_window (&window);
    }

    G_set_window (&window);

    if ((rastfd = G_open_cell_old (raster->answer, mapset_rast)) < 0)
        G_fatal_error ("opening raster %s", raster->answer);

    maptype = G_raster_map_type (raster->answer, mapset_rast);
    const std::unique_ptr<void, decltype(&G_free)> rastbuf(
        G_allocate_raster_buf(maptype), G_free);
    cellsize = G_raster_size (maptype);

    switch (G_site_describe(ifpsites.get(), &ndims, &sitetype, &nstrs, &ndbls))
    {
        case 0:
            break;
        case 1:
            G_fatal_error ("premature EOF on input sites");
            break;
        case 2:
            G_fatal_error ("couldn't get input sites format");
            break;
        default:
            G_fatal_error ("G_site_describe() returned unknown error code");
            break;
    }

    const std::unique_ptr<Site, decltype(&G_site_free_struct)> theSite(
        G_site_new_struct(sitetype, ndims, nstrs, ndbls), G_site_free_struct);
    if (!theSite)
        G_fatal_error ("allocating sites structure");

    G_site_get_head(ifpsites.get(), &header);
    const std::unique_ptr<char, decltype(&G_free)> old_name(header.name, G_free);
    const std::unique_ptr<char, decltype(&G_free)> old_description(header.desc, G_free);
    const std::unique_ptr<char, decltype(&G_free)> form(header.form, G_free);
    const std::unique_ptr<char, decltype(&G_free)> labels(header.labels, G_free);
    const std::unique_ptr<char, decltype(&G_free)> time_string(header.stime, G_free);
    const std::unique_ptr<TimeStamp, decltype(&G_free)> old_time(header.time, G_free);
    std::string name(output->answer);
    std::string description = std::string(rflag->answer ? "s.mask -r" : "s.mask") +
        " input=" + input->answer + " output=" + name + " raster=" + raster->answer;
    header.name = name.data();
    header.desc = description.data();
    if (!header.time)
    {
        DateTime now{};
        datetime_get_local_time(&now);
        G_set_timestamp(&timestamp, &now);
        header.time = &timestamp;
    }

    try
    {
        SiteFile filtered(name);
        if (G_site_put_head(filtered.stream(), &header) != 0)
            throw std::runtime_error("Cannot write output sites header");
        /* process loop */
        while ((error = G_site_get(ifpsites.get(), theSite.get())) == 0)
        {
            ++stotal;
            if (!G_site_in_region(theSite.get(), &window))
                continue;

            row = static_cast<int>(G_northing_to_row(theSite->north, &window));
            col = static_cast<int>(G_easting_to_col(theSite->east, &window));
            if (row < 0 || row >= window.rows || col < 0 || col >= window.cols)
                continue;

            if (G_get_raster_row(rastfd, rastbuf.get(), row, maptype) < 0)
                throw std::runtime_error("Cannot read mask raster row");
            vptr = G_incr_void_ptr(rastbuf.get(), col * cellsize);
            if (!G_is_null_value(vptr, maptype))
            {
                ++skept;
                if (G_site_put(filtered.stream(), theSite.get()) != 0)
                    throw std::runtime_error("Cannot write filtered site");
            }
        }

        if (error != EOF || ferror(ifpsites.get()))
            throw std::runtime_error("Cannot read input sites record");
        filtered.publish();
    }
    catch (const std::exception &error_message)
    {
        G_close_cell(rastfd);
        G_warning("%s", error_message.what());
        return EXIT_FAILURE;
    }

    G_close_cell(rastfd);
    fprintf(stdout, "Total: %d, Output: %d\n", stotal, skept);
    return EXIT_SUCCESS;
}
