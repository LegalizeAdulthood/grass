#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <gis/gis_fd.h>
#include "grass_xdr.h"
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

int
G3d_writeInts (int fd, int useXdr, int *i, int nofNum)
{
  unsigned char xdrIntBuf[G3D_XDR_INT_LENGTH * 1024];

  if (nofNum <= 0)
    G3d_fatalError ("G3d_writeInts: nofNum out of range");

  if (useXdr == G3D_NO_XDR)
  {
    if (gis_fd_write (fd, i, sizeof (int) * nofNum) != sizeof (int) * nofNum)
    {
      G3d_error ("G3d_writeInts: writing to file failed");
      return 0;
    }
    else
    {
      return 1;
    }
  }

  do {
    const int n = ((nofNum - 1) % 1024) + 1;

    for (int index = 0; index < n; index++)
      grass_xdr::encode_integer(xdrIntBuf + index * G3D_XDR_INT_LENGTH, i[index]);

    if (gis_fd_write (fd, xdrIntBuf, G3D_XDR_INT_LENGTH * n) !=
	G3D_XDR_INT_LENGTH * n) {
      G3d_error ("G3d_writeInts: writing xdr to file failed");
      return 0;
    }

    nofNum -= n;
    i += n;
  } while (nofNum);

  return 1;
}

/*---------------------------------------------------------------------------*/

int
G3d_readInts (int fd, int useXdr, int *i, int nofNum)
{
   unsigned char xdrIntBuf[G3D_XDR_INT_LENGTH * 1024];

  if (nofNum <= 0)
    G3d_fatalError ("G3d_readInts: nofNum out of range");

  if (useXdr == G3D_NO_XDR)
  {
    if (gis_fd_read (fd, i, sizeof (int) * nofNum) != sizeof (int) * nofNum)
    {
      G3d_error ("G3d_readInts: reading from file failed");
      return 0;
    }
    else
    {
      return 1;
    }
  }

  do {
    const int n = ((nofNum - 1) % 1024) + 1;

    if (gis_fd_read (fd, xdrIntBuf, G3D_XDR_INT_LENGTH * n) !=
	G3D_XDR_INT_LENGTH * n) {
      G3d_error ("G3d_readInts: reading xdr from file failed");
      return 0;
    }

    for (int index = 0; index < n; index++)
      i[index] = grass_xdr::decode_integer(xdrIntBuf + index * G3D_XDR_INT_LENGTH);

    nofNum -= n;
    i += n;
  } while (nofNum);

  return 1;
}
