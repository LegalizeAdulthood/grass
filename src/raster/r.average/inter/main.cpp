#include "../../private/zonal_frontend.h"

int main(int, char *argv[])
{
    return run_zonal_frontend(argv, "r.average", true);
}
