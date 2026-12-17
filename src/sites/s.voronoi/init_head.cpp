#include "site_sweep.h"

void initialize_sweep_header(dig_head &header, const Cell_head &region)
{
    /* Calculate today's date and determine the user's name. */
    G_strncpy(header.organization, "US Army Const. Eng. Rsch. Lab",
              sizeof(header.organization) - 1);
    G_strncpy(header.date, G_date(), sizeof(header.date) - 1);
    G_strncpy(header.your_name, G_whoami(), sizeof(header.your_name) - 1);
    header.map_name[0] = '\0';
    header.source_date[0] = '\0';
    header.line_3[0] = '\0';
    header.orig_scale = 1;
    header.plani_zone = 0;
    header.digit_thresh = 0.0;
    header.map_thresh = 0.0;

    /* Load the working region into the digit header. */
    header.W = region.west;
    header.E = region.east;
    header.S = region.south;
    header.N = region.north;
}
