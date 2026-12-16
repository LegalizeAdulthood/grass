/* describe.cpp */
int set_quartiles(int enabled);
int set_quiet(int quiet);
int load_cached_sites(FILE *stream, int in_region);
int load_sites_stats(FILE *stream, int in_region);
int site_mem(Site *site);
int compress_cached_site(Site *site);
int addto_stats(Site *, int);
void sites_describe(void);
int free_cached_sites(void);
int do_new_sites(char *name, char *mapset, int in_region);
