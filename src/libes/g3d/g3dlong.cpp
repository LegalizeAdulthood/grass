#include <g3d/G3d_intern.h>

/*---------------------------------------------------------------------------*/

int
G3d_longEncode (long *source, unsigned char *dst, int nofNums)
{
  const long *src;
  int eltLength, nBytes;
  unsigned char *dstStop, tmp;

  eltLength = G3D_LONG_LENGTH;
  nBytes = 8;

  while (eltLength--) {
    const int shift = 8 * (G3D_LONG_LENGTH - eltLength - 1);
    dstStop = dst + nofNums;
    src = source;

    while (dst != dstStop) {
      tmp = static_cast<unsigned char>(static_cast<unsigned long>(*src++) >> shift);
      if (tmp != 0) nBytes = G3D_MIN (nBytes, eltLength);
      *dst++ = tmp;
    }
  }

  return G3D_LONG_LENGTH - nBytes;
}

/*---------------------------------------------------------------------------*/

void
G3d_longDecode (unsigned char *source, long *dst, int nofNums, int longNbytes)
{
  long *dest;
  int eltLength;
  unsigned char *srcStop;

  eltLength = longNbytes;

  source += nofNums * eltLength - 1;

  eltLength--;
  srcStop = source - nofNums;
  dest = dst;
  dest += nofNums - 1;
  while (source != srcStop) {
    *dest = *source--;
    if ((eltLength >= G3D_LONG_LENGTH) && (*dest != 0))
      G3d_fatalError ("G3d_longDecode: decoded long too long");
    dest--;
  }
  
  while (eltLength--) {
    const int shift = 8 * (G3D_LONG_LENGTH - eltLength - 1);
    srcStop = source - nofNums;
    dest = dst;
    dest += nofNums - 1;
    while (source != srcStop) {
      *dest *= 256;
      *dest += *source--;
      if ((eltLength >= G3D_LONG_LENGTH) && (*dest != 0))
	G3d_fatalError ("G3d_longDecode: decoded long too long");
      dest--;
    }
  }
}
