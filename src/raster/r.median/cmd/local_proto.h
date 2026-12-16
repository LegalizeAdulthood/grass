/* median.cpp */
long median(struct stats *input);
/* read_stats.cpp */
int read_stats(FILE *source, long *base, long *cover, double *area);
/* write_rec.cpp */
int write_reclass(FILE *rules, long base, long cover, const char *label);
