#include "../../private/zonal_frontend.h"

int main(int, char *argv[])
{
    /* Category labels as values are unsupported by r.median. */
    return run_zonal_frontend(argv, "r.median", false);
}
