#include <gis/implementation.h>
#include <stdlib.h>
#include "gis.h"


/*!
 * \brief free color structure memory
 *
 * The dynamically allocated memory associated with the <b>colors</b>
 * structure is freed.
 * <b>Note.</b> This routine may be used after <i>G_read_colors</i> as
 * well as after <i>G_init_colors.</i>
 *
 *  \param colors
 *  \return int
 */

int G_free_colors (
    struct Colors *colors)
{
    G_color_reset (colors);
    G_init_colors (colors);

    return 0;
}

/*******************************************
 * G_color_info* routines only to be used by other routines in this
 * library
 *******************************************/

int G_color_free_rules (
    struct _Color_Info_ *cp)
{
    struct _Color_Rule_ *rule, *next;

    for (rule = cp->rules; rule; rule = next)
    {
	next = rule->next;
	free (rule);
    }
    cp->rules = nullptr;
    cp->n_rules = 0;

    return 0;
}

int G_color_free_lookup (
    struct _Color_Info_ *cp)
{
    if (cp->lookup.active)
    {
	free (cp->lookup.red);
	free (cp->lookup.blu);
	free (cp->lookup.grn);
	free (cp->lookup.set);
	cp->lookup = {};
    }

    return 0;
}

int G_color_free_fp_lookup ( struct _Color_Info_ *cp)
{
    if (cp->fp_lookup.active)
    {
	free (cp->fp_lookup.vals);
	free (cp->fp_lookup.rules);
	cp->fp_lookup = {};
    }

    return 0;
}

int G_color_reset (
    struct Colors *colors)
{
    G_color_free_lookup(&colors->fixed);
    G_color_free_lookup(&colors->modular);
    G_color_free_fp_lookup(&colors->fixed);
    G_color_free_fp_lookup(&colors->modular);
    G_color_free_rules(&colors->fixed);
    G_color_free_rules(&colors->modular);
    colors->version = 0;
	/* this routine should NOT init the colors */

    return 0;
}
