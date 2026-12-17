/*********************************************************************

NAME:		read_tape

FUNCTION:       reads the information at the start of LANDSAT tapes.
		Some interesting and useful information in the records
		preceeding data records is printed along the way.

USAGE:		read_tape(tape, buf, full)
		int tape
		unsigned char buf[]
		int full

RETURNS:	(via externals)
		values of the data record length, the type of LANDSAT
		tape, whether or not corrections have been done, the
		tape volume number, and the number of bands available.

**********************************************************************/
#include "tape.h"

int read_tape (int tape, unsigned char buf[], int full)
{
    const bool regular = I_tape_is_regular(tape);
    int marks = 0;

    while(1)
    {
        int n_read;
        if (regular)
        {
            n_read = I_tape_read_record(tape, buf, 6);
            if (n_read != 6)
                return NO_HEADER;
            const int size = buf[5] == IMAGE ? record_size : REC_SIZE;
            if (size < 6 || size > 4 * REC_SIZE)
                return NO_HEADER;
            const int rest = I_tape_read_record(tape, buf + 6, size - 6);
            if (rest != size - 6)
                return NO_HEADER;
            n_read += rest;
        }
        else
            n_read = I_tape_read_record(tape, buf, REC_SIZE);
        if (n_read == 0 && !regular && ++marks < 2)
            continue;
        if (n_read < 6)
            return NO_HEADER;
        marks = 0;

	switch(buf[5])
	{
	case TAPE_DIR:
                if (n_read < 45)
                    return NO_HEADER;
                vol = tape_vol(buf[18]);
                record_size = buf[31] * 256 + buf[32];
                if (full)
                    tape_dir(buf);
		break ;
	case HEADER:
                if (n_read < 132)
                    return NO_HEADER;
                if (full)
                    header(buf);
		break ;
	case ANCILLARY:
		break ;
	case ANNOTATION:
                if (n_read < 83)
                    return NO_HEADER;
                if (full)
                    annotation(buf);
		break ;
	case IMAGE:
                return n_read == record_size ? HAVE_IMAGE : NO_HEADER;
	case TRAILER:
		break ;
	default:
		return(NO_HEADER) ;
	}
    }
}
