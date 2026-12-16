#include <stdio.h>
#include <string.h>

int format_double (double v, char *buf, int n)
{
    int length = snprintf(buf, 20, "%*.2f", n, v);
    for (int precision = n; length > n && precision >= 0; --precision)
        length = snprintf(buf, 20, "%*.*g", n, precision, v);
    return 0;
}
