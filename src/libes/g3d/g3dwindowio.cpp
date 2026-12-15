#include <stdio.h>
#include <string.h>
#include <filesystem>
#include <fstream>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <g3d/G3d_intern.h>
#include <g3d/g3dkeys.h>

static char empty_element[] = "";
static char current_window[] = G3D_WINDOW_ELEMENT;
static char default_window[] = G3D_DEFAULT_WINDOW_ELEMENT;
static char permanent_mapset[] = G3D_PERMANENT_MAPSET;
static char window_database[] = G3D_WINDOW_DATABASE;

/*---------------------------------------------------------------------------*/

static int
G3d_readWriteWindow (
    struct Key_Value *windowKeys,
    int doRead,
    int *proj,
    int *zone,
    double *north,
    double *south,
    double *east,
    double *west,
    double *top,
    double *bottom,
    int *rows,
    int *cols,
    int *depths,
    double *ew_res,
    double *ns_res,
    double *tb_res)
{
  int returnVal;
  int (*windowInt)(struct Key_Value *keys, const char *key, int *value);
  int (*windowDouble)(struct Key_Value *keys, const char *key, double *value);

  if (doRead) {
    windowDouble = G3d_keyGetDouble;
    windowInt = G3d_keyGetInt;
  } else {
    windowDouble = G3d_keySetDouble;
    windowInt = G3d_keySetInt;
  }

  returnVal = 1;
  returnVal &= windowInt (windowKeys, G3D_REGION_PROJ, proj);
  returnVal &= windowInt (windowKeys, G3D_REGION_ZONE, zone);

  returnVal &= windowDouble (windowKeys, G3D_REGION_NORTH, north);
  returnVal &= windowDouble (windowKeys, G3D_REGION_SOUTH, south);
  returnVal &= windowDouble (windowKeys, G3D_REGION_EAST, east );
  returnVal &= windowDouble (windowKeys, G3D_REGION_WEST, west);
  returnVal &= windowDouble (windowKeys, G3D_REGION_TOP, top);
  returnVal &= windowDouble (windowKeys, G3D_REGION_BOTTOM, bottom);

  returnVal &= windowInt (windowKeys, G3D_REGION_ROWS, rows);
  returnVal &= windowInt (windowKeys, G3D_REGION_COLS, cols);
  returnVal &= windowInt (windowKeys, G3D_REGION_DEPTHS, depths);

  returnVal &= windowDouble (windowKeys, G3D_REGION_EWRES, ew_res);
  returnVal &= windowDouble (windowKeys, G3D_REGION_NSRES, ns_res);
  returnVal &= windowDouble (windowKeys, G3D_REGION_TBRES, tb_res);

  if (returnVal) return 1;

  G3d_error ("G3d_readWriteWindow: error writing window");
  return 0;
}

/*---------------------------------------------------------------------------*/

static void
G3d_getFullWindowPath (char path[1024], char *windowName)
{
  char xname[512], xmapset[512];

  if (windowName == NULL) {
    G_file_name (path, empty_element, current_window, G_mapset ());
    return;
  }

  while (*windowName == ' ') windowName++;
  
  if (std::filesystem::path(windowName).is_absolute() || (*windowName == '.')) {
    snprintf (path, 1024, "%s", windowName);
    return;
  }
    
  if (G_name_is_fully_qualified (windowName, xname, xmapset)) {
    G_file_name (path, window_database, xname, xmapset);
    return;
  }

  G_file_name (path, window_database, windowName, G_mapset ());
}

/*---------------------------------------------------------------------------*/

static void
G3d_getWindowLocation (char path[1024], char *windowName)
{
  char xname[512], xmapset[512];
  char *p, *slash;

  if (windowName == NULL) {
    G_file_name (path, empty_element, empty_element, G_mapset ());
    return;
  }

  while (*windowName == ' ') windowName++;
  
  if (!std::filesystem::path(windowName).is_absolute() && (*windowName != '.')) {
    if (G_name_is_fully_qualified (windowName, xname, xmapset))
      G_file_name (path, window_database, xname, xmapset);
    else
      G_file_name (path, window_database, windowName, G_mapset ());
  } else
    snprintf (path, 1024, "%s", windowName);
  p = path;
  slash = NULL;
  while (*p != 0) {
    if (*p == '/') slash = p;
    p++;
  }
  if (slash != NULL) *slash = 0;
}

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 *  Reads
 * <em>window</em> from the file specified by <em>windowName</em>. The name is
 * converted by the rules defined in window defaults. A NULL pointer indicates
 * the <em>WIND3</em> file in the current mapset.
 *
 *  \param window
 *  \param windowName
 *  \return 1 ... if successful
 *          0 ... otherwise.
 */

int
G3d_readWindow (G3D_Region *window, char *windowName)
{
  struct Key_Value *windowKeys;
  char path[1024], msg[1024];
  int status, returnVal;

  G3d_getFullWindowPath (path, windowName);

  if (windowName == NULL) {
    if (!std::ifstream(path)) {
      snprintf (msg, sizeof(msg),"G3d_readWindow: unable to find [%s], using default.", path);
      G_warning ("%s", msg);
      
      G_file_name (path, empty_element, default_window, permanent_mapset);
      if (!std::ifstream(path)) {
	snprintf (msg, sizeof(msg),"G3d_readWindow: unable to find [%s].", path);
	G_warning ("%s", msg);
	
	return 0;
      }
    }
  } else 
    if (!std::ifstream(path)) {
      snprintf (msg, sizeof(msg),"G3d_readWindow: unable to find [%s].", path);
      G_warning ("%s", msg);
	
      return 0;
    }
  
  windowKeys = G_read_key_value_file (path, &status);
  if (status != 0) {
    snprintf (msg, sizeof(msg), "G3d_readWindow: Unable to open %s", path);
    G3d_error (msg);
    return 0;
  }

  if (! G3d_readWriteWindow (windowKeys, 1, 
			     &(window->proj), &(window->zone),
			     &(window->north), &(window->south), 
			     &(window->east), &(window->west), &(window->top),
			     &(window->bottom), &(window->rows), 
			     &(window->cols), &(window->depths),
			     &(window->ew_res), &(window->ns_res), 
			     &(window->tb_res))) {
    snprintf (msg, sizeof(msg), "G3d_readWindow: error extracting window key(s) of file %s",
	     path);
    G3d_error (msg);
    return 0;
  }

  G_free_key_value (windowKeys);
  return 1;
}

/*---------------------------------------------------------------------------*/
/* modified version of G_make_mapset_element */

static int
G3d_createPath (char *thePath)
{
  if (*thePath == 0) return 0;

  /* Create the intermediate mapset element directories. */
  std::error_code error;
  std::filesystem::create_directories(thePath, error);
  if (error)
    G_fatal_error("can't make mapset element %s: %s",
                  thePath, error.message().c_str());
  return 1;
}

/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 * 
 * Writes <em>window</em> to the file specified by <em>windowName</em>. The name
 * is converted by the rules defined in window defaults. A NULL pointer
 * indicates the <em>WIND3</em> file in the current mapset.
 *
 *  \param window
 *  \param windowName
 *  \return 1 ... if successful
 *          0 ... otherwise.
 */

int
G3d_writeWindow (G3D_Region *window, char *windowName)
{
  struct Key_Value *windowKeys;
  char path[1024], msg[1024];
  int status;

  windowKeys = G_create_key_value();

  G3d_getWindowLocation (path, windowName);
  G3d_createPath (path);

  if (! G3d_readWriteWindow (windowKeys, 0, 
			     &(window->proj), &(window->zone),
			     &(window->north), &(window->south), 
			     &(window->east), &(window->west), &(window->top),
			     &(window->bottom), &(window->rows), 
			     &(window->cols), &(window->depths),
			     &(window->ew_res), &(window->ns_res), 
			     &(window->tb_res))) {
    snprintf (msg, sizeof(msg), "G3d_writeWindow: error adding window key(s) for file %s",
	     path);
    G3d_error (msg);
    return 0;
  }

  G3d_getFullWindowPath (path, windowName);
  G_write_key_value_file (path, windowKeys, &status);

  G_free_key_value(windowKeys);

  if (status == 0) return 1;

  snprintf (msg, sizeof(msg), "G3d_writeWindow: error writing window file %s", path);
  G3d_error (msg);
  return 0;
}
  
/*---------------------------------------------------------------------------*/


/*!
 * \brief 
 *
 * Allows the window to be set at run-time via the <em>region3</em>
 * command line argument. This function has to be called before
 * <em>G_parser ()</em>. See also window defaults.
 *
 *  \return void
 */

void
G3d_useWindowParams ()

{
  G3d_setWindowParams ();
}
