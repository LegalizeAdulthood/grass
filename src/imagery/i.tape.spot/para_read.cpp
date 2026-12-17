/************************************************/
/* NAME:	para_read.c			*/
/*						*/
/* FUNCTION:	read in misc parameters of image*/
/*						*/
/* USAGE:	para_read()			*/
/*						*/
/* INPUT:	none				*/
/*						*/
/* OUTPUT:	none				*/
/************************************************/
#include <stdlib.h>
#include <string.h>
#include "tape.h"

int para_read (void)
{
    int b;

  do {
    if (tape.record_type == SCENE_HEADER)
    {
	sprintf(tape.info.desc[2],"ORINT: %s",tape_item(448,452));
	spot_append(tape.info.desc[2],"; INCI: ");
	spot_append(tape.info.desc[2],tape_item(453,457));
	spot_append(tape.info.desc[2],"; AZIM: ");
	spot_append(tape.info.desc[2],tape_item(479,484));
	spot_append(tape.info.desc[2],"; ELEV: ");
	spot_append(tape.info.desc[2],tape_item(496,500));
	spot_append(tape.info.desc[3],"ABS CALIB COEF: ");
	spot_append(tape.info.desc[3],tape_item(1765,1772));
	if (strcmp(tape_item(645,645),"X") == 0)
	{
	spot_append(tape.info.desc[3]," ");
	spot_append(tape.info.desc[3],tape_item(1773,1780));
	spot_append(tape.info.desc[3]," ");
	spot_append(tape.info.desc[3],tape_item(1781,1788));
	}
	spot_append(tape.info.desc[4],"ABS CALIB OFF: ");
	spot_append(tape.info.desc[4],tape_item(2277,2284));
	if (strcmp(tape_item(645,645),"X") == 0)
	{
	spot_append(tape.info.desc[4]," ");
	spot_append(tape.info.desc[4],tape_item(2285,2292));
	spot_append(tape.info.desc[4]," ");
	spot_append(tape.info.desc[4],tape_item(2293,2300));
	}
	spot_append(tape.info.desc[1],"SCE CTR TIME: ");
	spot_append(tape.info.desc[1],tape_item(581,584));
	spot_append(tape.info.desc[1]," ");
	spot_append(tape.info.desc[1],tape_item(585,586));
	spot_append(tape.info.desc[1]," ");
	spot_append(tape.info.desc[1],tape_item(587,588));
	spot_append(tape.info.desc[1]," ");
	spot_append(tape.info.desc[1],tape_item(589,590));
	spot_append(tape.info.desc[1],":");
	spot_append(tape.info.desc[1],tape_item(591,592));
	spot_append(tape.info.desc[1],":");
	spot_append(tape.info.desc[1],tape_item(593,594));
    for (b=0; b < tape.nbands; b++)
    {
	tape.band[b].ncols = atoi(tape_item(1008,1012));
	tape.band[b].nrows = atoi(tape_item(1024,1028));
    }
    tape.nrows=tape.band[0].nrows;
    tape.ncols=tape.band[0].ncols;
    return 0;
    }
    else
    {
    tape.interleaving=-1;
    }
     } while(read_tape(1));

    return 0;
}
