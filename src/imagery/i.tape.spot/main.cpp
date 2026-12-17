/****************************************************************/
/* NAME:		i.tape.spot				*/
/*								*/
/* FUNCTION:		allows user to extract a window off of  */
/*			a set of SPOT tape			*/
/*								*/
/* USAGE:		i.tape.spot				*/
/*								*/
/* INPUT FILE:		tape device				*/
/*								*/
/* OUTPUT FILES:	raw band cell and supporting files	*/
/****************************************************************/
#define GLOBAL
#include "tape.h"

int
main (int argc, char *argv[])
{
    G_gisinit(argv[0]);

    I_must_be_imagery_projection();
    G_want_histogram(1);

    I_clear_tape_info (&tape.info);

    get_tapename(tape.name);
    tape.fd = -1;

/* read volume descriptor from first tape */

    I_ask("mount SPOT tape and hit RETURN-->", 0, 1);
    mount_tape ();
    while (!(read_tape(0) && tape.record_type == VOLUME_DESCRIPTOR))
    {
        if (I_tape_is_regular(tape.fd))
            G_fatal_error("Expected a SPOT volume descriptor");
	unmount_tape();
	I_ask("mount SPOT tape and hit RETURN-->", 0, 1);
	mount_tape ();
    }

/* read volume descriptor file */

    header(0);

/* read header file for calibration parameters */

    if (para_read() != 0 || tape.nrows < 1 || tape.ncols < 1 ||
        tape.tapebufsize < 12 || tape.nbands < 1 || tape.nbands > SPOT_NBANDS)
        G_fatal_error("Incomplete SPOT scene or image records");
    if (tape.tapebufsize < TAPE_BUF_SIZE)
        tape.tapebufsize = TAPE_BUF_SIZE;

/* band sequential or band interleave? */

    switch (tape.interleaving) {

    case BSQ: if (bsq() < 0) return 1;
              break;
    case BIL: if (bil() < 0) return 1;
              break;

    default:	fprintf(stderr, " unknown interleaving type\n");
		exit(0);
    }

/* extraction done */

    unmount_tape();
    G_free(tape.cellbuf);
    G_free(tape.wantband);
    G_free(tape.tapebuf);
    return 0;
}
