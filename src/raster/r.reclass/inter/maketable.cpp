/*
 * Section of reclass that establishes the reclassification lookup table
 */

#include <array>
#include <cstdlib>
#include <string.h>
#include <vector>
#include "gis.h"
#include "vask.h"
#include "r.reclass.h"

#define NLINES 10

int maketable ( struct Categories *cats, CELL *table,
    CELL min,CELL max,int MASK)
{
    long catnum[NLINES] ;
    char name[NLINES][80] ;
    char next[20];
    char next_line[100];
    int i ;
    int atnum ;
    int line;
    int startcat ;
    int endcat ;

    /* Allocate zero-based storage for this table, as in the 1999 fix. */
    std::vector<std::array<char, 16>> char_table(max - min + 1);

/* initialize the table to zero */
    for (i=0; i <= max - min; i++)
    {
	*char_table[i].data() = '0' ;
	table[i] = (CELL)0 ;
        sprintf(char_table[i].data(), "%d", table[i]);
    }

/* reclass, ask user how table whould be initialized */
    if (!MASK)
    {
	int set;

	set = 0;
	V_clear();
	V_line (0, "Please indicate how you would like the reclass table initialized");
	V_ques (&set, 'i', 4, 15, 2);
	V_line (7, "  0   All values set to zero");
	V_line (8, "  1   All values set to the same category number");
	V_line (9, "  2   All values set to null (no data)");

	do
	{
	    V_intrpt_ok();
	    if (!V_call())
		exit(0);
	} while (set != 0 && set != 1 && set != 2);

	if (set==1)
	    for (i=0; i <= max - min; i++)
	    {
		table[i] = min + i;
		sprintf(char_table[i].data(), "%d", table[i]);
            }

	if (set==2)
	    for (i=0; i <= max - min; i++)
		sprintf(char_table[i].data(), "null");
    }


    startcat = min;
    while (startcat >= min && startcat <= max)
    {
	V_clear() ;
	if (MASK)
	{
	    V_line ( 0, "  IDENTIFY THOSE CATEGORIES TO BE INCLUDED IN THE MASK" ) ;
	    V_line ( 2, "   OLD CATEGORY NAME                                                    CAT" ) ;
	    V_line ( 3, "                                                                        NUM" ) ;
	}
	else
	{
	    V_line ( 0, "   ENTER NEW CATEGORY NUMBERS FOR THESE CATEGORIES" ) ;
	    V_line ( 2, "   OLD CATEGORY NAME                                                OLD   NEW" ) ;
	    V_line ( 3, "                                                                    NUM   NUM" ) ;
	}

	endcat = max - startcat >= NLINES ? startcat + NLINES : max + 1 ;

	atnum = 0;
	line = 5;
	for (i=startcat; i < endcat; i++) {
	    catnum[atnum] = i ;
	    dots (G_get_cat((CELL)i,cats), name[atnum], 65);
	    V_line  (line, name[atnum]) ;
	    V_const (&catnum[atnum], 'l', line, 68, 5) ;
	    V_ques  (char_table[i-min].data(), 's', line, 74, 5) ;
	    atnum++;
	    line++;
	}

	line += 2;
	*next = 0;
	if (endcat > max)
	    strcpy (next, "end");
	else
	    sprintf (next, "%d", endcat);
	sprintf (next_line, "%*s%*s  (%d thru %d)",
		26, "Next category: ",5,"",min, max);
	V_line (line, next_line);
	V_ques (next, 's', line, 26, 5);

	V_intrpt_ok();
	if(!V_call())
	    return 1;

	if (*next == 0) break;
	if (strcmp (next, "end") == 0) break;
	if (sscanf (next, "%d", &endcat) != 1)
		continue;
	if (endcat < min)
	    endcat = min;
	if (endcat > max)
	{
	    endcat = max - NLINES + 1;
	    if (endcat < min) endcat = min;
	}
	startcat = endcat ;
    }
    if (MASK)
    {
	for (i = min ; i <= max; i++)
	    if (*char_table[i-min].data() != '0')
		table[i-min] = (CELL)1;
    }
    else
	for (i = min ; i <= max; i++)
	{
	    if (*char_table[i-min].data())
	    {
		fprintf (stdout,"%d %s\n", i, char_table[i-min].data());
		if(sscanf(char_table[i-min].data(), "%d", &table[i-min]) != 1)
		{
		    if(strncmp(char_table[i-min].data(), "null", 4) == 0 ||
		       strncmp(char_table[i-min].data(), "NULL", 4) == 0)
		       G_set_c_null_value((CELL *) &table[i-min], 1);
                    else
		    {
			G_warning("Invalid category <%s>, using NULL", char_table[i-min].data());
			G_set_c_null_value(&table[i-min], 1);
                    }
                }
            }
         }

	return 0;
}
