#include <gis/implementation.h>
#include "gis.h"
#include "glocale.h"

int G_internal_projection_units(int n)
{
    switch (n)
    {
    case PROJECTION_XY:
	return 0;
    case PROJECTION_UTM:
	return METERS;
    case PROJECTION_SP:
	return FEET;
    case PROJECTION_LL:
	return DEGREES;
    default:
	return -1;
    }
}

char *G_internal_unit_name (int unit,int plural)
{
    switch (unit)
    {
    case 0:
	return const_cast<char *>(plural ? "units" : "unit");
    case METERS:
	return const_cast<char *>(plural ? "meters" : "meter");
    case FEET:
	return const_cast<char *>(plural ? "feet" : "foot");
    case DEGREES:
	return const_cast<char *>(plural ? "degrees" : "degree");
    default:
	return NULL;
    }
}

char *G_internal_projection_name(int n)
{
    switch (n)
    {
    case PROJECTION_XY:
	return const_cast<char *>("x,y");
    case PROJECTION_UTM:
	return const_cast<char *>("UTM");
    case PROJECTION_SP:
	return const_cast<char *>("State Plane");
    case PROJECTION_LL:
	return const_cast<char *>(_("Latitude-Longitude"));
    case PROJECTION_OTHER:
	return const_cast<char *>(_("Other Projection"));
    default:
	return NULL;
    }
}
