#include "gis.h"

DCELL
c_min (
    DCELL *values,
    int n,
    RASTER_MAP_TYPE map_type)
{
    DCELL min;

    min = *values++;
    while (--n > 0)
    {
	if(!G_is_d_null_value(values))
	{
	   if (min > *values)
	       min = *values;
	   values++;
	}
    }
    return min;
}
