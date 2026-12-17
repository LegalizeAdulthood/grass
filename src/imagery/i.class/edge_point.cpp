#include "globals.h"

int
edge_point (int x, int y)
{
	int n;

	n = Region.perimeter_npoints++;
	Region.perimeter[n].x = x;
	Region.perimeter[n].y = y;

    return 0;
}
