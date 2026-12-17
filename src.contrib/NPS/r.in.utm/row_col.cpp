/* %W% %G% */
#include <cmath>
#include "gis.h"
#include "utm.h"

int row_col (struct UTM *utm, double north, double east, int *row, int *col)
{
/*
fprintf(stderr, "UE = %f, East = %f, UN = %f, North = %f\n", utm->west, east, utm->north, north);
    fprintf(stderr, "RES = %f,  %f\n", utm->ns_res, (utm->north - north) / utm->ns_res);
*/
    *row = static_cast<int>(std::floor((utm->north - north) / utm->ns_res));
    *col = static_cast<int>(std::floor((east - utm->west) / utm->ew_res));
/*
fprintf(stderr, " 1  ROW = %d,  COL = %d\n", *row, *col);
*/
    return 0;
}
