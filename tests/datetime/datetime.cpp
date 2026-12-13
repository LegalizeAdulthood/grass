#include <gtest/gtest.h>

#include "datetime.h"

TEST(Datetime, FebruaryHas29DaysIn2000)
{
    constexpr int year = 2000;
    constexpr int february = 2;
    constexpr int common_era = 1;
    constexpr int expected_days = 29;

    const int days = datetime_days_in_month(year, february, common_era);

    EXPECT_EQ(expected_days, days);
}
