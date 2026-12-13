/*
 * Copyright (C) 1995.  Bill Brown <brown@gis.uiuc.edu> & Michael Shapiro
 *
 * This program is free software under the GPL (>=v2)
 * Read the file GPL.TXT coming with GRASS for details.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* between.cpp */
int datetime_is_between(int x, int a, int b);

/* change.cpp */
int datetime_change_from_to(DateTime *dt, int from, int to, int round);

/* copy.cpp */
void datetime_copy(DateTime *dst, DateTime *src);

/* diff.cpp */
int datetime_difference(DateTime *a, DateTime *b, DateTime *result);

/* error.cpp */
int datetime_error(int code, const char *msg);
int datetime_error_code(void);
char *datetime_error_msg(void);
void datetime_clear_error(void);

/* format.cpp */
int datetime_format(DateTime *dt, char *buf);

/* incr1.cpp */
int datetime_increment(DateTime *src, DateTime *incr);

/* incr2.cpp */
int datetime_is_valid_increment(DateTime *src, DateTime *incr);
int datetime_check_increment(DateTime *src, DateTime *incr);

/* incr3.cpp */
int datetime_get_increment_type(DateTime *dt, int *mode, int *from, int *to, int *fracsec);
int datetime_set_increment_type(DateTime *src, DateTime *incr);

/* local.cpp */
int datetime_get_local_timezone(int *minutes);
void datetime_get_local_time(DateTime *dt);

/* misc.cpp */
int datetime_days_in_month(int year, int month, int ad);
int datetime_is_leap_year(int year, int ad);
int datetime_days_in_year(int year, int ad);

/* scan.cpp */
int datetime_scan(DateTime *dt, char *buf);

/* same.cpp */
int datetime_is_same(DateTime *src, DateTime *dst);

/* sign.cpp */
int datetime_is_positive(DateTime *dt);
int datetime_is_negative(DateTime *dt);
void datetime_set_positive(DateTime *dt);
void datetime_set_negative(DateTime *dt);
void datetime_invert_sign(DateTime *dt);

/* type.cpp */
int datetime_set_type(DateTime *dt, int mode, int from, int to, int fracsec);
int datetime_get_type(DateTime *dt, int *mode, int *from, int *to, int *fracsec);
int datetime_is_valid_type(DateTime *dt);
int datetime_check_type(DateTime *dt);
int datetime_in_interval_year_month(int x);
int datetime_in_interval_day_second(int x);
int datetime_is_absolute(DateTime *dt);
int datetime_is_relative(DateTime *dt);

/* tz1.cpp */
int datetime_check_timezone(DateTime *dt, int minutes);
int datetime_get_timezone(DateTime *dt, int *minutes);
int datetime_set_timezone(DateTime *dt, int minutes);
int datetime_unset_timezone(DateTime *dt);
int datetime_is_valid_timezone(int minutes);

/* tz2.cpp */
int datetime_change_timezone(DateTime *dt, int minutes);
int datetime_change_to_utc(DateTime *dt);
void datetime_decompose_timezone(int tz, int *hours, int *minutes);

/* values.cpp */
int datetime_check_year(DateTime *dt, int year);
int datetime_check_month(DateTime *dt, int month);
int datetime_check_day(DateTime *dt, int day);
int datetime_check_hour(DateTime *dt, int hour);
int datetime_check_minute(DateTime *dt, int minute);
int datetime_check_second(DateTime *dt, double second);
int datetime_check_fracsec(DateTime *dt, int fracsec);
int datetime_get_year(DateTime *dt, int *year);
int datetime_set_year(DateTime *dt, int year);
int datetime_get_month(DateTime *dt, int *month);
int datetime_set_month(DateTime *dt, int month);
int datetime_get_day(DateTime *dt, int *day);
int datetime_set_day(DateTime *dt, int day);
int datetime_get_hour(DateTime *dt, int *hour);
int datetime_set_hour(DateTime *dt, int hour);
int datetime_get_minute(DateTime *dt, int *minute);
int datetime_set_minute(DateTime *dt, int minute);
int datetime_get_second(DateTime *dt, double *second);
int datetime_set_second(DateTime *dt, double second);
int datetime_get_fracsec(DateTime *dt, int *fracsec);
int datetime_set_fracsec(DateTime *dt, int fracsec);

#ifdef __cplusplus
}
#endif
