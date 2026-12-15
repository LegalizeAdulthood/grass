 /***********************************************************************
 *  #include "atts.h"
 *
 *  atts_init (fp, atts_index)
 *      FILE *fp ;
 *      struct atts_index *atts_index;
 *
 * This routine reads through a digit attribute file accumulating addresses
 *  about areas, lines, and points.   These are stored in arrays within
 * the 'atts_index' structure.
 *
 *   returns:   0  on a successful read of the attribute file
 *             -1  on error
 *
 *   NOTICE: that the offsets start at 1 (area_off[1]) not 0 (area_off[0]) ;
 *
 **********************************************************************/

#include <algorithm>
#include <stdlib.h>
#include "gis.h"
#include "dig_atts.h"

static long *check_alloc(int number, int *allocated, long *offsets);

#define ALLOC_AMT	512

int atts_init( FILE *fp, struct atts_index *atts_ptr )
{
	int stat ;
	int max_areas ;
	int max_lines ;
	int max_points ;

	struct attribute att ;

	rewind (fp) ;

/* Make initial memory allocations */
/* line and area offsets */
	atts_ptr->area_alloc = ALLOC_AMT ;
	atts_ptr->area_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));
	atts_ptr->line_alloc = ALLOC_AMT ;
	atts_ptr->line_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));
	atts_ptr->point_alloc = ALLOC_AMT ;
	atts_ptr->point_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));


	max_areas = 0 ;
	max_lines = 0 ;
	max_points = 0 ;


	while( (stat =  read_att_struct( fp, &att)) == 0 ) 
	{

		switch(ATT_TYPES[static_cast<unsigned char>(att.type)])
		{

		case 'A':
			++max_areas ;

			atts_ptr->area_off = check_alloc(max_areas, &atts_ptr->area_alloc, atts_ptr->area_off) ;

			atts_ptr->area_off[max_areas] = att.offset ;
			break ;

		case 'L':
			++max_lines ;

			atts_ptr->line_off = check_alloc(max_lines, &atts_ptr->line_alloc, atts_ptr->line_off) ;

			atts_ptr->line_off[max_lines] = att.offset ;
			break ;
			
		case 'P':
			++max_points ;

			atts_ptr->point_off = check_alloc(max_points, &atts_ptr->point_alloc, atts_ptr->point_off) ;

			atts_ptr->point_off[max_points] = att.offset ;
			break ;

		default:
			fprintf(stderr, "ERROR: Undefined type in attribute file\n") ;
			free_atts(atts_ptr);
			return -1;
		}

	}


	if (stat < 0)
	{
		free_atts(atts_ptr);
		return -1;
	}

	atts_ptr->max_areas = max_areas ;
	atts_ptr->max_lines = max_lines ;
	atts_ptr->max_points = max_points ;
	atts_ptr->max_atts = max_areas + max_lines ;
	return(0) ;
}


int free_atts(struct atts_index *atts_ptr)
{
	free(atts_ptr->area_off) ;
	free(atts_ptr->line_off) ;
	free(atts_ptr->point_off) ;
	*atts_ptr = {};

	return 0;
}

static long *check_alloc(int number, int *allocated, long *offsets)
{
	if (number < *allocated)
		return offsets;

	const int previous = *allocated;
	*allocated += ALLOC_AMT;
	offsets = static_cast<long *>(G_realloc(offsets, *allocated * sizeof(long)));
	std::fill(offsets + previous, offsets + *allocated, 0L);
	return offsets;
}
