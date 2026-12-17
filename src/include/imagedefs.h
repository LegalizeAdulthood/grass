/* add_cov.cpp */
double I_add_covariances(int n1, int n2, double m1a, double m1b, double m2a, double m2b, double cov1, double cov2);
/* advance.cpp */
int I_tape_advance(int fd, int records);
int I_tape_open(const char *path);
int I_tape_close(int fd);
int I_tape_is_regular(int fd);
int I_tape_read_record(int fd, void *buffer, int bytes);
int I_tape_read_framed_record(int fd, unsigned char *record, int capacity);
int I_tape_skip_records(int fd, int records, int record_bytes);
/* alloc.cpp */
void *I_malloc(int size);
void *I_realloc(void *buffer, int size);
int I_free(void *b);
double **I_alloc_double2(int rows, int columns);
int *I_alloc_int(int count);
int **I_alloc_int2(int rows, int columns);
int I_free_int2(int **x);
int I_free_double2(double **x);
double ***I_alloc_double3(int layers, int rows, int columns);
int I_free_double3(double ***x);
/* ask.cpp */
int I_ask(const char *prompt, char *answer, int nullok);
/* ask_bands.cpp */
char *I_bandname(int band);
char *I_bandname_prefix(void);
int I_set_band_prefix(char *prefix);
int *I_ask_bands(int bands);
/* ask_colors.cpp */
int I_ask_ref_colors(const char *title, struct Ref *ref);
/* ask_group.cpp */
int I_ask_group_old(const char *prompt, char *group);
int I_ask_group_new(const char *prompt, char *group);
int I_ask_group_any(const char *prompt, char *group);
/* ask_subgrp.cpp */
int I_ask_subgroup_old(const char *prompt, char *group, char *subgroup);
int I_ask_subgroup_new(const char *prompt, char *group, char *subgroup);
/* band_io.cpp */
int I_open_band_new(int band);
int I_close_band(int fd, struct Tape_Info *tape_info, int band);
/* c_assign.cpp */
int I_cluster_assign(struct Cluster *C, int *interrupted);
/* c_begin.cpp */
int I_cluster_begin(struct Cluster *C, int nbands);
/* c_clear.cpp */
int I_cluster_clear(struct Cluster *C);
/* c_distinct.cpp */
int I_cluster_distinct(struct Cluster *C, double separation);
/* c_exec.cpp */
int I_cluster_exec(struct Cluster *cluster, int max_classes, int iterations,
                   double convergence, double separation, int min_class_size,
                   int (*checkpoint)(struct Cluster *cluster, int step),
                   int *interrupted);
/* c_execmem.cpp */
int I_cluster_exec_allocate(struct Cluster *C);
int I_cluster_exec_free(struct Cluster *C);
/* c_means.cpp */
int I_cluster_means(struct Cluster *C);
/* c_merge.cpp */
int I_cluster_merge(struct Cluster *C);
/* c_nclasses.cpp */
int I_cluster_nclasses(struct Cluster *C, int minsize);
/* c_point.cpp */
int I_cluster_point(struct Cluster *C, CELL *x);
int I_cluster_begin_point_set(struct Cluster *C, int n);
int I_cluster_point_part(struct Cluster *C, CELL x, int band, int n);
int I_cluster_end_point_set(struct Cluster *C, int n);
/* c_reassign.cpp */
int I_cluster_reassign(struct Cluster *C, int *interrupted);
/* c_reclass.cpp */
int I_cluster_reclass(struct Cluster *C, int minsize);
/* c_sep.cpp */
double I_cluster_separation(struct Cluster *C, int class1, int class2);
/* c_sig.cpp */
int I_cluster_signatures(struct Cluster *C);
/* c_sum2.cpp */
int I_cluster_sum2(struct Cluster *C);
/* colors.cpp */
int I_read_group_colors(char *group, struct Ref *ref);
int I_read_group_red_colors(char *group, struct Ref *ref);
int I_read_group_grn_colors(char *group, struct Ref *ref);
int I_read_group_blu_colors(char *group, struct Ref *ref);
int I_free_group_colors(struct Ref *ref);
int I_write_group_colors(char *group, struct Ref *ref);
int I_write_group_red_colors(char *group, struct Ref *ref);
int I_write_group_grn_colors(char *group, struct Ref *ref);
int I_write_group_blu_colors(char *group, struct Ref *ref);
/* eol.cpp */
int I_get_to_eol(char *line, int length, FILE *file);
/* find.cpp */
int I_find_group(char *group);
int I_find_group_file(char *group, char *file);
int I_find_subgroup(char *group, char *subgroup);
int I_find_subgroup_file(char *group, char *subgroup, char *file);
/* fopen.cpp */
FILE *I_fopen_group_file_new(char *group, char *file);
FILE *I_fopen_group_file_append(char *group, char *file);
FILE *I_fopen_group_file_old(char *group, char *file);
FILE *I_fopen_subgroup_file_new(char *group, char *subgroup, char *file);
FILE *I_fopen_subgroup_file_append(char *group, char *subgroup, char *file);
FILE *I_fopen_subgroup_file_old(char *group, char *subgroup, char *file);
/* georef.cpp */
int I_compute_georef_equations(struct Control_Points *points, double E12[3], double N12[3], double E21[3], double N21[3]);
int I_georef(double e1, double n1, double *e2, double *n2, double E[3], double N[3]);
/* grey.cpp */
int I_grey_scale(struct Histogram *histo, struct Colors *colr);
/* group.cpp */
int I_get_group(char *group);
int I_put_group(char *group);
int I_get_subgroup(char *group, char *subgroup);
int I_put_subgroup(char *group, char *subgroup);
int I_get_group_ref(char *group, struct Ref *ref);
int I_get_subgroup_ref(char *group, char *subgroup, struct Ref *ref);
int I_init_ref_color_nums(struct Ref *ref);
int I_put_group_ref(char *group, struct Ref *ref);
int I_put_subgroup_ref(char *group, char *subgroup, struct Ref *ref);
int I_add_file_to_group_ref(char *name, char *mapset, struct Ref *ref);
int I_transfer_group_ref_file(struct Ref *source, int index, struct Ref *destination);
int I_init_group_ref(struct Ref *ref);
int I_free_group_ref(struct Ref *ref);
/* histo.cpp */
int I_get_histogram(char *name, char *mapset, struct Histogram *histogram);
/* histo_eq.cpp */
int I_histo_eq(struct Histogram *histo, unsigned char **map, CELL *min, CELL *max);
/* image.cpp */
int I_image_colors(struct Ref *Ref, unsigned char *red_colors, unsigned char *grn_colors, unsigned char *blu_colors);
int I_open_image(struct Ref *Ref);
int I_get_image_row(struct Ref *Ref, int row);
int I_translate_image_data(CELL *c, unsigned char *buf, CELL min, CELL max, unsigned char *index, int ncols);
int I_close_image(struct Ref *Ref);
/* list_subgp.cpp */
int I_list_subgroup(char *group, char *subgroup, struct Ref *ref, FILE *file);
/* loc_info.cpp */
int I_location_info(char *buffer, char *middle);
/* ls_groups.cpp */
int I_list_groups(int full);
int I_list_subgroups(char *group, int full);
/* nfiles.cpp */
int I_number_of_group_ref_files(char *group);
int I_number_of_subgroup_ref_files(char *group, char *subgroup);
/* open.cpp */
int I_open_group_file_new(char *group, char *file);
int I_open_group_file_old(char *group, char *file);
/* percent.cpp */
int I_percent(int count, int total, int increment);
/* points.cpp */
int I_read_control_points(FILE *file, struct Control_Points *points);
int I_new_control_point(struct Control_Points *points, double e1, double n1, double e2, double n2, int status);
int I_write_control_points(FILE *file, struct Control_Points *points);
int I_get_control_points(char *group, struct Control_Points *points);
int I_put_control_points(char *group, struct Control_Points *points);
/* proj.cpp */
int I_must_be_imagery_projection(void);
/* ref.cpp */
FILE *I_fopen_group_ref_new(char *group);
FILE *I_fopen_group_ref_old(char *group);
FILE *I_fopen_subgroup_ref_new(char *group, char *subgroup);
FILE *I_fopen_subgroup_ref_old(char *group, char *subgroup);
/* set_window.cpp */
extern int I_firstrow_;
extern int I_lastrow_;
extern int I_firstcol_;
extern int I_lastcol_;
int I_set_window(int first_row, int last_row, int first_column, int last_column);
/* sig.cpp */
int I_init_signatures(struct Signature *S, int nbands);
int I_new_signature(struct Signature *S);
int I_free_signatures(struct Signature *S);
int I_read_one_signature(FILE *fd, struct Signature *S);
int I_read_signatures(FILE *fd, struct Signature *S);
int I_write_signatures(FILE *fd, struct Signature *S);
/* sig2cats.cpp */
int I_signature_to_cats(struct Signature *S, struct Categories *cats);
/* sigfile.cpp */
int I_ask_signature_file_any(char *prompt, char *group, char *subgroup, char *name);
int I_ask_signature_file_old(char *prompt, char *group, char *subgroup, char *name);
FILE *I_fopen_signature_file_new(char *group, char *subgroup, char *name);
FILE *I_fopen_signature_file_old(char *group, char *subgroup, char *name);
/* sigset.cpp */
int I_SigSetNClasses(struct SigSet *S);
struct ClassData *I_AllocClassData(struct SigSet *S, struct ClassSig *C, int npixels);
int I_InitSigSet(struct SigSet *S);
int I_SigSetNBands(struct SigSet *S, int nbands);
struct ClassSig *I_NewClassSig(struct SigSet *S);
struct SubSig *I_NewSubSig(struct SigSet *S, struct ClassSig *C);
int I_ReadSigSet(FILE *fd, struct SigSet *S);
int I_SetSigTitle(struct SigSet *S, const char *title);
const char *I_GetSigTitle(struct SigSet *S);
int I_SetClassTitle(struct ClassSig *C, const char *title);
const char *I_GetClassTitle(struct ClassSig *signature);
int I_WriteSigSet(FILE *fd, struct SigSet *S);
/* sigsetfile.cpp */
int I_ask_sigset_file_any(char *prompt, char *group, char *subgroup, char *name);
int I_ask_sigset_file_old(char *prompt, char *group, char *subgroup, char *name);
FILE *I_fopen_sigset_file_new(char *group, char *subgroup, char *name);
FILE *I_fopen_sigset_file_old(char *group, char *subgroup, char *name);
/* tape_info.cpp */
int I_clear_tape_info(struct Tape_Info *tape_info);
int I_edit_tape_info(struct Tape_Info *tape_info);
/* target.cpp */
int I_get_target(char *group, char *location, char *mapset);
int I_put_target(char *group, char *location, char *mapset);
/* title.cpp */
int I_get_group_title(char *group, char *title, int length);
int I_put_group_title(char *group, char *title);
/* v_exec.cpp */
int I_v_exec(void);
/* var.cpp */
double I_variance(double sum, double sum2, int n);
double I_stddev(double sum, double sum2, int n);
/* vask_group.cpp */
int I_vask_group_new(char **info, char *group, char *cancel_message);
int I_vask_group_old(char **info, char *group, char *cancel_message);
int I_vask_subgroup_new(char **info, char *group, char *subgroup, int both, char *cancel_message);
int I_vask_subgroup_old(char **info, char *group, char *subgroup, int both, char *cancel_message);
