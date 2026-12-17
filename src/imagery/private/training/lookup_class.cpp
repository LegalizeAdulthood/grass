#include "imagery_training.h"
#include "gis.h"
/* build index of cell values from list */
/* -1 means not found in list */

int lookup_training_classes (
    CELL *cats,   /* input: category numbers to lookup */
    int ncats,   /* input: number of categories to translate */
    CELL *list,   /* input: list of known categories (sorted) */
    int nlist,   /* input: "size" of the list - number of cats in list. */
    CELL *classes  /* output: resultant class - where each cat is found in list */
)
{
    int left, right, cur;
    CELL c;

    while (ncats-- > 0)
    {
        c = *cats++;    /* extract the category */
        if (G_is_c_null_value(&c))
        {
            *classes++ = -1;
            continue;
        }
        left = 0;
        right = nlist - 1;
        for(;;)
        {
            cur = (left+right)/2;
            if (c < list[cur])
                right = cur-1;
            else
                left = cur+1;
            if (c == list[cur])
            {
                *classes++ = cur;
                break;
            }
            else if (left > right)
            {
                *classes++ = -1;        /* this should never happen */
                break;
            }
        }
    }

    return 0;
}
