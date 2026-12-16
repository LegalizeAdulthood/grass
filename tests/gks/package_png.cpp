#include <gks/gks.h>
#include <gks/gkserror.h>
#include <gks/hershey_fonts.h>
#include <png.h>

#include <cstdio>
#include <filesystem>
#include <vector>

namespace {

bool draw_scene(const char *path)
{
    constexpr Gint workstation = 1;
    if (gopengks(stderr, 0) != GERROR_NONE
        || gopenws(workstation, path, GWSTYPE_PNG) != GERROR_NONE
        || gactivatews(workstation) != GERROR_NONE)
    {
        gemergencyclosegks();
        return false;
    }

    Gpoint corner[] = {{0.2f, 0.7f}, {0.2f, 0.3f}, {0.6f, 0.3f}};
    Gpoint origin = {0.6f, 0.55f};
    Gcobundl red = {1.0f, 0.0f, 0.0f};
    Gcobundl blue = {0.0f, 0.0f, 1.0f};
    Gtxfp font = {GTXF_HERSHEY_FUTURAL, GP_STROKE};
    Gasfs aspects{};
    if (ginqasf(&aspects) != GERROR_NONE)
    {
        gemergencyclosegks();
        return false;
    }

    aspects.ln_color = GINDIVIDUAL;
    aspects.tx_color = GINDIVIDUAL;
    aspects.tx_fp = GINDIVIDUAL;
    if (gsetasf(&aspects) != GERROR_NONE
        || gsetcolorrep(workstation, 2, &red) != GERROR_NONE
        || gsetcolorrep(workstation, 3, &blue) != GERROR_NONE
        || gsetlinecolorind(2) != GERROR_NONE
        || gpolyline(3, corner) != GERROR_NONE
        || gsettextcolorind(3) != GERROR_NONE
        || gsettextfontprec(&font) != GERROR_NONE
        || gsetcharheight(0.18f) != GERROR_NONE
        || gtext(&origin, "A") != GERROR_NONE
        || gdeactivatews(workstation) != GERROR_NONE
        || gclosews(workstation) != GERROR_NONE
        || gclosegks() != GERROR_NONE)
    {
        gemergencyclosegks();
        return false;
    }
    return true;
}

bool contains_scene(const char *path)
{
    png_image image{};
    image.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&image, path))
    {
        std::fprintf(stderr, "Cannot open GKS PNG: %s\n", image.message);
        return false;
    }

    image.format = PNG_FORMAT_RGBA;
    std::vector<png_byte> pixels(PNG_IMAGE_SIZE(image));
    const bool decoded = png_image_finish_read(&image, nullptr, pixels.data(), 0,
                                               nullptr) != 0;
    if (!decoded)
        std::fprintf(stderr, "Cannot decode GKS PNG: %s\n", image.message);
    png_image_free(&image);
    if (!decoded)
        return false;

    unsigned int red_pixels = 0;
    unsigned int blue_pixels = 0;
    for (std::size_t i = 0; i < pixels.size(); i += 4)
    {
        red_pixels += pixels[i] > 200 && pixels[i + 1] < 60
            && pixels[i + 2] < 60 && pixels[i + 3] > 200;
        blue_pixels += pixels[i] < 60 && pixels[i + 1] < 60
            && pixels[i + 2] > 200 && pixels[i + 3] > 200;
    }
    if (red_pixels < 20 || blue_pixels < 20)
    {
        std::fprintf(stderr, "GKS PNG has %u red and %u blue pixels\n",
                     red_pixels, blue_pixels);
        return false;
    }
    return true;
}

} // namespace

int main(int argc, char *argv[])
{
    if (argc != 2)
        return 1;
    std::error_code error;
    std::filesystem::remove(argv[1], error);
    if (error)
    {
        std::fprintf(stderr, "Cannot remove prior GKS PNG: %s\n",
                     error.message().c_str());
        return 1;
    }
    return draw_scene(argv[1]) && contains_scene(argv[1]) ? 0 : 1;
}
