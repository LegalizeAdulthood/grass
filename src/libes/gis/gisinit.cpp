/**********************************************************************
 *
 *   G_gisinit(pgm)
 *      char *pgm        Name to be associated with current program
 *
 *  Does some program initialization.  Read comments in this file
 *  for details.
 **********************************************************************/

#include <gis/implementation.h>
#include <chrono>
#include <cstdlib>
#include <thread>
#include <gis/gis_fd.h>
#include "gis.h"
#include <gis/gis_paths.h>
#include <gis/raster_state.h>
#include "glocale.h"

struct gis_raster_state gis_raster_state ;
static int initialized = 0;
static void gisinit();

CELL CELL_NODATA; /* defined in gis.h */


/*!
 * \brief initialize gis library
 *
 * This routine reads the user's GRASS environment file into memory and makes sure
 * that the user has selected a valid database and mapset. It also initializes
 * hidden variables used by other routines. If the user's database information is
 * invalid, an error message is printed and the module exits.  The
 * <b>program_name</b> is stored for later recall by
 * <i>G_program_name.</i> It is recommended that argv[0] be used for the
 * <b>program_name:</b>
 *
 *  \param program_name
 *  \return int
 */

int G_gisinit(char *program)
{
    G_set_program_name(program);
    CELL_NODATA = 0; /* 0 for the moment */

    /* Make sure location and mapset are set. */
    gis_location_path();
    char *mapset = G_mapset();
    switch (G_mapset_permissions(mapset))
    {
    case 1:
        break;
    case 0:
        G_fatal_error(_("MAPSET %s - permission denied"), mapset);
        return -1;
    default:
        G_fatal_error(_("MAPSET %s not found"), mapset);
        return -1;
    }

    gisinit();
    return 0;
}

int G_no_gisinit(void)
{
    gisinit();
    return 0;
}

int G_check_gisinit(void)
{
    if (initialized)
        return 1;
    fprintf(stderr, _("\7ERROR: System not initialized. Programmer forgot to call G_gisinit()\n"));
    std::this_thread::sleep_for(std::chrono::seconds(3));
    std::exit(EXIT_FAILURE);
}

static void gisinit()
{
    if (initialized)
        return;

    /* Mark the window unset and start with no histograms. */
    grass_window_set = 0;
    gis_raster_state = {};

    /* Mark all cell files closed. All shared raster buffers start empty. */
    for (struct fileinfo &file : gis_raster_state.fileinfo)
        file.open_mode = -1;

    /* The mask buffer is always allocated, even before the window is read. */
    G_reserve_mask_buffer();

    /* Default to writing floating-point maps in single precision. */
    gis_raster_state.fp_type = FCELL_TYPE;
    gis_raster_state.fp_nbytes = XDR_FLOAT_NBYTES;

    /* Set masking state to unknown and initialize the embedded NULL values. */
    gis_raster_state.mask_fd = -1;
    gis_raster_state.auto_mask = -1;
    G_init_null_patterns();

#ifdef HAVE_IO_H
    _umask(022);
#elif defined(HAVE_UNISTD_H)
    umask(022);
#endif
    initialized = 1;
}
