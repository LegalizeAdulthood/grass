/*************************************************************
* I_list_cameras (full)
*************************************************************/
#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include "imagery.h"
#include "ortholib.h"

int I_list_cameras(int full)
{
    G_make_mapset_element("camera");
    const std::filesystem::path directory = std::filesystem::path(G_location_path()) /
        G_mapset() / "camera";
    std::vector<std::string> cameras;
    std::error_code error;
    for (const std::filesystem::directory_entry &entry :
         std::filesystem::directory_iterator(directory, error))
        if (entry.is_regular_file())
            cameras.push_back(entry.path().filename().string());
    if (error)
    {
        G_warning("Cannot read the camera directory");
        return 0;
    }

    std::sort(cameras.begin(), cameras.end());
    fprintf(stderr, "Available cameras\n---------------------------------\n");
    for (std::string &camera : cameras)
    {
        char title[100] = "";
        if (full)
            I_get_cam_title(camera.data(), title, sizeof(title));
        fprintf(stderr, "%s", camera.c_str());
        if (*title)
            fprintf(stderr, " (%s)", title);
        fprintf(stderr, "\n");
    }
    if (cameras.empty())
        fprintf(stderr, "No camera files available\n");
    fprintf(stderr, "---------------------------------\nHit RETURN to continue -->");
    char reply[1024];
    if (!fgets(reply, sizeof(reply), stdin))
        return 0;
    return 1;
}
