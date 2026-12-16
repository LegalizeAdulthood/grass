#include "gis.h"

DCELL
c_max (
    DCELL *values,
    int n,
    RASTER_MAP_TYPE map_type)
{
    DCELL max;

    max = *values++;
    while (--n > 0)
    {
	if(G_is_d_null_value(values))
	{
	  values++;
	  continue;
        }
	if (max < *values)
	    max = *values;
	values++;
    }
    return max;
}
