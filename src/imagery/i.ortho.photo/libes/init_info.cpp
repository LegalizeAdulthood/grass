/* init_info.c */

#include <cmath>
#include <cstring>

#include "orthophoto.h"

namespace
{
bool read_number(FILE *file, const char *key, double &value)
{
    char line[160], extra;
    if (!fgets(line, sizeof(line), file))
        return false;
    G_strip(line);
    const std::size_t length = strlen(key);
    return !strncmp(line, key, length) && line[length] == ' ' &&
           sscanf(line + length, "%lf %c", &value, &extra) == 1 && std::isfinite(value);
}
}

int I_read_init_info(FILE *file, Ortho_Camera_Exp_Init *exposure)
{
    Ortho_Camera_Exp_Init parsed{};
    if (!read_number(file, "INITIAL XC", parsed.XC_init) ||
        !read_number(file, "INITIAL YC", parsed.YC_init) ||
        !read_number(file, "INITIAL ZC", parsed.ZC_init) ||
        !read_number(file, "INITIAL OMEGA", parsed.omega_init) ||
        !read_number(file, "INITIAL PHI", parsed.phi_init) ||
        !read_number(file, "INITIAL KAPPA", parsed.kappa_init) ||
        !read_number(file, "VARIANCE XC", parsed.XC_var) ||
        !read_number(file, "VARIANCE YC", parsed.YC_var) ||
        !read_number(file, "VARIANCE ZC", parsed.ZC_var) ||
        !read_number(file, "VARIANCE OMEGA", parsed.omega_var) ||
        !read_number(file, "VARIANCE PHI", parsed.phi_var) ||
        !read_number(file, "VARIANCE KAPPA", parsed.kappa_var))
        return -1;

    char line[160], extra;
    if (!fgets(line, sizeof(line), file))
        return -1;
    G_strip(line);
    if (sscanf(line, "STATUS (1=OK, 0=NOT OK) %1d %c", &parsed.status, &extra) != 1 ||
        (parsed.status != 0 && parsed.status != 1))
        return -1;
    *exposure = parsed;
    return 1;
}

int I_write_init_info (FILE *fd, struct Ortho_Camera_Exp_Init *init_info)
{
    fprintf (fd,"INITIAL XC    %f \n",init_info->XC_init);
    fprintf (fd,"INITIAL YC    %f \n",init_info->YC_init);
    fprintf (fd,"INITIAL ZC    %f \n",init_info->ZC_init);
    fprintf (fd,"INITIAL OMEGA %f \n",init_info->omega_init);
    fprintf (fd,"INITIAL PHI   %f \n",init_info->phi_init);
    fprintf (fd,"INITIAL KAPPA %f \n",init_info->kappa_init);

    fprintf (fd,"VARIANCE XC    %f \n",init_info->XC_var);
    fprintf (fd,"VARIANCE YC    %f \n",init_info->YC_var);
    fprintf (fd,"VARIANCE ZC    %f \n",init_info->ZC_var);
    fprintf (fd,"VARIANCE OMEGA %f \n",init_info->omega_var);
    fprintf (fd,"VARIANCE PHI   %f \n",init_info->phi_var);
    fprintf (fd,"VARIANCE KAPPA %f \n",init_info->kappa_var);
    fprintf (fd,"STATUS (1=OK, 0=NOT OK) %d \n",init_info->status);

    return ferror(fd) ? -1 : 0;
}

int I_get_init_info (char *group, struct Ortho_Camera_Exp_Init *init_info)
{
    FILE *fd;
    int stat;

    fd = I_fopen_group_init_old (group);
    if (fd == NULL)
    {
        G_warning("Unable to open initial exposure for %s in %s", group, G_mapset());
        return 0;
    }

    stat = I_read_init_info (fd, init_info);
    fclose (fd);
    if (stat < 0)
    {
        G_warning("Bad initial exposure format for %s in %s", group, G_mapset());
        return 0;
    }
    return 1;
}

int I_put_init_info (char *group, struct Ortho_Camera_Exp_Init *init_info)
{
    FILE *fd;

    fd = I_fopen_group_init_new (group);
    if (fd == NULL)
    {
        G_warning("Unable to open initial exposure for %s in %s", group, G_mapset());
        return 0;
    }

    const int status = I_write_init_info(fd, init_info);
    return fclose(fd) == 0 && status == 0;
}
