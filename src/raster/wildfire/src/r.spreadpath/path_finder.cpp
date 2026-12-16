/****** path_finder.c ***********************************************

	This recursive function traces the least cost path backwards
	to cells from which the cumulative cost was determined

*********************************************************************/
#include "segment.h"
#include "spreadpath.h"

void path_finder(int row, int col, int backrow, int backcol)
{
    extern int nrows, ncols;
    extern SEGMENT in_row_seg, in_col_seg, out_seg;

    /* Trace the backlinks without accumulating stack frames on long paths. */
    while (row >= 0 && row < nrows && col >= 0 && col < ncols &&
           backrow >= 0 && backrow < nrows && backcol >= 0 && backcol < ncols) {
        /* If the point has already been traversed, stop. */
        int traversed = 0;
        if (segment_get(&out_seg, &traversed, row, col) < 0 || traversed == 1)
            return;

        /* Draw a line on the output and then update the path position. */
        drawline(row, col, backrow, backcol);
/*DEBUG
printf("\nrow=%d, col=%d, backrow=%d, backcol=%d", row, col, backrow, backcol);
*/
        if (row == backrow && col == backcol)
            return; /* reached an origin */

        row = backrow;
        col = backcol;
        if (segment_get(&in_row_seg, &backrow, row, col) < 0 ||
            segment_get(&in_col_seg, &backcol, row, col) < 0)
            return;
    }
}
