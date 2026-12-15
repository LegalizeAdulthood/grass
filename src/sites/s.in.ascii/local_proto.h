/* get_site.c */
Site *get_site(FILE *stream, int dimensions, char *separator, int *has_category);
/* main.c */
int G_site_put_new(FILE *stream, Site *site, int has_category);
