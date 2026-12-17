/************************************************/
/* NAME:	text_rec			*/
/*						*/
/* FUNCTION:	read messages into history file */
/*						*/
/* USAGE:	text_rec()			*/
/*						*/
/* INPUT:	none				*/
/*						*/
/* OUTPUT:	none				*/
/************************************************/
/* need to figure out which items should be read in or set up another
routine to read some parameters from other records;
cross over the EOF to extract parameters; */
#include <string.h>
#include "tape.h"

int text_record (void)
{
    static int first = 1;

    if (!first) return 1;
    first = 0;

/* scene id */
    spot_append(tape.info.id[0],"SPOT IMAGE. ");
    spot_append(tape.info.id[0], tape_item(18,31));
    spot_append(tape.info.id[0],"; ");
    spot_append(tape.info.id[0], tape_item(32,39));
    spot_append(tape.info.id[0], tape_item(41,41));
    spot_append(tape.info.id[0],"; ");
    spot_append(tape.info.id[0], tape_item(44,46));
    spot_append(tape.info.id[0], tape_item(48,48));
    spot_append(tape.info.id[0],"; ");
    spot_append(tape.info.id[0], tape_item(51,53));
    spot_append(tape.info.id[1],"; ");
    spot_append(tape.info.id[1], tape_item(56,60));
    spot_append(tape.info.id[1],": ");
    spot_append(tape.info.id[1], tape_item(63,64));
    spot_append(tape.info.id[1], "; Tape Id: ");
    spot_append(tape.info.id[1], tape_item(180,187));
/* product id */
    spot_append(tape.info.desc[0], "Mission: ");
    spot_append(tape.info.desc[0], tape_item(36,41));
    spot_append(tape.info.desc[0], "; WRS REF: Path ");
    spot_append(tape.info.desc[0], tape_item (143,145));
    spot_append(tape.info.desc[0], ",  Row ");
    spot_append(tape.info.desc[0], tape_item (147,149));
    spot_append(tape.info.desc[0], ";  Scene Shift: ");
    spot_append(tape.info.desc[0], tape_item (151,151));

    return 0;
}
