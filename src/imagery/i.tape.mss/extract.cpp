/*******************************************************************
NAME:		extract()

FUNCTION:	skips the specified number of rows in a LANDSAT tape
		and then transplants the requested raw data to the
		requested files.

USAGE:		extract(tapefd, buf, tape_startrow, tape_endrow,
			startrow, endrow, startcol, endcol)

		unsigned char buf[]
*******************************************************************/
#include <algorithm>
#include "tape.h"

int extract(int tapefd, unsigned char record[], int tape_startrow, int tape_endrow,
            int startrow, int endrow, int startcol, int endcol)
{
    startrow = std::max(startrow, tape_startrow);
    endrow = std::min(endrow, tape_endrow);
    if (record_size < endcol || record_size > 4 * REC_SIZE || startrow > endrow)
        return 0;

    /* The first image record was read while scanning the tape header. */
    const int skip = (startrow - tape_startrow) * nbands;
    if (skip && (I_tape_skip_records(tapefd, skip - 1, record_size) < 0 ||
                 I_tape_read_record(tapefd, record, record_size) != record_size))
        return 0;

    fprintf(stderr, "Extracting rows %d-%d\n", startrow, endrow);
    const int rows = endrow - startrow + 1;
    for (int row = startrow; row <= endrow; row++)
    {
        G_percent(row - startrow, rows, 10);
        for (int band = 0; band < nbands; band++)
        {
            if ((row != startrow || band != 0) &&
                I_tape_read_record(tapefd, record, record_size) != record_size)
                return 0;
            if (bandfd[band] >= 0 && put_row(bandfd[band], record + startcol - 1, row - firstrow) < 0)
                return 0;
        }
    }
    G_percent(rows, rows, 10);
    return 1;
}
