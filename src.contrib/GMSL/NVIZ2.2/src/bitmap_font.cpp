#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <togl.h>
#include "interface.h"

Togl *nviz_canvas(void);
int select_font(const char *name);
int get_font_char(int character, int *count, char **x, char **y);

namespace
{
using FontKey = std::pair<std::string, int>;
std::map<FontKey, GLuint> fonts;

void stroke(std::vector<GLubyte> &bitmap, int width, int height,
            int x, int y, int end_x, int end_y)
{
    const int stride = (width + 7) / 8;
    const int dx = std::abs(end_x - x);
    const int dy = -std::abs(end_y - y);
    const int x_step = x < end_x ? 1 : -1;
    const int y_step = y < end_y ? 1 : -1;
    int error = dx + dy;
    for (;;) {
        if (x >= 0 && x < width && y >= 0 && y < height)
            bitmap[y * stride + x / 8] |= 0x80 >> (x % 8);
        if (x == end_x && y == end_y)
            break;
        const int doubled = error * 2;
        if (doubled >= dy) {
            error += dy;
            x += x_step;
        }
        if (doubled <= dx) {
            error += dx;
            y += y_step;
        }
    }
}
} // namespace

void delete_font_lists(void)
{
    for (const std::pair<const FontKey, GLuint> &font : fonts)
        glDeleteLists(font.second, 128);
    fonts.clear();
}

GLuint load_font(const char *face, int size)
{
    Togl *canvas = nviz_canvas();
    if (!canvas)
        return 0;
    Togl_MakeCurrent(canvas);

    const std::string description(face);
    const char *name = description.find("italic") != std::string::npos ? "italicc"
        : description.find("bold") != std::string::npos ? "romand" : "romans";
    size = std::clamp(size, 6, 96);
    const FontKey font{name, size};
    const std::map<FontKey, GLuint>::const_iterator existing = fonts.find(font);
    if (existing != fonts.end())
        return existing->second;

    const GLuint base = glGenLists(128);
    if (!base)
        return 0;
    select_font(name);
    const double scale = size / 22.0;
    const int width = 2 * size;
    const int height = 2 * size;
    const int baseline = size / 2;
    glPushClientAttrib(GL_CLIENT_PIXEL_STORE_BIT);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (int character = 32; character < 127; ++character) {
        int count = 0;
        char *x = nullptr;
        char *y = nullptr;
        get_font_char(character, &count, &x, &y);
        std::vector<GLubyte> bitmap((width + 7) / 8 * height, 0);
        int last_x = 0;
        int last_y = 0;
        bool move = true;
        for (int point = 1; point < count; ++point) {
            if (x[point] == ' ') {
                move = true;
                continue;
            }
            const int next_x = std::lround((x[point] - x[0]) * scale);
            const int next_y = baseline + std::lround(('R' - y[point]) * scale);
            if (!move)
                stroke(bitmap, width, height, last_x, last_y, next_x, next_y);
            last_x = next_x;
            last_y = next_y;
            move = false;
        }
        const double advance = (count ? y[0] - x[0] : 10) * scale;
        glNewList(base + character, GL_COMPILE);
        glBitmap(width, height, 0, baseline, static_cast<GLfloat>(advance), 0, bitmap.data());
        glEndList();
    }
    glPopClientAttrib();
    fonts.emplace(font, base);
    return base;
}
