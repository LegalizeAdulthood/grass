/*********************************************************************

NAME:		i.tape.other

FUNCTION:	generic band file tape extraction

INPUT FILE:	tape drive with rewind upon close

OUTPUT FILES:   raw band cell files

********************************************************************/

#define GLOBAL
#include <cstdlib>
#include "tape.h"

int main(int argc, char **argv)
{
    G_gisinit(argv[0]);
    I_must_be_imagery_projection();
    G_want_histogram(1);

    /* Mount the tape or select a raw fixed-record file. */
    char path[1024];
    if (!I_ask("Enter a tape device or fixed-record file: ", path, 1))
        return EXIT_SUCCESS;
    const int tape = I_tape_open(path);
    if (tape < 0)
        G_fatal_error("Cannot open tape input [%s]", path);

    /* Ask for the tape description, layout, and raster extraction region. */
    I_clear_tape_info(&tape_info);
    I_edit_tape_info(&tape_info);
    ask_format();
    wantband = I_ask_bands(nbands);
    ask_window();

    /* The format determines the order in which bands are read from tape. */
    const bool success = extract(tape);
    I_tape_close(tape);
    G_free(wantband);
    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}
