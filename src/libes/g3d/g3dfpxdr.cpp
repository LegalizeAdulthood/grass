#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <climits>
#include "grass_xdr.h"
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

#define XDR_NULL_BYTE_0 255
#define XDR_NULL_BYTE_1 255
#define XDR_NULL_BYTE_2 255
#define XDR_NULL_BYTE_3 255
#define XDR_NULL_BYTE_4 255
#define XDR_NULL_BYTE_5 255
#define XDR_NULL_BYTE_6 255
#define XDR_NULL_BYTE_7 255

int
G3d_isXdrNullNum (unsigned char *num, int isFloat)
{
  if (*num++ != XDR_NULL_BYTE_0) return 0;
  if (*num++ != XDR_NULL_BYTE_1) return 0;
  if (*num++ != XDR_NULL_BYTE_2) return 0;
  if (*num++ != XDR_NULL_BYTE_3) return 0;

  if (isFloat) return 1;

  if (*num++ != XDR_NULL_BYTE_4) return 0;
  if (*num++ != XDR_NULL_BYTE_5) return 0;
  if (*num++ != XDR_NULL_BYTE_6) return 0;
  return (*num == XDR_NULL_BYTE_7);
}

/*---------------------------------------------------------------------------*/

int
G3d_isXdrNullFloat (float *f)
{
  return G3d_isXdrNullNum ((unsigned char *) f, 1);
}

/*---------------------------------------------------------------------------*/

int
G3d_isXdrNullDouble (double *d)
{
  return G3d_isXdrNullNum ((unsigned char *) d, 0);
}

/*---------------------------------------------------------------------------*/

void
G3d_setXdrNullNum (unsigned char *num, int isFloat)
{
  *num++ = XDR_NULL_BYTE_0;
  *num++ = XDR_NULL_BYTE_1;
  *num++ = XDR_NULL_BYTE_2;
  *num++ = XDR_NULL_BYTE_3;

  if (isFloat) return;

  *num++ = XDR_NULL_BYTE_4;
  *num++ = XDR_NULL_BYTE_5;
  *num++ = XDR_NULL_BYTE_6;
  *num = XDR_NULL_BYTE_7;
}

/*---------------------------------------------------------------------------*/

void
G3d_setXdrNullDouble (double *d)
{
  G3d_setXdrNullNum ((unsigned char *) d, 0);
}

/*---------------------------------------------------------------------------*/

void
G3d_setXdrNullFloat (float *f)
{
  G3d_setXdrNullNum ((unsigned char *) f, 1);
}

/*---------------------------------------------------------------------------*/

int
G3d_initFpXdr(G3D_Map *map, int misuseBytes)
/* nof addtl bytes allocated for the xdr array so that */
/* the array can also be (mis)used for other purposes */
{
    const int width = G3D_MAX(map->numLengthExtern, map->numLengthIntern);
    if (width <= 0 || misuseBytes < 0 || map->tileSize < 0 ||
        map->tileSize > (INT_MAX - misuseBytes) / width) {
        G3d_error("G3d_initFpXdr: invalid tile size");
        return 0;
    }

    const int length = map->tileSize * width + misuseBytes;
    if (!xdr || length > xdrLength) {
        char *buffer = static_cast<char *>(G3d_realloc(xdr, length));
        if (!buffer) {
            G3d_error("G3d_initFpXdr: error in G3d_realloc");
            return 0;
        }
        xdr = buffer;
        xdrLength = length;
    }

    return 1;
}

/*---------------------------------------------------------------------------*/

/* XDR tile conversion state shared by the initialization and copy calls. */
static char *xdrCursor;
static int storedType, bufferType, storedLength, bufferLength, useXdr;

static int G3d_initXdrCopy(G3D_Map *map, int memoryType)
{
    xdrCursor = xdr;
    useXdr = map->useXdr;
    storedType = map->type;
    bufferType = memoryType;
    storedLength = G3d_externLength(storedType);
    bufferLength = G3d_length(bufferType);
    return 1;
}

static bool G3d_xdrCopyFits(int count)
{
    if (xdrCursor && count >= 0 &&
        count <= (xdrLength - (xdrCursor - xdr)) / storedLength)
        return true;
    G3d_error("3D raster tile buffer is too small");
    return false;
}

int
G3d_initCopyToXdr(G3D_Map *map, int sourceType)
{
    return G3d_initXdrCopy(map, sourceType);
}

/*---------------------------------------------------------------------------*/

int
G3d_copyToXdr(char *source, int count)
{
    if (!G3d_xdrCopyFits(count))
        return 0;

    if (useXdr == G3D_NO_XDR) {
        G3d_copyValues(source, 0, bufferType, xdrCursor, 0, storedType, count);
        xdrCursor += count * storedLength;
        return 1;
    }

    for (int index = 0; index < count; index++) {
        unsigned char *bytes = reinterpret_cast<unsigned char *>(xdrCursor);
        if (G3d_isNullValueNum(source, bufferType))
            G3d_setXdrNullNum(bytes, storedType == G3D_FLOAT);
        else if (storedType == G3D_FLOAT) {
            float value;
            G3d_copyValues(source, 0, bufferType, reinterpret_cast<char *>(&value),
                           0, G3D_FLOAT, 1);
            grass_xdr::encode_float(bytes, value);
        } else {
            double value;
            G3d_copyValues(source, 0, bufferType, reinterpret_cast<char *>(&value),
                           0, G3D_DOUBLE, 1);
            grass_xdr::encode_double(bytes, value);
        }
        source += bufferLength;
        xdrCursor += storedLength;
    }

    return 1;
}

/*---------------------------------------------------------------------------*/

int
G3d_initCopyFromXdr(G3D_Map *map, int destinationType)
{
    return G3d_initXdrCopy(map, destinationType);
}

/*---------------------------------------------------------------------------*/

int
G3d_copyFromXdr(int count, char *destination)
{
    if (!G3d_xdrCopyFits(count))
        return 0;

    if (useXdr == G3D_NO_XDR) {
        G3d_copyValues(xdrCursor, 0, storedType, destination, 0, bufferType, count);
        xdrCursor += count * storedLength;
        return 1;
    }

    for (int index = 0; index < count; index++) {
        unsigned char *bytes = reinterpret_cast<unsigned char *>(xdrCursor);
        if (G3d_isXdrNullNum(bytes, storedType == G3D_FLOAT))
            G3d_setNullValue(destination, 1, bufferType);
        else if (storedType == G3D_FLOAT) {
            float value = grass_xdr::decode_float(bytes);
            G3d_copyValues(reinterpret_cast<char *>(&value), 0, G3D_FLOAT,
                           destination, 0, bufferType, 1);
        } else {
            double value = grass_xdr::decode_double(bytes);
            G3d_copyValues(reinterpret_cast<char *>(&value), 0, G3D_DOUBLE,
                           destination, 0, bufferType, 1);
        }
        destination += bufferLength;
        xdrCursor += storedLength;
    }

    return 1;
}
