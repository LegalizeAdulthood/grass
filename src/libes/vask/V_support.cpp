#include <stdio.h>
#include <string>
#include "gis.h"
#include "vask.h"

int V_dump_window(void)
{
	int atrow, atcol ;
	FILE *file ;

	int curx, cury ;

	/* Use the current user's home directory for the screen dump. */
	const char *home = G_internal_home();
	if (!home)
	    return -1;
	const std::string path = std::string(home) + "/visual_ask";
    
	if ((file=fopen(path.c_str(), "a")) == NULL)
	{
		fprintf (stdout,"No Copy\n") ;
		return(-1) ;
	}

	getyx(stdscr, cury, curx) ;

	fprintf(file,"--------------------------------------------------------\n") ;
	for (atrow=0; atrow<LINES; atrow++)
	{
		for (atcol=0; atcol<COLS-1; atcol++)
		{
			move(atrow, atcol) ;
			fprintf(file,"%c",inch()) ;
		}
		fprintf(file,"\n") ;
	}
	fprintf(file,"--------------------------------------------------------\n") ;
	fprintf(file,"\n\n") ;
	fclose(file) ;

	move(cury, curx) ;
	return 0;
}


int V_remove_trail( int ans_col , char *ANSWER )
{
	char *ANS_PTR ;

	ANS_PTR = ANSWER + ans_col ;
	while (ans_col>=0) 
	{
		int c = *(unsigned char *)ANS_PTR;
		if (c > '\040' && c != '\177' && c != '_')
			return 0 ;
		*ANS_PTR = '\0' ;
		ans_col-- ;
		ANS_PTR-- ;
	}
	return 0;
}
