#include "imagery.h"

int I_get_group_title (
    char *group,
    char *title,int n)
{
    FILE *fd;

    *title = 0;
    G_suppress_warnings(1);
    char filename[] = "TITLE";
    fd = I_fopen_group_file_old (group, filename);
    G_suppress_warnings(0);
    if (fd != NULL)
    {
	G_getl (title, n, fd);
	fclose (fd);
    }
    return fd != NULL;
}

int I_put_group_title (
    char *group,
    char *title)
{
    FILE *fd;
    char filename[] = "TITLE";
    fd = I_fopen_group_file_new (group, filename);
    if (fd != NULL)
    {
	fprintf (fd, "%s\n", title);
	fclose (fd);
    }
    return fd != NULL;
}
