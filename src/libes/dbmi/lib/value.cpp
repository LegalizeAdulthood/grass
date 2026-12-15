#include "dbmi.h"

int
db_test_value_isnull(dbValue *value)
{
    return (value->isNull != 0);
}

int
db_get_value_int(dbValue *value)
{
    return (value->i);
}

double
db_get_value_double(dbValue *value)
{
    return (value->d);
}

char *
db_get_value_string(dbValue *value)
{
    return (db_get_string(&value->s));
}

int
db_get_value_year(dbValue *value)
{
    return (value->t.year);
}

int
db_get_value_month(dbValue *value)
{
    return (value->t.month);
}

int
db_get_value_day(dbValue *value)
{
    return (value->t.day);
}

int
db_get_value_hour(dbValue *value)
{
    return (value->t.hour);
}

int
db_get_value_minute(dbValue *value)
{
    return (value->t.minute);
}

double
db_get_value_seconds(dbValue *value)
{
    return (value->t.seconds);
}

void
db_set_value_null(dbValue *value)
{
    value->isNull = 1;
}

void
db_set_value_not_null(dbValue *value)
{
    value->isNull = 0;
}

void
db_set_value_int(dbValue *value, int i)
{
    value->i = i;
    db_set_value_not_null(value);
}

void
db_set_value_double(dbValue *value, double d)
{
    value->d = d;
    db_set_value_not_null(value);
}

int
db_set_value_string(dbValue *value, const char *s)
{
    const int status = db_set_string(&value->s, s);
    if (status == DB_OK)
        db_set_value_not_null(value);
    return status;
}

void
db_set_value_year(dbValue *value, int year)
{
    value->t.year = year;
    db_set_value_datetime_not_current(value);
}

void
db_set_value_month(dbValue *value, int month)
{
    value->t.month = month;
    db_set_value_datetime_not_current(value);
}

void
db_set_value_day(dbValue *value, int day)
{
    value->t.day = day;
    db_set_value_datetime_not_current(value);
}

void
db_set_value_hour(dbValue *value, int hour)
{
    value->t.hour = hour;
    db_set_value_datetime_not_current(value);
}

void
db_set_value_minute(dbValue *value, int minute)
{
    value->t.minute = minute;
    db_set_value_datetime_not_current(value);
}

void
db_set_value_seconds(dbValue *value, double seconds)
{
    value->t.seconds = seconds;
    db_set_value_datetime_not_current (value);
}

int
db_test_value_datetime_current(dbValue *value)
{
    return (value->t.current != 0);
}

void
db_set_value_datetime_current(dbValue *value)
{
    value->t.current = 1;
    db_set_value_not_null(value);
}

void
db_set_value_datetime_not_current(dbValue *value)
{
    value->t.current = 0;
    db_set_value_not_null(value);
}
