#include "gis.h"
#include <cstdint>

static constexpr int allocation_step = 10;
static constexpr int categories_per_node = 64;

using Node = Cell_stats::Cell_stats_node;

static int next_node(struct Cell_stats *stats);
static void init_node(Node *node, int index, int offset);

static int node_index(CELL category)
{
    return category < 0 ? -(-category / categories_per_node) - 1 :
                          category / categories_per_node;
}

static int node_offset(CELL category, int index)
{
    return static_cast<int>(category - std::int64_t{index} *
                            categories_per_node - (category < 0 ? 1 : 0));
}

/*!
 * \brief initialize cell stats
 *
 * This routine, which must be called first, initializes the Cell_stats
 * structure <b>s.</b>
 *
 *  \param s
 *  \return int
 */


/*!
 * \brief
 *
 * Set the count for NULL-values to zero.
 *
 *  \return int
 */

int G_init_cell_stats(struct Cell_stats *s)
{
    *s = {};
    s->tlen = allocation_step;
    s->node = static_cast<Node *>(G_malloc(s->tlen * sizeof(Node)));

    return 1;
}


/*!
 * \brief add data to cell stats
 *
 * The <b>n</b> CELL values in the <b>data</b>
 * array are inserted (and counted) in the Cell_stats structure <b>s.</b>
 *
 *  \param data
 *  \param n
 *  \param s
 *  \return int
 */


/*!
 * \brief
 *
 * Look for NULLs and update the
 * NULL-value count.
 *
 *  \return int
 */

int G_update_cell_stats(CELL *cell, int n, struct Cell_stats *s)
{
    if (n <= 0)
        return 1;

    while (n-- > 0)
    {
        CELL cat = *cell++;
        if (G_is_c_null_value(&cat))
        {
            ++s->null_data_count;
            continue;
        }

        const int index = node_index(cat);
        const int offset = node_offset(cat, index);

        /* The first non-NULL node has no parent or successor. */
        if (s->N == 0)
        {
            s->N = 1;
            init_node(&s->node[1], index, offset);
            continue;
        }

        int parent;
        int current = 1;
        do
        {
            parent = current;
            Node &node = s->node[current];
            if (node.idx == index)
            {
                ++node.count[offset]; /* found */
                break;
            }
            if (node.idx > index)
                current = node.left; /* go left */
            else
                current = node.right; /* go right */
        } while (current > 0);
        if (current > 0)
            continue;

        /* New node. Grow the tree if it has reached capacity. */
        const int position = ++s->N;
        if (position >= s->tlen)
        {
            s->tlen += allocation_step;
            s->node = static_cast<Node *>(G_realloc(s->node, s->tlen * sizeof(Node)));
        }

        /* Take the parent address after realloc, which may move the tree. */
        Node &parent_node = s->node[parent];
        Node &node = s->node[position];
        init_node(&node, index, offset);
        /* Add the node to the tree. A negative right link is a thread. */
        if (parent_node.idx > index)
        {
            node.right = -parent; /* create thread */
            parent_node.left = position; /* insert left */
        }
        else
        {
            node.right = parent_node.right; /* copy right link/thread */
            parent_node.right = position; /* add right */
        }
    }
    return 0;
}

static void init_node(Node *node, int index, int offset)
{
    *node = {};
    node->count = static_cast<long *>(G_calloc(categories_per_node, sizeof(long)));
    node->idx = index;
    node->count[offset] = 1;
}

/*!
 * \brief random query of cell stats
 *
 * This routine allows a random query of the
 * Cell_stats structure <b>s.</b>  The <b>count</b> associated with the
 * raster value <b>cat</b> is set. The routine returns 1 if <b>cat</b> was
 * found in the structure, 0 otherwise.
 *
 *  \param cat
 *  \param count
 *  \param s
 *  \return int
 */


/*!
 * \brief
 *
 * Allow finding the count for the
 * NULL-value
 *
 *  \return int
 */

int G_find_cell_stat (
    CELL cat,
    long *count,
    struct Cell_stats *s)
{
    int q;
    int idx;
    int offset;

    *count = 0;
    if(G_is_c_null_value(&cat))
    {
       *count = s->null_data_count;
       return (*count != 0);
    }

    if (s->N <= 0)
	return 0;

/*
    if (cat < 0)
    {
	idx = -(-cat/NCATS) - 1;
	offset = cat - idx*NCATS - 1;
    }
    else
    {
	idx = cat/NCATS;
	offset = cat - idx*NCATS;
    }
*/
    idx = node_index(cat);
    offset = node_offset(cat, idx);

    q = 1;
    while (q > 0)
    {
	if (s->node[q].idx == idx)
	{
	    *count = s->node[q].count[offset];
	    return (*count != 0);
	}
	if (s->node[q].idx > idx)
	    q = s->node[q].left;             /* go left */
	else
	    q = s->node[q].right;            /* go right */
    }
    return 0;
}


/*!
 * \brief reset/rewind cell stats
 *
 * The structure <b>s</b> is rewound (i.e., positioned at the first
 * raster category) so that sorted sequential retrieval can begin.
 *
 *  \param s
 *  \return int
 */

int G_rewind_cell_stats (struct Cell_stats *s)
{
    int q;

    if (s->N <= 0)
	return 1;
/* start at root and go all the way to the left */
    s->curp = 1;
    while ((q = s->node[s->curp].left) != 0)
	s->curp = q;
    s->curoffset = -1;

    return 0;
}

static int next_node (struct Cell_stats *s)
{
    int q;

/* go to the right */
    s->curp = s->node[s->curp].right;

    if (s->curp == 0)          /* no more */
	return 0;

    if (s->curp < 0)           /* thread. stop here */
    {
	s->curp = -(s->curp) ;
	return 1;
    }

    while ((q = s->node[s->curp].left) != 0)   /* now go all the way left */
	s->curp = q;

    return 1;
}


/*!
 * \brief retrieve sorted cell stats
 *
 * Retrieves the next <b>cat,count</b>
 * combination from the structure <b>s.</b> Returns 0 if there are no more
 * items, non-zero if there are more.
 * For example:
 *
\code
  struct Cell_stats s;
  CELL cat;
  long count;

  // updating <b>s</b> occurs here

  G_rewind_cell_stats(&s);
  while (G_next_cell_stat(&cat,&count,&s)
  fprintf(stdout, "%ld %ld\n", (long) cat, count);
\endcode
 *
 *  \param cat
 *  \param count
 *  \param s
 *  \return int
 */


/*!
 * \brief
 *
 * Do not return a record for the
 * NULL-value
 *
 *  \return int
 */

int G_next_cell_stat (
    CELL *cat,
    long *count,
    struct Cell_stats *s)
{
    int idx;

    /* first time report stats for null */
    /* decided not to return stats for null in this function
    static int null_reported = 0;
    if(!null_reported && s->null_data_count > 0)
    {
       *count = s->null_data_count;
       G_set_c_null_value(&cat,1);
       null_reported = 1;
       return 1;
    }
    */
    if (s->curp <= 0)
	return 0;
    for(;;)
    {
	s->curoffset++;
	if (s->curoffset >= categories_per_node)
	{
	    if(!next_node(s))
		return 0;
	    s->curoffset = -1;
	    continue;
	}
	if ((*count = s->node[s->curp].count[s->curoffset]) != 0)
	{
	    idx = s->node[s->curp].idx;

	/*
	    if (idx < 0)
		*cat = idx*NCATS + s->curoffset+1;
	    else
		*cat = idx*NCATS + s->curoffset;
	*/
            *cat = static_cast<CELL>(std::int64_t{idx} * categories_per_node +
                                     s->curoffset + (idx < 0 ? 1 : 0));

	    return 1;
	}
    }
}


/*!
 * \brief
 *
 * Get a number of null values from stats structure. Note: when reporting
 * values which appear in a map using G_next_cell_stats(), to get stats for
 * null, call G_get_stats_for_null_value() first, since
 * G_next_cell_stats() does not report stats for null.
 *
 *  \param count
 *  \param s
 *  \return int
 */

int G_get_stats_for_null_value (long *count, struct Cell_stats *s)
{
    *count =  s->null_data_count;
    return 1;
}


/*!
 * \brief free cell stats
 *
 * The memory associated with structure <b>s</b> is freed. This routine may be
 * called any time after calling<i>G_init_cell_stats.</i>
 *
 *  \param s
 *  \return int
 */

int G_free_cell_stats (struct Cell_stats *s)
{
    int i;

    for (i = 1; i <= s->N; i++)
	G_free(s->node[i].count);
    G_free(s->node);
    *s = {};

    return 0;
}
