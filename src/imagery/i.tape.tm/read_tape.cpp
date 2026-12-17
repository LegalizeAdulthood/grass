#include "tape.h"

/* read from 'tape.fd' into 'tape.buf' and returns eof?

   note: the tape documentation refers to bytes within the record
	 in fortran style (ie, starting with 1). Since C starts
	 with 0, the tape record is read into 'tape.buf' starting with
	 the second byte of 'tape.buf' (tape.buf[1]) so that all
	 code can be written to match the documentation.
*/

int read_tape(int ignore_eof)
{
    while (tape.eof < 2)
    {
        tape.n = I_tape_read_framed_record(tape.fd, tape.buf + 1, sizeof(tape.buf) - 1);
        if (tape.n < 0)
            G_fatal_error("Cannot read Thematic Mapper tape record");
        if (tape.n > 0)
        {
            tape.eof = 0;
            tape.record_type = record_type();
            return 1;
        }

        tape.eof += I_tape_is_regular(tape.fd) ? 2 : 1;
        if (!ignore_eof)
            break;
    }
    tape.record_type = -1;
    return 0;
}
