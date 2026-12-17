#include <stdio.h>
#include <stdarg.h>
#include <cstdlib>
#include <limits>
#include <vector>
#include "gis.h"
/* modified from dynamem.c on 4/29/91 C. Bouman */

/*
 * multialloc( s, d,  dn, dn ....) allocates a d dimensional array, whose
 * dimensions are stored in a list starting at d1. Each array element is
 * of size s.
 */

namespace
{
std::size_t product(std::size_t first, std::size_t second)
{
    if (!first || !second || first > std::numeric_limits<std::size_t>::max() / second)
        G_fatal_error("Invalid multidimensional image size");
    return first * second;
}
}

char *multialloc(unsigned int element_size, int depth, ...)
{
    if (depth < 1 || element_size == 0)
        G_fatal_error("Invalid multidimensional image size");

    std::vector<std::size_t> widths;
    widths.reserve(depth);
    va_list args;
    va_start(args, depth);
    for (int dimension = 0; dimension < depth; dimension++)
    {
        const int width = va_arg(args, int);
        if (width < 1)
        {
            va_end(args);
            G_fatal_error("Invalid multidimensional image size");
            return nullptr;
        }
        widths.push_back(static_cast<std::size_t>(width));
    }
    va_end(args);

    /* Build one pointer table per dimension and one contiguous data block. */
    std::vector<char *> layers(depth);
    std::size_t count = 1;
    for (int dimension = 0; dimension < depth; dimension++)
    {
        count = product(count, widths[dimension]);
        const std::size_t stride = dimension + 1 < depth ? sizeof(char *) : element_size;
        layers[dimension] = static_cast<char *>(G_malloc(product(count, stride)));
    }

    count = 1;
    for (int dimension = 0; dimension + 1 < depth; dimension++)
    {
        count = product(count, widths[dimension]);
        const std::size_t item = dimension + 2 < depth ? sizeof(char *) : element_size;
        const std::size_t stride = product(widths[dimension + 1], item);
        char **table = reinterpret_cast<char **>(layers[dimension]);
        /* Each pointer advances by a complete subarray in the next table. */
        for (std::size_t index = 0; index < count; index++)
            table[index] = layers[dimension + 1] + index * stride;
    }
    return layers.front();
}

/*
 * multifree releases all memory that we have already declared analogous to
 * free() when using malloc()
 */
void multifree(char *array, int depth)
{
    for (int dimension = 0; array && dimension < depth; dimension++)
    {
        char *next = dimension + 1 < depth ? *reinterpret_cast<char **>(array) : nullptr;
        G_free(array);
        array = next;
    }
}

unsigned char **get_img (int wd, int ht, int size)
{
        char  *pt;

        if( (pt=multialloc(size,2,ht,wd))==NULL) {
          fprintf(stderr, "get_img: out of memory\n");
          exit(-1);
          }
        return((unsigned char **)pt);
}

void free_img (unsigned char **pt)
{
        multifree((char *)pt,2);
}
