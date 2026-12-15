#include <gis/implementation.h>
#include <stdlib.h>
#include "gis.h"
#include "glocale.h"
/*
 **********************************************************************
 *
 *   G_check_for_auto_masking()
 *
 *   On first call, opens the mask file if declared and available
 *      and allocates buffer for reading mask rows.  Returns 0 for
 *      mask unset or unavailable and 1 for set and available.
 *   On second call, returns 0 or 1 as above.
 *
 *   returns:
 *      0  mask unset or unavailable
 *      1  mask set and available and ready to use
 **********************************************************************/

#include <gis/raster_state.h>

int G_check_for_auto_masking (void)
{
    struct Cell_head cellhd;
    char mask[] = "MASK";

    /* if mask is switched off (-2) return -2
       if gis_raster_state.auto_mask is not set (-1) or set (>=0) recheck the MASK */
    if (gis_raster_state.auto_mask < -1)
        return gis_raster_state.auto_mask ;

    /* if(gis_raster_state.mask_fd > 0) free(gis_raster_state.mask_buf);*/

/* look for the existence of the MASK file */
    G_unopen_cell(gis_raster_state.mask_fd);
    gis_raster_state.mask_fd = -1;
    char *mapset = G_find_cell(mask, G_mapset());
    gis_raster_state.auto_mask = mapset != nullptr;
    G_free(mapset);

    if (gis_raster_state.auto_mask <= 0)
        return 0;

/* check MASK projection/zone against current region */
    if (G_get_cellhd (mask, G_mapset(), &cellhd) >= 0)
    {
	if (cellhd.zone != G_zone() || cellhd.proj != G_projection())
	{
	    gis_raster_state.auto_mask = 0;
	    return 0;
	}
    }

    gis_raster_state.mask_fd = G_open_cell_without_mask_check (mask, G_mapset());
    if (gis_raster_state.mask_fd < 0)
    {
        gis_raster_state.auto_mask = 0;
        G_warning (_("Unable to open automatic MASK file"));
        return 0;
    }

/*    gis_raster_state.mask_buf = G_allocate_cell_buf();*/

    gis_raster_state.auto_mask = 1;

    return 1;
}

int G_suppress_masking (void)
{
    if (gis_raster_state.auto_mask > 0)
    {
	G_close_cell (gis_raster_state.mask_fd);
	/* free (gis_raster_state.mask_buf); */
	gis_raster_state.mask_fd = -1;
    }
    gis_raster_state.auto_mask = -2;

    return 0;
}

int G_unsuppress_masking (void)
{
    if (gis_raster_state.auto_mask < -1)
    {
	gis_raster_state.mask_fd = -1;
        gis_raster_state.auto_mask = -1;
        G_check_for_auto_masking ();
    }

    return 0;
}
