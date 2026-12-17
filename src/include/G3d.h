#include "gis.h"

#ifndef GRASS_G3D_H
#define GRASS_G3D_H

#define G3D_FLOAT 0
#define G3D_DOUBLE 1
#define G3D_TILE_SAME_AS_FILE 2

#define G3D_NO_COMPRESSION 0
#define G3D_COMPRESSION 1

#define G3D_USE_LZW 1
#define G3D_NO_LZW 0

#define G3D_USE_RLE 1
#define G3D_NO_RLE 0

#define G3D_MAX_PRECISION -1

#define G3D_NO_CACHE 0
#define G3D_USE_CACHE_DEFAULT -1
#define G3D_USE_CACHE_X -2
#define G3D_USE_CACHE_Y -3
#define G3D_USE_CACHE_Z -4
#define G3D_USE_CACHE_XY -5
#define G3D_USE_CACHE_XZ -6
#define G3D_USE_CACHE_YZ -7
#define G3D_USE_CACHE_XYZ -8

#define G3D_DEFAULT_WINDOW NULL

#define G3D_DIRECTORY      "grid3"
#define G3D_CELL_ELEMENT   "cell"
#define G3D_CATS_ELEMENT   "cats"
#define G3D_RANGE_ELEMENT  "range"
#define G3D_HEADER_ELEMENT "cellhd"
#define G3D_COLOR_ELEMENT  "color"
#define G3D_COLOR2_DIRECTORY  "colr2"
#define G3D_MASK_MAP       "G3D_MASK"
#define G3D_WINDOW_ELEMENT   "WIND3"
#define G3D_DEFAULT_WINDOW_ELEMENT   "DEFAULT_WIND3"
#define G3D_WINDOW_DATABASE "windows3d"
#define G3D_PERMANENT_MAPSET "PERMANENT"

/*---------------------------------------------------------------------------*/

typedef struct {

  double north, south;
  double east, west;
  double top, bottom;

  /* dimension of data in "cells"; rows == #x; cols == #y; depths == #z */
  int rows, cols, depths;

  double ns_res, ew_res, tb_res;

  int proj;  /* Projection (see gis.h) */
  int zone;  /* Projection zone (see gis.h) */

} G3D_Region;

/*---------------------------------------------------------------------------*/


typedef struct G3D_Map G3D_Map;
typedef void (*G3D_Resample)(G3D_Map *map, int row, int column, int depth,
                             char *value, int type);

struct G3D_Map {

  char *fileName;
  char *tempName;
  char *mapset;

  /* operation performed on map */
     int operation; /* G3D_WRITE_DATA or G3D_READ_DATA */

  /* region */
     G3D_Region region;

  /* window for map */
     G3D_Region window;

  /* resmapling function used for map. default is nearest neighbor */
     G3D_Resample resampleFun;

  /* units */
     char *unit;

  /* dimension of a single tile in "cells" */
     int tileX, tileY, tileZ;

  /* # of tiles in x, y, and z direction */
     int nx, ny, nz;

  /* data file specific information */

     /* file descriptor */
        int data_fd; /* file descriptor */

     /* type in which data is stored on file */
        int type; /* G3D_DOUBLE or G3D_FLOAT */

     /* data concering the compression */
        int precision; /* G3D_MAX_PRECISION or, 0 .. 23 for float, 
		                                0 .. 52 for double */
        int compression; /* G3D_NO_COMPRESSION or G3D_USE_COMPRESSION */
        int useLzw; /* G3D_USE_LZW or G3D_NO_LZW */
        int useRle; /* G3D_USE_RLE or G3D_NO_RLE */
        int useXdr; /* G3D_USE_XDR or G3D_NO_XDR */
     
     /* pointer to first tile in file */
        int offset;

     /* pointer to the first index entry in file */
        long indexOffset;
  
     /* sizeof (long) of the system on which the file is/was written */
        int indexLongNbytes;

     /* max # bytes used in the representation of indices; this is equal to */
     /* # bytes used in the representation of "indexOffset" */
        int indexNbytesUsed;

     /* pointer to the last entry in the file */
        int fileEndPtr;
      
     /* indicates if index is stored in file; used for G3D_READ_DATA only */
        int hasIndex; /* G3D_HAS_INDEX or G3D_NO_INDEX */

  /* information concerning internal storage of data */

     /* index specific information */
        /* index[i] == the offset of tile "i" in the data file */
           long *index;

        /* tileLength[i] == # bytes used to store tile "i" */
           int *tileLength;

     /* tile specific information */

        /* type in which data is stored in memory */
           int typeIntern; /* G3D_DOUBLE or G3D_FLOAT */

     /* in non-cache mode the "data" array is used to store one tile */
        char *data;
     
     /* index of tile currently stored in "data"; -1 if none */
        int currentIndex;

     /* cache related variables */

        int useCache;   /* 1 if cache is used */
        void *cache;    /* pointer to cache structure */
        int cacheFD;    /* file discriptor of cache file -- write mode only */
        char *cacheFileName; /* filename of cache file -- write mode only */
        long cachePosLast; /* position of last entry in cache file -- write */
                           /* mode only*/

  /* range info */
     struct FPRange range;

  /* some constants stored for efficiency */
        
     /* number of bytes required to store a single value of "type" */
        int numLengthExtern;
  
     /* number of bytes required to store a single value of "typeIntern" */
        int numLengthIntern;

     /* see header.c for details */
        int clipX, clipY, clipZ;
        int tileXY, tileSize;     
        int nxy, nTiles;

  /* mask related information */

     int useMask; /* 1 if mask is used; 0 otherwise */

};

/*---------------------------------------------------------------------------*/

typedef struct G3d_cache_hash G3d_cache_hash;
typedef int (*G3D_CacheCallback)(int name, char *data, void *context);
typedef struct {

  char *elts;       /* ptr to array of elts */
  int nofElts;      /* size of "elts" */
  int eltSize;      /* size of elt in "elts" */

  int *names;       /* name[i] is the name of elts[i] */

  char *locks;      /* lock[i] == 1 iff elts[i] is locked
                       lock[i] == 0 iff elts[i] is unlocked but active
                       lock[i] == 2 iff elts[i] doesn't contain valid data */
  int autoLock;     /* 1 if auto locking is turned on */
  int nofUnlocked;  /* nof tiles which are unlocked */
  int minUnlocked;  /* min nof elts which have to remain unlocked. min = 1 */

  int *next, *prev; /* prev/next pointers for fifo */
  int first, last;  /* index (into next) of first and last elt in fifo */
                    /* first == -1 iff fifo is empty */

  G3D_CacheCallback eltRemoveFun; /* callback activated if the contents of an
			       elt needs to be removed */
  void *eltRemoveFunData;   /* pointer to user data passed along with 
			       eltRemoveFun */
  G3D_CacheCallback eltLoadFun;   /* callback activated to load contents of an elt */
  void *eltLoadFunData;     /* pointer to user data passed along with 
			       eltLoadFun */

  G3d_cache_hash *hash; /* ptr to hashTable used to relate external names to
                       internal indices (elts) */

} G3D_cache;

/*---------------------------------------------------------------------------*/

struct G3d_cache_hash {

  int nofNames;
  int *index;
  char *active;
  int lastName;
  int lastIndex;
  int lastIndexActive;

};

/*---------------------------------------------------------------------------*/


#ifdef __cplusplus
extern "C" {
#endif

/* grass/src/libes/g3d/cache.c */
void G3d_cache_reset(G3D_cache *c);
void G3d_cache_dispose(G3D_cache *c);
void *G3d_cache_new(int count, int element_size, int names,
                    G3D_CacheCallback remove, void *remove_context,
                    G3D_CacheCallback load, void *load_context);
void G3d_cache_set_removeFun(G3D_cache *cache, G3D_CacheCallback remove, void *context);
void G3d_cache_set_loadFun(G3D_cache *cache, G3D_CacheCallback load, void *context);
void *G3d_cache_new_read(int count, int element_size, int names, G3D_CacheCallback load,
                         void *context);
int G3d_cache_lock(G3D_cache *c, int name);
void G3d_cache_lock_intern(G3D_cache *c, int index);
int G3d_cache_unlock(G3D_cache *c, int name);
int G3d_cache_unlock_all(G3D_cache *c);
int G3d_cache_lock_all(G3D_cache *c);
void G3d_cache_autolock_on(G3D_cache *c);
void G3d_cache_autolock_off(G3D_cache *c);
void G3d_cache_set_minUnlock(G3D_cache *c, int nofMinUnLocked);
int G3d_cache_remove_elt(G3D_cache *c, int name);
int G3d_cache_flush(G3D_cache *c, int name);
int G3d_cache_remove_all(G3D_cache *c);
int G3d_cache_flush_all(G3D_cache *c);
char *G3d_cache_elt_ptr(G3D_cache *c, int name);
int G3d_cache_load(G3D_cache *c, int name);
int G3d_cache_get_elt(G3D_cache *c, int name, char *dst);
int G3d_cache_put_elt(G3D_cache *c, int name, char *src);
/* grass/src/libes/g3d/cachehash.c */
void G3d_cache_hash_reset(G3d_cache_hash *h);
void G3d_cache_hash_dispose(G3d_cache_hash *h);
void *G3d_cache_hash_new(int nofNames);
void G3d_cache_hash_remove_name(G3d_cache_hash *h, int name);
void G3d_cache_hash_load_name(G3d_cache_hash *h, int name, int index);
int G3d_cache_hash_name2index(G3d_cache_hash *h, int name);
/* grass/src/libes/g3d/changeprecision.c */
void G3d_changePrecision(void *handle, int precision, char *nameOut);
/* grass/src/libes/g3d/changetype.c */
void G3d_changeType(void *handle, char *nameOut);
/* grass/src/libes/g3d/filecompare.c */
void G3d_compareFiles(char *f1, char *mapset1, char *f2, char *mapset2);
/* grass/src/libes/g3d/filename.c */
void G3d_filename(char *path, const char *elementName, const char *mapName,
                  char *mapset);
/* grass/src/libes/g3d/find_grid3.c */
char *G_find_grid3(char *cell, char *mset);
/* grass/src/libes/g3d/fpcompress.c */
void G_fpcompress_printBinary(char *c, int numBits);
void G_fpcompress_dissectXdrDouble(unsigned char *numPointer);
int G_fpcompress_writeXdrNums(int fd, char *src, int nofNum, int precision,
                              char *compressBuf, int isFloat, int useRle, int useLzw);
int G_fpcompress_writeXdrFloats(int fd, char *src, int nofNum, int precision,
                                char *compressBuf, int useRle, int useLzw);
int G_fpcompress_writeXdrDouble(int fd, char *src, int nofNum, int precision,
                                char *compressBuf, int useRle, int useLzw);
int G_fpcompress_readXdrNums(int fd, char *dst, int nofNum, int fileBytes,
                             int precision, char *compressBuf, int isFloat);
int G_fpcompress_readXdrFloats(int fd, char *dst, int nofNum, int fileBytes,
                               int precision, char *compressBuf);
int G_fpcompress_readXdrDoubles(int fd, char *dst, int nofNum, int fileBytes,
                                int precision, char *compressBuf);
/* grass/src/libes/g3d/g3dalloc.c */
void *G3d_malloc(int nBytes);
void *G3d_realloc(void *ptr, int nBytes);
void G3d_free(void *buf);
/* grass/src/libes/g3d/g3dcache.c */
int G3d_initCache(G3D_Map *map, int nCached);
int G3d_disposeCache(G3D_Map *map);
int G3d_flushAllTiles(G3D_Map *map);
/* grass/src/libes/g3d/g3dcats.c */
int G3d_writeCats(char *name, struct Categories *cats);
int G3d_readCats(char *name, char *mapset, struct Categories *pcats);
/* grass/src/libes/g3d/g3dclose.c */
int G3d_closeCell(G3D_Map *map);
/* grass/src/libes/g3d/g3dcolor.c */
int G3d_removeColor(char *name);
int G3d_readColors(char *name, char *mapset, struct Colors *colors);
int G3d_writeColors(char *name, char *mapset, struct Colors *colors);
/* grass/src/libes/g3d/g3ddefaults.c */
void G3d_setCompressionMode(int doCompress, int doLzw, int doRle, int precision);
void G3d_getCompressionMode(int *doCompress, int *doLzw, int *doRle, int *precision);
void G3d_setCacheSize(int nTiles);
int G3d_getCacheSize(void);
void G3d_setCacheLimit(int nBytes);
int G3d_getCacheLimit(void);
void G3d_setFileType(int type);
int G3d_getFileType(void);
void G3d_setTileDimension(int tileX, int tileY, int tileZ);
void G3d_getTileDimension(int *tileX, int *tileY, int *tileZ);
typedef void (*G3D_ErrorHandler)(const char *message);
void G3d_setErrorFun(G3D_ErrorHandler handler);
void G3d_setUnit(char *unit);
void G3d_initDefaults(void);
/* grass/src/libes/g3d/g3ddoubleio.c */
int G3d_writeDoubles(int fd, int useXdr, double *i, int nofNum);
int G3d_readDoubles(int fd, int useXdr, double *i, int nofNum);
/* grass/src/libes/g3d/g3derror.c */
void G3d_skipError(const char *message);
void G3d_printError(const char *message);
void G3d_fatalError(const char *message);
void G3d_error(const char *message);
/* grass/src/libes/g3d/g3dfpxdr.c */
int G3d_isXdrNullNum(unsigned char *num, int isFloat);
int G3d_isXdrNullFloat(float *f);
int G3d_isXdrNullDouble(double *d);
void G3d_setXdrNullNum(unsigned char *num, int isFloat);
void G3d_setXdrNullDouble(double *d);
void G3d_setXdrNullFloat(float *f);
int G3d_initFpXdr(G3D_Map *map, int misuseBytes);
int G3d_initCopyToXdr(G3D_Map *map, int sourceType);
int G3d_copyToXdr(char *source, int count);
int G3d_initCopyFromXdr(G3D_Map *map, int destinationType);
int G3d_copyFromXdr(int count, char *destination);
/* grass/src/libes/g3d/g3dintio.c */
int G3d_writeInts(int fd, int useXdr, int *i, int nofNum);
int G3d_readInts(int fd, int useXdr, int *i, int nofNum);
/* grass/src/libes/g3d/g3dkeys.c */
int G3d_keyGetInt(struct Key_Value *keys, const char *key, int *i);
int G3d_keyGetDouble(struct Key_Value *keys, const char *key, double *d);
int G3d_keyGetString(struct Key_Value *keys, const char *key, char **returnStr);
int G3d_keyGetValue(struct Key_Value *keys, const char *key, const char *val1,
                    const char *val2, int result1, int result2, int *resultVar);
int G3d_keySetInt(struct Key_Value *keys, const char *key, int *i);
int G3d_keySetDouble(struct Key_Value *keys, const char *key, double *d);
int G3d_keySetString(struct Key_Value *keys, const char *key, char **keyValStr);
int G3d_keySetValue(struct Key_Value *keys, const char *key, const char *val1,
                    const char *val2, int keyval1, int keyval2, int *keyvalVar);
/* grass/src/libes/g3d/g3dlong.c */
int G3d_longEncode(long *source, unsigned char *dst, int nofNums);
void G3d_longDecode(unsigned char *source, long *dst, int nofNums, int longNbytes);
/* grass/src/libes/g3d/g3dmapset.c */
void G3d_makeMapsetMapDirectory(char *mapName);
/* grass/src/libes/g3d/g3dmask.c */
int G3d_maskClose(void);
int G3d_maskFileExists(void);
int G3d_maskOpenOld(void);
int G3d_maskReopen(int cache);
int G3d_isMasked(G3D_Map *map, int x, int y, int z);
void G3d_maskNum(G3D_Map *map, int x, int y, int z, void *value, int type);
void G3d_maskFloat(G3D_Map *map, int x, int y, int z, float *value);
void G3d_maskDouble(G3D_Map *map, int x, int y, int z, double *value);
void G3d_maskTile(G3D_Map *map, int tileIndex, char *tile, int type);
void G3d_maskOn(G3D_Map *map);
void G3d_maskOff(G3D_Map *map);
int G3d_maskIsOn(G3D_Map *map);
int G3d_maskIsOff(G3D_Map *map);
char *G3d_maskFile(void);
int G3d_maskMapExists(void);
/* grass/src/libes/g3d/g3dmisc.c */
int G3d_g3dType2cellType(int g3dType);
void G3d_copyFloat2Double(float *src, int offsSrc, double *dst, int offsDst, int nElts);
void G3d_copyDouble2Float(double *src, int offsSrc, float *dst, int offsDst, int nElts);
void G3d_copyValues(char *src, int offsSrc, int typeSrc, char *dst, int offsDst,
                    int typeDst, int nElts);
int G3d_length(int t);
int G3d_externLength(int t);
/* grass/src/libes/g3d/g3dnull.c */
int G3d_isNullValueNum(void *n, int type);
void G3d_setNullValue(void *c, int nofElts, int type);
/* grass/src/libes/g3d/g3dopen2.c */
/* grass/src/libes/g3d/g3dopen.c */
void *G3d_openCellOldNoHeader(char *name, char *mapset);
void * G3d_openCellOld(char *name, char *mapset, G3D_Region *window, int typeIntern,
                       int cache);
void * G3d_openCellNew(char *name, int typeIntern, int cache, G3D_Region *region);
void *G3d_openNewParam(char *name, int memory_type, int cache, G3D_Region *region,
                       int file_type, int use_lzw, int use_rle, int precision,
                       int tile_x, int tile_y, int tile_z);
/* grass/src/libes/g3d/g3dparam.c */
void G3d_setStandard3dInputParams(void);
int G3d_getStandard3dParams(int *useTypeDefault, int *type, int *useLzwDefault,
                            int *doLzw, int *useRleDefault, int *doRle,
                            int *usePrecisionDefault, int *precision,
                            int *useDimensionDefault, int *tileX, int *tileY,
                            int *tileZ);
void G3d_setWindowParams(void);
char *G3d_getWindowParams(void);
/* grass/src/libes/g3d/g3drange.c */
void G3d_range_updateFromTile(G3D_Map *map, char *tile, int rows, int cols, int depths,
                              int xRedundant, int yRedundant, int zRedundant,
                              int nofNum, int type);
int G3d_readRange(char *name, char *mapset, struct FPRange *drange);
int G3d_range_load(G3D_Map *map);
void G3d_range_min_max(G3D_Map *map, double *min, double *max);
int G3d_range_write(G3D_Map *map);
int G3d_range_init(G3D_Map *map);
/* grass/src/libes/g3d/g3dregion.c */
void G3d_getRegionValue(G3D_Map *map, double north, double east, double top,
                        char *value, int type);
void G3d_adjustRegion(G3D_Region *region);
void G3d_regionCopy(G3D_Region *regionDest, G3D_Region *regionSrc);
void G3d_incorporate2dRegion(struct Cell_head *region2d, G3D_Region *region3d);
void G3d_adjustRegionRes(G3D_Region *region);
void G3d_extract2dRegion(G3D_Region *region3d, struct Cell_head *region2d);
int G3d_readRegionMap(char *name, char *mapset, G3D_Region *region);

/* grass/src/libes/g3d/g3dresample.c */
void G3d_nearestNeighbor(G3D_Map *map, int row, int col, int depth, char *value,
                         int type);
void G3d_setResamplingFun(G3D_Map *map, G3D_Resample resample);
void G3d_getResamplingFun(G3D_Map *map, G3D_Resample *resample);
void G3d_getNearestNeighborFunPtr(G3D_Resample *resample);
/* grass/src/libes/g3d/g3dvolume.c */
void G3d_getVolumeA(void *map, double u[2][2][2][3], int nx, int ny, int nz,
                    char *volumeBuf, int type);
void G3d_getVolume(void *map, double originNorth, double originWest,
                   double originBottom, double vxNorth, double vxWest, double vxBottom,
                   double vyNorth, double vyWest, double vyBottom, double vzNorth,
                   double vzWest, double vzBottom, int nx, int ny, int nz,
                   char *volumeBuf, int type);
void G3d_getAllignedVolume(void *map, double originNorth, double originWest,
                           double originBottom, double lengthNorth, double lengthWest,
                           double lengthBottom, int nx, int ny, int nz, char *volumeBuf,
                           int type);
void G3d_makeAllignedVolumeFile(void *map, char *fileName, double originNorth,
                                double originWest, double originBottom,
                                double lengthNorth, double lengthWest,
                                double lengthBottom, int nx, int ny, int nz);
/* grass/src/libes/g3d/g3dwindow.c */
void G3d_getValue(G3D_Map *map, int x, int y, int z, void *value, int type);
float G3d_getFloat(G3D_Map *map, int x, int y, int z);
double G3d_getDouble(G3D_Map *map, int x, int y, int z);
G3D_Region * G3d_windowPtr (void);
void G3d_setWindow(G3D_Region *window);
void G3d_setWindowMap(G3D_Map *map, G3D_Region *window);
void G3d_getWindow(G3D_Region *window);

/* grass/src/libes/g3d/g3dwindowio.c */
void G3d_useWindowParams(void);
int G3d_readWindow(G3D_Region *window, char *windowName);
int G3d_writeWindow(G3D_Region *window, char *windowName);
/* grass/src/libes/g3d/getblock.c */
void G3d_getBlockNocache(G3D_Map *map, int x0, int y0, int z0, int nx, int ny, int nz,
                         void *block, int type);
void G3d_getBlock(G3D_Map *map, int x0, int y0, int z0, int nx, int ny, int nz,
                  char *block, int type);
/* grass/src/libes/g3d/header.c */
int G3d_readHeader(G3D_Map *map, int *proj, int *zone, double *north, double *south,
                   double *east, double *west, double *top, double *bottom, int *rows,
                   int *cols, int *depths, double *ew_res, double *ns_res,
                   double *tb_res, int *tileX, int *tileY, int *tileZ, int *type,
                   int *compression, int *useRle, int *useLzw, int *precision,
                   int *dataOffset, int *useXdr, int *hasIndex, char **unit);
int G3d_writeHeader(G3D_Map *map, int proj, int zone, double north, double south,
                    double east, double west, double top, double bottom, int rows,
                    int cols, int depths, double ew_res, double ns_res, double tb_res,
                    int tileX, int tileY, int tileZ, int type, int compression,
                    int useRle, int useLzw, int precision, int dataOffset, int useXdr,
                    int hasIndex, char *unit);
int G3d_cacheSizeEncode(int cacheCode, int n);
int G3d_fillHeader(G3D_Map *map, int operation, int compression, int useRle, int useLzw,
                   int type, int precision, int cache, int hasIndex, int useXdr,
                   int typeIntern, int nofHeaderBytes, int tileX, int tileY, int tileZ,
                   int proj, int zone, double north, double south, double east,
                   double west, double top, double bottom, int rows, int cols,
                   int depths, double ew_res, double ns_res, double tb_res, char *unit);
/* grass/src/libes/g3d/headerinfo.c */
void G3d_getCoordsMap(G3D_Map *map, int *rows, int *cols, int *depths);
void G3d_getCoordsMapWindow(G3D_Map *map, int *rows, int *cols, int *depths);
void G3d_getNofTilesMap(G3D_Map *map, int *nx, int *ny, int *nz);
void G3d_getRegionMap(G3D_Map *map, double *north, double *south, double *east,
                      double *west, double *top, double *bottom);
void G3d_getWindowMap(G3D_Map *map, double *north, double *south, double *east,
                      double *west, double *top, double *bottom);
void G3d_getTileDimensionsMap(G3D_Map *map, int *x, int *y, int *z);
int G3d_tileTypeMap(G3D_Map *map);
int G3d_fileTypeMap(G3D_Map *map);
int G3d_tilePrecisionMap(G3D_Map *map);
int G3d_tileUseCacheMap(G3D_Map *map);
void G3d_printHeader(G3D_Map *map);
void G3d_getRegionStructMap(G3D_Map *map, G3D_Region *region);
/* grass/src/libes/g3d/index.c */
int G3d_flushIndex(G3D_Map *map);
int G3d_initIndex(G3D_Map *map, int hasIndex);
/* grass/src/libes/g3d/retile.c */
void G3d_retile(void *handle, char *nameOut, int tileX, int tileY, int tileZ);
/* grass/src/libes/g3d/rle.c */
int G_rle_count_only(char *src, int nofElts, int eltLength);
void G_rle_encode(char *src, char *dst, int nofElts, int eltLength);
void G_rle_decode(char *src, char *dst, int nofElts, int eltLength, int *lengthEncode,
                  int *lengthDecode);
/* grass/src/libes/g3d/tilealloc.c */
char *G3d_allocTilesType(G3D_Map *map, int nofTiles, int type);
char *G3d_allocTiles(G3D_Map *map, int nofTiles);
void G3d_freeTiles(char *tiles);
/* grass/src/libes/g3d/tileio.c */
char *G3d_getTilePtr(G3D_Map *map, int tileIndex);
int G3d_tileLoad(G3D_Map *map, int tileIndex);
int G3d_internal_removeTile(G3D_Map *map, int tileIndex);
float G3d_getFloatRegion(G3D_Map *map, int x, int y, int z);
double G3d_getDoubleRegion(G3D_Map *map, int x, int y, int z);
void G3d_getValueRegion(G3D_Map *map, int x, int y, int z, void *value, int type);
/* grass/src/libes/g3d/tilemath.c */
void G3d_tileIndex2tile(G3D_Map *map, int tileIndex, int *xTile, int *yTile, int *zTile);
int G3d_tile2tileIndex(G3D_Map *map, int xTile, int yTile, int zTile);
void G3d_tileCoordOrigin(G3D_Map *map, int xTile, int yTile, int zTile, int *x, int *y,
                         int *z);
void G3d_tileIndexOrigin(G3D_Map *map, int tileIndex, int *x, int *y, int *z);
void G3d_coord2tileCoord(G3D_Map *map, int x, int y, int z, int *xTile, int *yTile,
                         int *zTile, int *xOffs, int *yOffs, int *zOffs);
void G3d_coord2tileIndex(G3D_Map *map, int x, int y, int z, int *tileIndex, int *offset);
int G3d_coordInRange(G3D_Map *map, int x, int y, int z);
int G3d_tileIndexInRange(G3D_Map *map, int tileIndex);
int G3d_tileInRange(G3D_Map *map, int x, int y, int z);
int G3d_computeClippedTileDimensions(G3D_Map *map, int tileIndex, int *rows, int *cols,
                                     int *depths, int *xRedundant, int *yRedundant,
                                     int *zRedundant);
int G3d_isValidLocation(G3D_Map *map, double north, double east, double top);
void G3d_location2coord(G3D_Map *map, double north, double east, double top, int *x,
                        int *y, int *z);
/* grass/src/libes/g3d/tilenull.c */
void G3d_setNullTileType(G3D_Map *map, char *tile, int type);
void G3d_setNullTile(G3D_Map *map, char *tile);
/* grass/src/libes/g3d/tileread.c */
int G3d_readTile(G3D_Map *map, int tileIndex, char *tile, int type);
int G3d_readTileFloat(G3D_Map *map, int tileIndex, char *tile);
int G3d_readTileDouble(G3D_Map *map, int tileIndex, char *tile);
int G3d_lockTile(G3D_Map *map, int tileIndex);
int G3d_unlockTile(G3D_Map *map, int tileIndex);
int G3d_unlockAll(G3D_Map *map);
void G3d_autolockOn(G3D_Map *map);
void G3d_autolockOff(G3D_Map *map);
void G3d_minUnlocked(G3D_Map *map, int minUnlocked);
int G3d_beginCycle(G3D_Map *map);
int G3d_endCycle(G3D_Map *map);
/* grass/src/libes/g3d/tilewrite.c */
int G3d_writeTile(G3D_Map *map, int tileIndex, char *tile, int type);
int G3d_writeTileFloat(G3D_Map *map, int tileIndex, char *tile);
int G3d_writeTileDouble(G3D_Map *map, int tileIndex, char *tile);
int G3d_flushTile(G3D_Map *map, int tileIndex);
int G3d_flushTileCube(G3D_Map *map, int xMin, int yMin, int zMin, int xMax, int yMax,
                      int zMax);
int G3d_flushTilesInCube(G3D_Map *map, int xMin, int yMin, int zMin, int xMax, int yMax,
                         int zMax);
int G3d_putFloat(G3D_Map *map, int x, int y, int z, float value);
int G3d_putDouble(G3D_Map *map, int x, int y, int z, double value);
int G3d_putValue(G3D_Map *map, int x, int y, int z, char *value, int type);
/* grass/src/libes/g3d/writeascii.c */
void G3d_writeAscii(void *handle, char *fname);

#ifdef __cplusplus
}
#endif

#endif /* #ifndef GRASS_G3D_H */
