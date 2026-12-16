#include <algorithm>
#include <cmath>
#include "geo.h"

int row_col(struct GEO *geo, double lat, double lon, int *row, int *col)
{
    const double y = (geo->lat - lat) / geo->lat_res;
    const double x = (geo->lon - lon) / geo->lon_res;
    *row = static_cast<int>(std::clamp(std::floor(y), -1.0, static_cast<double>(geo->nrows)));
    *col = static_cast<int>(std::clamp(std::floor(x), -1.0, static_cast<double>(geo->ncols)));
    return 0;
}
