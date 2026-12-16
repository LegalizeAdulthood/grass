/* indep.c								*/

#define TRACE
#undef TRACE
#define DEBUG
#undef DEBUG

#undef MAIN
#include "ransurf.h"
#include <initializer_list>

void Indep()
{
    int found = 0;
    const int candidates = CellCount;
    for (int index = 0; index < candidates; ++index) {
        const int row = DoNext[index].R;
        const int col = DoNext[index].C;
        if (!FlagGet(Cells, row, col))
            continue;

        /* FLAG_SET( Out, DRow, DCol); */
        Out[row][col] = ++found;
        for (int direction : {1, -1}) {
            for (int r = row - (direction < 0); r >= 0 && r < Rs; r += direction) {
                const double dy = NS * (r - row);
                const double remaining = MaxDistSq - dy * dy;
                if (remaining < 0)
                    break;

                for (int step : {1, -1}) {
                    for (int c = col - (step < 0); c >= 0 && c < Cs; c += step) {
                        const double dx = EW * (c - col);
                        if (dx * dx > remaining)
                            break;
                        FlagUnset(Cells, r, c);
                    }
                }
            }
        }
    }
    FUNCTION(outputing);
    OutFD = G_open_cell_new(Output->answer);
    if (OutFD < 0)
        G_fatal_error("Unable to open new raster map <%s>", Output->answer);

    for (int row = 0; row < Rs; ++row) {
        if (G_put_raster_row(OutFD, Out[row], CELL_TYPE) < 0)
            G_fatal_error("Unable to write random cells row %d", row + 1);
        G_free(Out[row]);
    }
    if (G_close_cell(OutFD) < 0)
        G_fatal_error("Unable to close random cells raster");

    G_free(Out);
    G_free(CellBuffer);
    G_free(DoNext);
    FlagDestroy(Cells);
}
