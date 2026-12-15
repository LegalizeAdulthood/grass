#ifndef _GRASS_CC_H
#define _GRASS_CC_H

#ifdef __cplusplus
extern "C" {
#endif

/* datum.c */
/* fully reworked by al 05/2000 */
int CC_get_datum_by_name(const char *name);
char *CC_get_datum_by_nbr(int n);
int CC_datum_shift(const char *name, double *dx, double *dy, double *dz);
int CC_get_datum_parameters(const char *name, char *ellps, double *dx, double *dy,
                            double *dz);
char *CC_datum_name(int n);
char *CC_datum_description(int n);
char *CC_datum_ellipsoid(int n);
/* molodensky.c */
/* new datum shift routines (block shift) by al 05/2000 */
int CC_datum_shift_CC(double Sphi, double Slam, double Sh, double Sa, double Se2,
                      double *Dphi, double *Dlam, double *Dh, double Da, double De2,
                      double dx, double dy, double dz);
int CC_datum_to_datum_shift_CC(int Sdatum, double Sphi, double Slam, double Sh,
                               int Ddatum, double *Dphi, double *Dlam, double *Dh);
/* new molodensky datum transformation by al 05/2000 */
int CC_datum_shift_Molodensky(double Sphi, double Slam, double Sh, double Sa,
                              double Se2, double rSf, double *Dphi, double *Dlam,
                              double *Dh, double Da, double De2, double rDf, double dx,
                              double dy, double dz);
int CC_datum_to_datum_shift_M(int Sdatum, double Sphi, double Slam, double Sh,
                              int Ddatum, double *Dphi, double *Dlam, double *Dh);
/* new bursa wolf = 3d similarity transformation by al 05/2000 */
int CC_datum_shift_BursaWolf(double Sphi, double Slam, double Sh, double Sa, double Se2,
                             double *Dphi, double *Dlam, double *Dh, double Da,
                             double De2, double dx, double dy, double dz, double Rx,
                             double Ry, double Rz, double Scale);
int CC_datum_to_datum_shift_BW(int Sdatum, double Sphi, double Slam, double Sh,
                               int Ddatum, double *Dphi, double *Dlam, double *Dh);
/* format_ll.c */
int CC_lat_format(double lat, char *buf);
int CC_lon_format(double lon, char *buf);
int CC_lat_parts(double lat, int *d, int *m, double *s, char *h);
int CC_lon_parts(double lon, int *d, int *m, double *s, char *h);
/* geocen1.c */
int CC_ll2geo(double a, double e2, double lat, double lon, double h, double *x,
              double *y, double *z);
int CC_lld2geo(double a, double e2, double lat, double lon, double h, double *x,
               double *y, double *z);
/* geocen2.c */
int CC_geo2ll(double a, double e2, double x, double y, double z, double *lat,
              double *lon, double *h, int n, double stop);
int CC_geo2lld(double a, double e2, double x, double y, double z, double *lat,
               double *lon, double *h);
/* scan_ll.c */
int CC_lat_scan(char *buf, double *lat);
int CC_lon_scan(char *buf, double *lon);
/* spheroid.c */
int CC_get_spheroid(const char *name, double *a, double *e2);
char *CC_spheroid_name(int n);
/* new by al 05/2000 */
int CC_get_spheroid_by_name(const char *name, double *a, double *e2, double *f);
char *CC_get_spheroid_by_nbr(int n);
/* tm.c */
int CC_tm2ll_spheroid(char *spheroid_name);
int CC_tm2ll_spheroid_parameters(double a, double e2);
int CC_tm2ll_zone(int zone);
int CC_tm2ll_north(double north);
int CC_tm2ll(double east, double *lat, double *lon);
int CC_ll2tm(double lat, double lon, double *east, double *north, int *zone);
/* utm.c */
int CC_u2ll_spheroid(char *spheroid_name);
int CC_u2ll_spheroid_parameters(double a, double e2);
int CC_u2ll_zone(int zone);
int CC_u2ll_north(double north);
int CC_u2ll(double east, double *lat, double *lon);
int CC_ll2u(double lat, double lon, double *east, double *north, int *zone);

#ifdef __cplusplus
}
#endif

#endif
