#include "Paintlib.h"
#include "ppm.h"

int Pdata(unsigned char *buf, int n)
{

    while (n-- > 0)
	ppm_color((int) *buf++);
    return 0;
}
