#include "tape.h"

int bsq (void)
{
    int b;
    int r;
    int first;
    int row;
    int ok;

    I_edit_tape_info (&tape.info);

    ask_window();
    tape.wantband = I_ask_bands(tape.nbands);

    for (b = 0; b < tape.nbands; b++)
    {
	if (tape.wantband[b])
	{
            tape.band[b].fd = I_open_band_new(b);
            if (tape.band[b].fd < 0)
                G_fatal_error("Cannot open Thematic Mapper raster band %d", b + 1);
	    first = 1;
	    mount_vol (tape.band[b].vol);
	    row = 0;
	    for (r = tape.firstrow; r <= tape.lastrow; r++)
	    {
		if (first)
		    fprintf(stderr, "advancing to band %d ...\n", b+1);
#ifdef DEBUG
fprintf (stderr, "find_image(band=%d,row=%d)\n",b+1,r);
#endif
		ok = find_image (b+1, r);
#ifdef DEBUG
if(!ok) fprintf (stderr, "not found\n");
#endif
		if (first)
		{
		    fprintf(stderr, "extracting ...\n");
		    first = 0;
		}
		if (! put_image (b,row++,ok))
		{
                    G_unopen_cell(tape.band[b].fd);
                    G_warning("Cannot write Thematic Mapper raster band %d", b + 1);
                    return -1;
		}
	    }
	    I_close_band (tape.band[b].fd, &tape.info, b);
	    fprintf(stderr, "\n");
	}
    }

    return 0;
}
