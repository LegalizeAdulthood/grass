/**********************************************************************
 *
 * G_init_colors (colors)
 *      struct Colors *colors         structure to hold color info
 *
 * Initializes the color structure for subsequent calls to G_add_color_rule()
 *********************************************************************/

#include "gis.h"


/*!
 * \brief initialize color structure
 *
 * The <b>colors</b> structure is initialized for subsequent calls
 * to <i>G_add_color_rule</i> and<i>G_set_color.</i>
 *
 *  \param colors
 *  \return int
 */

int G_init_colors (struct Colors *colors)
{
    *colors = {};
    colors->cmax = colors->fixed.max = colors->modular.max = -1;

    return 0;
}
