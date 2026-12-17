// cdh C Version 1.0 <12 Sep 1994>
#ifndef GRASS_SITES_CDHC_H
#define GRASS_SITES_CDHC_H

int dcmp(const void *first, const void *second);
int dblcomp(const void *first, const void *second);
double enormp(double value);
double normp(double value);
double xinormal(double value);
double *dmax(double *sample, int count);
double *dmax_exp(double *sample, int count);
double *omnibus_moments(double *sample, int count);
double *geary_test(double *sample, int count);
double *student_range(double *sample, int count);
double *dagostino_d(double *sample, int count);
double *extreme(double *sample, int count);
double *kuipers_v(double *sample, int count);
double *watson_u2(double *sample, int count);
double *durbins_exact(double *sample, int count);
double *anderson_darling(double *sample, int count);
double *cramer_von_mises(double *sample, int count);
double *kolmogorov_smirnov(double *sample, int count);
double *chi_square(double *sample, int count);
double *shapiro_wilk(double *sample, int count);
double *shapiro_francia(double *sample, int count);
double *weisberg_bingham(double *sample, int count);
double *royston(double *sample, int count);
double *shapiro_wilk_exp(double *sample, int count);
double *kolmogorov_smirnov_exp(double *sample, int count);
double *cramer_von_mises_exp(double *sample, int count);
double *kuipers_v_exp(double *sample, int count);
double *watson_u2_exp(double *sample, int count);
double *anderson_darling_exp(double *sample, int count);
double *chi_square_exp(double *sample, int count);
double *mod_maxlik_ratio(double *sample, int count);
double *coeff_variation(double *sample, int count);
double *kotz_families(double *sample, int count);

double alnorm(double value, int upper);
double ppnd7(double probability);
double ppnd16(double probability);
double alnfac(int count);
double correc(int rank, int count);
void nscor2(double scores[], int count, int half_count, int *fault);
double poly(double coefficients[], int count, double value);
void wcoef(double coefficients[], int count, int half_count,
           double *accuracy, int *fault);
void wext(double sample[], int count, double sum_squares,
          double coefficients[], int half_count, double accuracy,
          double *statistic, double *probability, int *fault);

#endif
