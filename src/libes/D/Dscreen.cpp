#include "D.h"
int Dscreen(void)
{
    char frame[] = "full_screen";
    Dclearscreen();
    Dnew (frame, 0.0, 100.0, 0.0, 100.0);
    Dchoose (frame);

    return 0;
}
