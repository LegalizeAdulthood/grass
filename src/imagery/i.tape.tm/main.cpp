#define GLOBAL
#include "tape.h"

int main (int argc, char *argv[])
{
    G_gisinit(argv[0]);

    I_must_be_imagery_projection();
    G_want_histogram(1);

    I_clear_tape_info (&tape.info);

    get_tapename(tape.name);
    tape.fd = -1;

/* read volume descriptor from first tape */
    I_ask("mount thematic mapper tape and hit RETURN-->", 0, 1);
    mount_tape ();
    while (!(read_tape(0) && tape.record_type == VOLUME_DESCRIPTOR))
    {
        if (I_tape_is_regular(tape.fd))
            G_fatal_error("Expected a Thematic Mapper volume descriptor");
	unmount_tape();
	I_ask("mount thematic mapper tape and hit RETURN-->", 0, 1);
	mount_tape ();
    }

/* read volume descriptor file */

    header(0);
    if (tape.nrows < 1 || tape.ncols < 1 || tape.nbands < 1)
        G_fatal_error("The Thematic Mapper header contains no usable image bands");

/* band sequential or band interleave? */

    switch (tape.interleaving) {

    case BSQ:	if (bsq() < 0) return 1;
		break;

    case BIL:	if (bil() < 0) return 1;
		break;

    default:	fprintf(stderr, "unknown interleaving type\n");
		exit(0);
    }

/* extraction done */

    unmount_tape();
    G_free(tape.wantband);
    G_free(tape.cellbuf);
    return 0;
}
