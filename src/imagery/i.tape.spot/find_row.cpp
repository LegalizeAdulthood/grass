/********************************************************/
/* NAME:	find_row				*/
/*							*/
/* FUNCTION:	find the band and row number		*/
/*							*/
/* USAGE:	find_row(band,row)			*/
/*							*/
/* INPUT:	band -- current band number		*/
/*		row -- current row number		*/
/*							*/
/* OUTPUT:	1 -- correct band & row number		*/
/*		0 -- missing row			*/
/********************************************************/
#include "tape.h"
#include <algorithm>
#include <utility>

int find_row(int band, int row)
{
    using Position = std::pair<int, int>;
    const bool interleaved = tape.interleaving == BIL;
    const Position wanted = interleaved ? Position(row, band) : Position(band, row);
    int marks = 0;
    while (marks < 2)
    {
        if (!tape.buffered_image)
        {
            tape.n = I_tape_read_framed_record(tape.fd, tape.tapebuf, tape.tapebufsize);
            if (tape.n < 0)
                return 0;
            if (tape.n == 0)
            {
                if (I_tape_is_regular(tape.fd))
                    return 0;
                marks++;
                continue;
            }
            marks = 0;
            std::copy_n(tape.tapebuf, std::min(tape.n, 32), tape.buf + 1);
            tape.record_type = record_type();
            if (tape.record_type != IMAGE_DATA)
                continue;
        }
        const int current_band = number(19,20), current_row = number(13,16);
        const Position current =
            interleaved ? Position(current_row, current_band) : Position(current_band, current_row);
        tape.buffered_image = current > wanted;
        if (tape.buffered_image)
            return 0;
        if (current == wanted)
            return 1;
    }
    return 0;
}
