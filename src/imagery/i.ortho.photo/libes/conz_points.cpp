#include <cstddef>
#include <limits>

#include "imagery.h"
#include "orthophoto.h"

/* read the control points from group file "Con_POINTS" into */
/* the struct Con_Points */
int I_read_con_points (FILE *fd, struct Ortho_Control_Points *cp)
{
    char buf[300];
    double e1,e2,n1,n2,z1,z2;
    int status;

    Ortho_Control_Points parsed{};
    bool valid = true;

/* read the control point lines. format is (on one line):
   photo_x        photo_y         -CFL
   control_east control_north  control_elev  status(1=ok)
*/


    while (G_getl (buf, sizeof buf, fd))
    {
        G_strip(buf);
        if (*buf == '#' || *buf == 0) continue;
        if (sscanf (buf, "%lf%lf%lf%lf%lf%lf%d",
            &e1, &n1, &z1, &e2, &n2, &z2, &status) ==  7)
            I_new_con_point (&parsed, e1, n1, z1, e2, n2, z2, status);
        else
        {
            valid = false;
            break;
        }
    }

    if (!valid || ferror(fd))
    {
        G_free(parsed.e1);
        G_free(parsed.n1);
        G_free(parsed.z1);
        G_free(parsed.e2);
        G_free(parsed.n2);
        G_free(parsed.z2);
        G_free(parsed.status);
        return -4;
    }
    *cp = parsed;

    return 1;
}

int I_new_con_point (struct Ortho_Control_Points *cp,
    double e1, double n1, double z1,
    double e2, double n2, double z2, int status)
{
    int i;
    std::size_t size;

    if (status < 0) return 1;
    if (cp->count < 0 || cp->count >= std::numeric_limits<int>::max() - 1 ||
        static_cast<std::size_t>(cp->count) >= std::numeric_limits<std::size_t>::max() / sizeof(double))
        G_fatal_error("Too many orthophoto control points");
    i = cp->count++;
    size =  static_cast<std::size_t>(cp->count) * sizeof(double) ;
    cp->e1 = (double *) G_realloc (cp->e1, size);
    cp->e2 = (double *) G_realloc (cp->e2, size);
    cp->n1 = (double *) G_realloc (cp->n1, size);
    cp->n2 = (double *) G_realloc (cp->n2, size);
    cp->z1 = (double *) G_realloc (cp->z1, size);
    cp->z2 = (double *) G_realloc (cp->z2, size);

    size =  static_cast<std::size_t>(cp->count) * sizeof(int) ;
    cp->status = (int *) G_realloc (cp->status, size);

    cp->e1[i] = e1;
    cp->e2[i] = e2;
    cp->n1[i] = n1;
    cp->n2[i] = n2;
    cp->z1[i] = z1;
    cp->z2[i] = z2;

    cp->status[i] = status;

    return 0;
}

int I_write_con_points (FILE *fd, struct Ortho_Control_Points *cp)
{
    int i;

    fprintf (fd,"# %7s %15s %30s %15s %9s status\n","","photo","","control","");
    fprintf (fd,"# %15s %15s  %15s %15s %15s %15s   (1=ok)\n","x","y","-cfl","east","north","elev.");
    fprintf (fd,"#\n");
    for (i = 0; i < cp->count; i++)
        if (cp->status[i] >= 0)
            fprintf (fd, "  %15f %15f %15f %15f %15f %15f %4d\n",
                cp->e1[i], cp->n1[i], cp->z1[i],
                cp->e2[i], cp->n2[i],  cp->z2[i], cp->status[i]);

    return ferror(fd) ? -1 : 0;
}

int I_get_con_points (char *group, struct Ortho_Control_Points *cp)
{
    FILE *fd;
    int stat;

    char element[] = "CONTROL_POINTS";
    fd = I_fopen_group_file_old(group, element);
    if (fd == NULL)
    {
        G_warning("unable to open control point (Z) file for group [%s in %s]", group, G_mapset());
        return 0;
    }

    stat = I_read_con_points (fd, cp);
    fclose (fd);
    if (stat < 0)
    {
        G_warning("bad format in control point file for group [%s in %s]", group, G_mapset());
        return 0;
    }
    return 1;
}

int I_put_con_points (char *group, struct Ortho_Control_Points *cp)
{
    FILE *fd;

    char element[] = "CONTROL_POINTS";
    fd = I_fopen_group_file_new(group, element);
    if (fd == NULL)
    {
        G_warning("unable to create control point file for group [%s in %s]", group, G_mapset());
        return 0;
    }

    const int status = I_write_con_points(fd, cp);
    return fclose(fd) == 0 && status == 0;
}

int I_convert_con_points (char *group, struct Ortho_Control_Points *con_cp,
    struct Ortho_Control_Points *photo_cp, double E12[3], double N12[3])
{
    FILE *fd;
    int i, stat, status;
    double e1,e2,n1,n2,z1,z2,e0,n0;


    char element[] = "CONTROL_POINTS";
    fd = I_fopen_group_file_old(group, element);
    if (fd == NULL)
    {
        G_warning("unable to open control point (Z) file for group [%s in %s]", group, G_mapset());
        return 0;
    }

    stat = I_read_con_points (fd, con_cp);
    fclose (fd);
    if (stat < 0)
    {
        G_warning("bad format in control point file for group [%s in %s]", group, G_mapset());
        return 0;
    }

    /* convert to photo coordinates, given E12, N12 */
    Ortho_Control_Points converted{};
    for (i = 0; i < con_cp->count; i++)  {
        status = con_cp->status[i];
        e1 = con_cp->e1[i];
        n1 = con_cp->n1[i];
        z1 = con_cp->z1[i];
        e2 = con_cp->e2[i];
        n2 = con_cp->n2[i];
        z2 = con_cp->z2[i];

        I_georef  (e1,n1,&e0, &n0, E12, N12);
        /* I_new_con_point (photo_cp, e0,n0,z1,e2,n2,z2,status); */
        I_new_con_point (&converted, e0,n0,z1,e2,n2,z2,status);
      }

    *photo_cp = converted;
    return 1;
}
