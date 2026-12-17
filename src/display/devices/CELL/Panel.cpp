/* Saves all bit plane information for the screen area
 * described by top, bottom, left, and right borders.  Associates
 * the saved information with the string "name".  This name is a
 * local system file name which may actually be used to store the
 * image.   The last part of the name can be parsed off and used as
 * a pointer name to the saved image.
 */

#include <cstdio>

#include "gis.h"
#include "cell.h"

int Panel_save(char *name, int top, int bottom, int left, int right)
{
    int width, height;
    int bytes, xoffset, depth;
    unsigned char *buff;
    std::FILE *panel;
    int i;

    /* Adjust panel edges if outside window necessary */
    if (top < screen_top)
        top = screen_top;
    if (bottom > screen_bottom)
        bottom = screen_bottom;
    if (left < screen_left)
        left = screen_left;
    if (right > screen_right)
        right = screen_right;

    if (top >= bottom || left >= right)
        return -1;

    height = bottom - top;
    width = right - left;

    bytes = width;
    xoffset = 0;
    depth = 8;

    /* open the file */
    panel = std::fopen(name, "wb");
    if (!panel)
    {
	perror("unable to create panel file");
	return -1;
    }

    /* write the header */
    const int header[] = {left, top, width, height, bytes, xoffset, depth};
    if (std::fwrite(header, sizeof(int), 7, panel) != 7)
    {
        std::fclose(panel);
        return -1;
    }

    buff = static_cast<unsigned char *>(G_malloc(bytes));

    /* write the data */
    for (i = 0; i < height; i++)
    {
	get_row(top + i, left, left + width, buff);
        if (std::fwrite(buff, 1, bytes, panel) != static_cast<std::size_t>(bytes))
            break;
    }

    G_free(buff);

    const int status = std::fclose(panel);
    return i == height && status == 0 ? 0 : -1;
}

int Panel_restore(char *name)
{
    int left, top, width, height;
    int bytes;
    unsigned char *buff;
    std::FILE *panel;
    int i;

    /* open the file */
    panel = std::fopen(name, "rb");
    if (!panel)
    {
	perror("unable to open panel file");
	return -1;
    }

    /* read the header */
    int header[7];
    if (std::fread(header, sizeof(int), 7, panel) != 7)
    {
        std::fclose(panel);
        return -1;
    }
    left = header[0];
    top = header[1];
    width = header[2];
    height = header[3];
    bytes = header[4];
    if (left < screen_left || left >= screen_right || top < screen_top ||
        top >= screen_bottom || width <= 0 || width > screen_right - left ||
        height <= 0 || height > screen_bottom - top || bytes != width ||
        header[5] != 0 || header[6] != 8)
    {
        std::fclose(panel);
        return -1;
    }

    buff = static_cast<unsigned char *>(G_malloc(bytes));

    /* read the data */
    for (i = 0; i < height; i++)
    {
        if (std::fread(buff, 1, bytes, panel) != static_cast<std::size_t>(bytes))
            break;
	put_row(top + i, left, left + width, buff);
    }

    G_free(buff);

    const int status = std::fclose(panel);
    return i == height && status == 0 ? 0 : -1;
}

int Panel_delete(char *name)
{
    std::remove(name);
    return 0;
}
