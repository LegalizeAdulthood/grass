#include "raster.h"
#include "graph.h"

int R_pad_set_item ( const char *item, const char *value)
{
    char result;

    _hold_signals(1);

    _send_ident (PAD_SET_ITEM);
    _send_text (item);
    _send_text (value);
    _get_char (&result);

    _hold_signals(0);

    return result;
}
