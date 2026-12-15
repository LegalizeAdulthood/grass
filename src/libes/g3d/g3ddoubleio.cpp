#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <gis/gis_fd.h>
#include "grass_xdr.h"
#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

int
G3d_writeDoubles (int fd, int useXdr, double *i, int nofNum)
{
   unsigned char xdrDoubleBuf[G3D_XDR_DOUBLE_LENGTH * 1024];

   if (nofNum <= 0)
     G3d_fatalError ("G3d_writeDoubles: nofNum out of range");

   if (useXdr == G3D_NO_XDR)
   {
     if (gis_fd_write (fd, i, sizeof (double) * nofNum) != sizeof (double) * nofNum)
     {
       G3d_error ("G3d_writeDoubles: writing to file failed");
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
       grass_xdr::encode_double(xdrDoubleBuf + index * G3D_XDR_DOUBLE_LENGTH, i[index]);

     if (gis_fd_write (fd, xdrDoubleBuf, G3D_XDR_DOUBLE_LENGTH * n) !=
	 G3D_XDR_DOUBLE_LENGTH * n) {
       G3d_error ("G3d_writeDoubles: writing xdr to file failed");
       return 0;
     }

     nofNum -= n;
     i += n;
   } while (nofNum);

   return 1;
}

/*---------------------------------------------------------------------------*/

int
G3d_readDoubles (int fd, int useXdr, double *i, int nofNum)
{
  unsigned char xdrDoubleBuf[G3D_XDR_DOUBLE_LENGTH * 1024];

  if (nofNum <= 0)
    G3d_fatalError ("G3d_readDoubles: nofNum out of range");

  if (useXdr == G3D_NO_XDR)
  {
    if (gis_fd_read (fd, i, sizeof (double) * nofNum) != sizeof (double) * nofNum)
    {
      G3d_error ("G3d_readDoubles: reading from file failed");
      return 0;
    }
    else
    {
      return 1;
    }
  }

  do {
    const int n = ((nofNum - 1) % 1024) + 1;

    if (gis_fd_read (fd, xdrDoubleBuf, G3D_XDR_DOUBLE_LENGTH * n) !=
	G3D_XDR_DOUBLE_LENGTH * n) {
      G3d_error ("G3d_readDoubles: reading xdr from file failed");
      return 0;
    }

    for (int index = 0; index < n; index++)
      i[index] = grass_xdr::decode_double(xdrDoubleBuf + index * G3D_XDR_DOUBLE_LENGTH);

    nofNum -= n;
    i += n;
  } while (nofNum);

  return 1;
}
