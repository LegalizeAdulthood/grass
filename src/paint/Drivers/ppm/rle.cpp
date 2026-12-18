#include "Paintlib.h"
#include "ppm.h"

int Prle(unsigned char *buf, int n)
{
    int value, repeat;

    while (n-- > 0)
    {
	repeat = *buf++;
	value = *buf++;
	while (repeat-- > 0)
	    ppm_color(value);
    }
    return 0;
}
