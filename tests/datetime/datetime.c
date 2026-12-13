#include <stdio.h>

#include "datetime.h"

int main(void)
{
    const int year = 2000;
    const int february = 2;
    const int common_era = 1;
    const int expected_days = 29;

    const int days = datetime_days_in_month(year, february, common_era);

    if (days != expected_days)
    {
        fprintf(stderr, "February %d has %d days, expected %d.\n",
                year, days, expected_days);
        return 1;
    }

    return 0;
}
