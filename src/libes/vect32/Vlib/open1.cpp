/*
**  Written by:  Dave Gerdes   1-2/1991 
**  US Army Construction Engineering Research Lab
**
**  Overhauling Library interface
*/

/*  
 *******************************************************************
 *  #include "head.h"
 *
 *  dig_init (fd)
 *      FILE *fd ;
 *
 *
 * returns:  -1 on error
 *            0 on completion
 */

#include "config.h"
#ifdef HAVE_SETMODE
#include <fcntl.h>
#include <io.h>
#endif
#include "Vect.h"
#include "V_.h"
#include "gis.h"

#include <sys/types.h>
#include <sys/stat.h>

static char name_buf[1024];

static FILE *binary_stream(FILE *stream)
{
#ifdef HAVE_SETMODE
    if (stream && _setmode(_fileno(stream), _O_BINARY) == -1)
    {
        fclose(stream);
        return nullptr;
    }
#endif
    return stream;
}

int V1_open_old (
    struct Map_info *Map,
    char *name,
    char *mapset)
{
    FILE *fp;

    Vect_init ();	/* init vector system */

/*DEBUG debugf ("Openning file %s in %s level 1 READ\n", name, mapset);*/
    if (NULL == (fp = binary_stream(G_fopen_old ("dig", name, mapset))))
	return -1;

    Map->dig_fp = fp;


    G_file_name (name_buf, "dig", name, mapset);

    Map->digit_file = G_store (name_buf); /*need?*/
    Map->name = G_store (name);
    Map->mapset = G_store (mapset);
    Map->open = VECT_OPEN_CODE;
    Map->level = LEVEL_1;
    Map->mode = MODE_READ;
    Map->Constraint_region_flag = 0;
    Map->Constraint_type_flag   = 0;

    return (Vect_read_head_binary(Map, &(Map->head)));	/* note dig_ => dig_internal_ */
}

int V1_open_new (
    struct Map_info *Map,
    char *name)
{
    FILE *fp;

    Vect_init ();	/* init vector system */

/*DEBUG debugf ("Openning file %s level 1 WRITE\n", name);*/
    if (NULL == (fp = binary_stream(G_fopen_new ("dig", name))))
	return -1;

    Map->dig_fp = fp;

    {     /* added Sep 22, 1992  -dpg */
	/* check to see if dig_plus file exists and if so, remove it */

	struct stat info;

	G_file_name (name_buf, "dig_plus", name, G_mapset());
	if (stat (name_buf, &info) == 0)	/* file exists? */
	{
	    remove ( name_buf );
	}
    }


    G_file_name (name_buf, "dig", name, G_mapset());
    Map->digit_file = G_store (name_buf); /*need?*/

    Map->open  = VECT_OPEN_CODE;
    Map->level = LEVEL_1;
    Map->mode  = MODE_WRITE;
    Map->name = G_store (name);
    Map->mapset = G_store (G_mapset());
    Map->Constraint_region_flag = 0;	/* these do not apply to to write, but*/
    Map->Constraint_type_flag   = 0;    /* init them anyway                   */

    Vect_internal_init_head (&(Map->head));
    Vect_write_head_binary (Map, &(Map->head)); /* note dig_ => dig_internal_*/

    return 0;
}

/*
**  Not supported do not use
*/

int
V1_open_update_1 ( struct Map_info *Map, char *name)
{
    FILE *fp;

    Vect_init ();	/* init vector system */

/*DEBUG debugf ("Openning file %s level 1 UPDATE\n", name);*/
    if (NULL == (fp = binary_stream(G_fopen_modify ("dig", name))))
	return -1;

    Map->dig_fp = fp;

    G_file_name (name_buf, "dig", name, G_mapset());
    Map->digit_file = G_store (name_buf); 

    Map->open = VECT_OPEN_CODE;
    Map->level = LEVEL_1;
    Map->mode = MODE_RW;
    Map->name = G_store (name);
    Map->mapset = G_store (G_mapset());
    Map->Constraint_region_flag = 0;
    Map->Constraint_type_flag   = 0;

    return (Vect_read_head_binary(Map, &(Map->head)));	/* note dig_ => dig_internal_ */
}
