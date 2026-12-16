/*  ./src/libes/dlg/dlg_read.c
 ***********************************************************************
 *  #include "dlg.h"
 *
 *  dlg_read (fd,dlg)
 *      FILE *fd ;
 *      struct dlg *dlg;
 *
 * This routine reads through a dlg file accumulating addresses about
 * nodes, areas, and lines.   These are stored in arrays within
 * the 'dlg' structure.
 *
 *   returns:   0  on a successful read
 *             -1  on error
 *
 **********************************************************************/

#include <stdlib.h>
#include <climits>
#include <cstring>
#include "gis.h"
#include "dlg.h"

static char *check_alloc(int number, int *allocated, char *data, int element_size);

#define ALLOC_AMT	512

#define GET(x,y) fread (x,y,1,fd)

int dlg_read(
	FILE *fd ,
	struct dlg *dlg)
{
	int num ;
	char type ;

/* Make initial memory allocations */
	/* node, line, and area offsets */
	dlg->node_alloc = ALLOC_AMT ;
	dlg->node_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));
	dlg->area_alloc = ALLOC_AMT ;
	dlg->area_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));
	dlg->line_alloc = ALLOC_AMT ;
	dlg->line_off = (long *) G_calloc (ALLOC_AMT, sizeof (long));

	/* line and attribute buffers in node, area, and line structures */
	dlg->node.n_lines_alloc = ALLOC_AMT ;
	dlg->node.lines = (int *) G_calloc (ALLOC_AMT, sizeof (int));
	dlg->node.n_atts_alloc = ALLOC_AMT ;
	dlg->node.atts  = (int *) G_calloc (ALLOC_AMT, sizeof (int));
	dlg->area.n_lines_alloc = ALLOC_AMT ;
	dlg->area.lines = (int *) G_calloc (ALLOC_AMT, sizeof (int));
	dlg->area.n_atts_alloc  = ALLOC_AMT ;
	dlg->area.atts  = (int *) G_calloc (ALLOC_AMT, sizeof (int));
	dlg->line.n_coors_alloc = ALLOC_AMT ;
	dlg->line.coors = (double *) G_calloc (ALLOC_AMT, sizeof (double));
	dlg->line.n_atts_alloc  = ALLOC_AMT ;
	dlg->line.atts  = (int *) G_calloc (ALLOC_AMT, sizeof (int));

	dlg->max_nodes = 0 ;
	dlg->max_areas = 0 ;
	dlg->max_lines = 0 ;

#ifdef FOO
/*DEBUG*/ fprintf (stderr, "DLG_READ beginning\n", num);
#endif
	while(GET(&type, sizeof(type)))
	{
		switch(type)
		{
		case 'N':
			if (GET(&num, sizeof(num)) != 1 || num < 1 || num > INT_MAX - ALLOC_AMT)
			    return -1;
#ifdef FOO
/*DEBUG*/ fprintf (stderr, "Reading Node  num=%d\n", num);
#endif
			dlg->node_off = (long *)check_alloc(
				num,
				&dlg->node_alloc,
				(char *)dlg->node_off,
				sizeof(long)) ;
			dlg->node_off[num] = ftell(fd) ;
			if (dlg->max_nodes < num)
				dlg->max_nodes = num ;
			if (_dlg_read_node(&dlg->node, fd) != 0)
				return -1;
			break ;

		case 'A':
#ifdef FOO
/*DEBUG*/ fprintf (stderr, "Reading Area  num=%d\n", num);
#endif
			if (GET(&num, sizeof(num)) != 1 || num < 1 || num > INT_MAX - ALLOC_AMT)
			    return -1;
			dlg->area_off = (long *)check_alloc(
				num,
				&dlg->area_alloc,
				(char *)dlg->area_off,
				sizeof(long)) ;
			dlg->area_off[num] = ftell(fd) ;
			if (dlg->max_areas < num)
				dlg->max_areas = num ;
			if (_dlg_read_area(&dlg->area, fd) != 0)
				return -1;
			break ;

		case 'L':
#ifdef FOO
/*DEBUG*/ fprintf (stderr, "Reading Line  num=%d\n", num);
#endif
			if (GET(&num, sizeof(num)) != 1 || num < 1 || num > INT_MAX - ALLOC_AMT)
			    return -1;
			dlg->line_off = (long *)check_alloc(
				num,
				&dlg->line_alloc,
				(char *)dlg->line_off,
				sizeof(long)) ;
			dlg->line_off[num] = ftell(fd) ;
			if (dlg->max_lines < num)
				dlg->max_lines = num ;
			if (_dlg_read_line(&dlg->line, fd) != 0)
				return -1;
			break ;

		default:
			return(-1) ;
		}
	}
	return ferror(fd) ? -1 : 0;
}

static char *check_alloc( int num, int *n_alloc, char *arr, int size)
{
	int orig_alloc ;
	char *ptr ;

	if (num < *n_alloc)
		return (arr) ;

	orig_alloc = *n_alloc ;

    if (num < 0 || num > INT_MAX - ALLOC_AMT)
        G_fatal_error("DLG record count is too large");
    *n_alloc = (num / ALLOC_AMT + 1) * ALLOC_AMT;

/* calloc()  initiliazes the space,  this is very important when the 
*  area and line numbers aren't sequential.
*/
	ptr = static_cast<char *>(calloc(*n_alloc, size));
	if (ptr == NULL)
	{
		fprintf(stderr,"DLG check_alloc: ran out of memory [requested (%d %d)]\n", *n_alloc, size) ;
		exit(-1) ;
	}

	std::memcpy(ptr, arr, static_cast<size_t>(orig_alloc) * size);

	free(arr) ;
	return(ptr) ;
}

int _dlg_read_node(
	struct dlg_node *node ,
	FILE *fd )
{
	if (GET(&node->x,      sizeof(node->x)) != 1)
		return -1;
	if (GET(&node->y,      sizeof(node->y)) != 1)
		return -1;
	if (GET(&node->n_lines,sizeof(node->n_lines)) != 1)
		return -1;
	if (GET(&node->n_atts, sizeof(node->n_atts)) != 1)
		return -1;

	if (node->n_lines < 0 || node->n_atts < 0
	    || node->n_lines > (INT_MAX - ALLOC_AMT) / 2
	    || node->n_atts > (INT_MAX - ALLOC_AMT) / 2)
		return -1;

	if (node->n_lines)
	{
		node->lines = (int *)check_alloc(
			node->n_lines,
			&node->n_lines_alloc,
			(char *)node->lines,
			sizeof(int)) ;
		if (fread ((char *)node->lines, sizeof(int), node->n_lines, fd) != static_cast<size_t>(node->n_lines))
			return -1;
	}
	if (node->n_atts)
	{
		node->atts = (int *)check_alloc(
			2 * node->n_atts,
			&node->n_atts_alloc,
			(char *)node->atts,
			sizeof(int)) ;
		if (fread ((char *)node->atts, sizeof(int), 2 * node->n_atts, fd) != static_cast<size_t>(2 * node->n_atts))
			return -1;
	}

	return 0;
}

int _dlg_read_area(
	struct dlg_area *area ,
	FILE *fd )
{
	if (GET(&area->x,      sizeof(area->x)) != 1)
		return -1;
	if (GET(&area->y,      sizeof(area->y)) != 1)
		return -1;
	if (GET(&area->n_lines,sizeof(area->n_lines)) != 1)
		return -1;
	if (GET(&area->n_atts, sizeof(area->n_atts)) != 1)
		return -1;
	if (GET(&area->n_isles,sizeof(area->n_isles)) != 1)
		return -1;

	if (area->n_lines < 0 || area->n_atts < 0
	    || area->n_lines > (INT_MAX - ALLOC_AMT) / 2
	    || area->n_atts > (INT_MAX - ALLOC_AMT) / 2)
		return -1;

	if (area->n_lines)
	{
		area->lines = (int *)check_alloc(
			area->n_lines,
			&area->n_lines_alloc,
			(char *)area->lines,
			sizeof(int)) ;
		if (fread ((char *)area->lines, sizeof(int), area->n_lines, fd) != static_cast<size_t>(area->n_lines))
			return -1;
	}
	if (area->n_atts)
	{
		area->atts = (int *)check_alloc(
			2 * area->n_atts,
			&area->n_atts_alloc,
			(char *)area->atts,
			sizeof(int)) ;
		if (fread ((char *)area->atts, sizeof(int), 2 * area->n_atts, fd) != static_cast<size_t>(2 * area->n_atts))
			return -1;
	}

	return 0;
}

int _dlg_read_line(
	struct dlg_line *line ,
	FILE *fd )
{
	if (GET(&line->start_node,sizeof(line->start_node)) != 1)
		return -1;
	if (GET(&line->end_node,  sizeof(line->end_node)) != 1)
		return -1;
	if (GET(&line->left_area, sizeof(line->left_area)) != 1)
		return -1;
	if (GET(&line->right_area,sizeof(line->right_area)) != 1)
		return -1;
	if (GET(&line->n_coors,   sizeof(line->n_coors)) != 1)
		return -1;
	if (GET(&line->n_atts,    sizeof(line->n_atts)) != 1)
		return -1;
	if (GET(&line->N,         sizeof(line->N)) != 1)
		return -1;
	if (GET(&line->S,         sizeof(line->S)) != 1)
		return -1;
	if (GET(&line->E,         sizeof(line->E)) != 1)
		return -1;
	if (GET(&line->W,         sizeof(line->W)) != 1)
		return -1;

	if (line->n_coors < 0 || line->n_atts < 0
	    || line->n_coors > (INT_MAX - ALLOC_AMT) / 2
	    || line->n_atts > (INT_MAX - ALLOC_AMT) / 2)
		return -1;

	if (line->n_coors)
	{
		line->coors = (double *)check_alloc(
			2 * line->n_coors,
			&line->n_coors_alloc,
			(char *)line->coors,
			sizeof(double)) ;
		if (fread ((char *)line->coors, sizeof(double), 2 * line->n_coors, fd) != static_cast<size_t>(2 * line->n_coors))
			return -1;
	}
	if (line->n_atts)
	{
		line->atts = (int *)check_alloc(
			2 * line->n_atts,
			&line->n_atts_alloc,
			(char *)line->atts,
			sizeof(int)) ;
		if (fread ((char *)line->atts, sizeof(int), 2 * line->n_atts, fd) != static_cast<size_t>(2 * line->n_atts))
			return -1;
	}

	return 0;
}
