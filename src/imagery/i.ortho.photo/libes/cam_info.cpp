#include <charconv>
#include <cmath>
#include <cstddef>
#include <string.h>
#include "orthophoto.h"
#include "ortholib.h"

namespace
{
bool field(FILE *file, const char *prefix, char value[], std::size_t size)
{
    char line[256];
    if (!fgets(line, sizeof(line), file))
        return false;
    line[strcspn(line, "\r\n")] = '\0';
    G_strip(line);
    const std::size_t prefix_length = strlen(prefix);
    if (strncmp(line, prefix, prefix_length) != 0 ||
        (line[prefix_length] && line[prefix_length] != ' ' && line[prefix_length] != '\t'))
        return false;
    char *data = line + prefix_length;
    G_strip(data);
    if (strlen(data) >= size)
        return false;
    strcpy(value, data);
    return true;
}

bool number(FILE *file, const char *key, double &value)
{
    char text[64], rest;
    return field(file, key, text, sizeof(text)) &&
           sscanf(text, "%lf %c", &value, &rest) == 1 && std::isfinite(value);
}
}

int I_read_cam_info(FILE *file, Ortho_Camera_File_Ref *camera)
{
    Ortho_Camera_File_Ref parsed{};
    char count[20], rest;
    const int capacity = static_cast<int>(sizeof(parsed.fiducials) / sizeof(parsed.fiducials[0]));
    if (!field(file, "CAMERA NAME", parsed.cam_name, sizeof(parsed.cam_name)) ||
        !field(file, "CAMERA ID", parsed.cam_id, sizeof(parsed.cam_id)) ||
        !number(file, "CAMERA XP", parsed.Xp) || !number(file, "CAMERA YP", parsed.Yp) ||
        !number(file, "CAMERA CFL", parsed.CFL) ||
        !field(file, "NUM FID", count, sizeof(count)))
        return -1;
    const char *end = count + strlen(count);
    const std::from_chars_result fiducials = std::from_chars(count, end, parsed.num_fid);
    if (fiducials.ec != std::errc{} || fiducials.ptr != end ||
        parsed.num_fid < 0 || parsed.num_fid > capacity)
        return -1;

    char line[256];
    for (int index = 0; index < parsed.num_fid; index++)
    {
        Ortho_Camera_File_Ref::Fiducial &point = parsed.fiducials[index];
        if (!fgets(line, sizeof(line), file) ||
            sscanf(line, "%29s %lf %lf %c", point.fid_id, &point.Xf, &point.Yf, &rest) != 3 ||
            !std::isfinite(point.Xf) || !std::isfinite(point.Yf))
            return -1;
    }
    *camera = parsed;
    return 1;
}

int I_new_fid_point (
    struct Ortho_Camera_File_Ref *cam_info,
    char fid_id[30], double Xf, double Yf)
{
    return 0;
}

int I_write_cam_info (FILE *fd, struct Ortho_Camera_File_Ref *cam_info)
{
    int i;

    const int capacity = static_cast<int>(
        sizeof(cam_info->fiducials) / sizeof(cam_info->fiducials[0]));
    if (cam_info->num_fid < 0 || cam_info->num_fid > capacity)
        return -1;
    fprintf (fd,"CAMERA NAME   %s \n",cam_info->cam_name);
    fprintf (fd,"CAMERA ID     %s \n",cam_info->cam_id);
    fprintf (fd,"CAMERA XP     %f \n",cam_info->Xp);
    fprintf (fd,"CAMERA YP     %f \n",cam_info->Yp);
    fprintf (fd,"CAMERA CFL    %f \n",cam_info->CFL);
    fprintf (fd,"NUM FID       %d \n",cam_info->num_fid);
    for (i = 0; i < cam_info->num_fid; i++)
        fprintf (fd, "  %5s %15f %15f \n",
                cam_info->fiducials[i].fid_id,
                cam_info->fiducials[i].Xf,
                cam_info->fiducials[i].Yf);

    return ferror(fd) ? -1 : 0;
}

int
I_get_cam_info (char *camera, struct Ortho_Camera_File_Ref *cam_info)
{
    FILE *fd;
    int stat;

    fd = I_fopen_cam_file_old (camera);
    if (fd == NULL)
    {
        G_warning("Unable to open camera file %s in %s", camera, G_mapset());
        return 0;
    }

    stat = I_read_cam_info (fd, cam_info);
    fclose (fd);
    if (stat < 0)
    {
        G_warning("Bad format in camera file %s in %s", camera, G_mapset());
        return 0;
    }
    return 1;
}

int
I_put_cam_info (char *camera, struct Ortho_Camera_File_Ref *cam_info)
{
    FILE *fd;

    fd = I_fopen_cam_file_new (camera);
    if (fd == NULL)
    {
        G_warning("Unable to open camera file %s in %s", camera, G_mapset());
        return 0;
    }

    const int status = I_write_cam_info(fd, cam_info);
    return fclose(fd) == 0 && status == 0;
}
