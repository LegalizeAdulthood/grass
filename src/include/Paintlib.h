#ifdef __cplusplus
extern "C" {
#endif

/* From applib */
/* alpha.c */
int Palpha(void);
/* close.c */
int Pclose(void);
/* colorlevel.c */
int Pcolorlevels(int *red, int *grn, int *blu);
/* colormult.c */
int Pcolormultipliers(int *red, int *grn, int *blu);
/* colornum.c */
int Pcolornum(double red, double grn, double blu);
/* colortable.c */
int Pcolortable(unsigned char *red, unsigned char *grn, unsigned char *blu,
                unsigned char *table, int n);
/* colorvalue.c */
int Pcolorvalue(int n, float *red, float *grn, float *blu);
/* connect.c */
int Pconnect(void);
int Pdisconnect(void);
/* data.c */
int Pdata_begin(void);
int Pdata(unsigned char *buf, int n);
int Pdata_end(void);
/* device.c */
/* flush.c */
int Pflush(void);
/* hres.c */
double Phres(void);
/* io.c */
/* lock.c */
int Plock(void);
/* misc.c */
int Pblockspace(void);
int Pblocksize(void);
int Pnblocks(void);
int Ptextspace(void);
int Ptextfudge(void);
double Ptextscale(void);
/* nchars.c */
int Pnchars(void);
/* ncolors.c */
int Pncolors(void);
/* npixels.c */
int Pnpixels(int *rows, int *cols);
/* painter.c */
char *Ppainter_name(void);
/* pictsize.c */
int Ppictsize(int nrows, int ncols);
/* raster.c */
int Praster(void);
/* rle.c */
int Prle_begin(void);
int Prle_end(void);
int Prle_set_cols(int nc);
/* text.c */
int Ptext(char *s);
/* vres.c */
double Pvres(void);

/* From Driver/{whatever} code */
/* init.c */
int Pinit(void);
/* finish.c */
int Pfinish(void);

/* From driverlib */
/* interface.c */
int paint_interface(int argc, char **argv);
int paint_error(const char *message);
int paint_delay(int seconds);
int paint_lock(char *name, int mode);
int paint_unlock (void);
int paint_colortable(int count);
/* colors.c */
int Pset_color_levels(int levels);
int Pcolorlevels(int *red, int *grn, int *blu);
int Pcolormultipliers(int *red, int *grn, int *blu);
int Pcolornum(double red, double grn, double blu);
int Pcolorvalue(int n, float *red, float *grn, float *blu);
int Pncolors(void);
/* io.c */
int Pclose(void);
int Pflush(void);
int Pout(char *buffer, int count);
int Poutc(int byte);
int Pouts(const char *text);

#ifdef PAINT_DRIVERLIB
int Popen(char *printer);
int Prle(unsigned char *bytes, int count);
#else
/* open.c */
int Popen(void);
int Prle(unsigned char v, int n);
#endif

#ifdef __cplusplus
}
#endif
