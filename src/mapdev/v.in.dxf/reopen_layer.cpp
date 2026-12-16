/* 1/28/98 change from Jacques Bouchard <bouchard@onera.fr> */
/* written by J Moorman  
** 7/23/90
*/

#include "dxf2vect.h"
#include <stdlib.h>

#define DEBUG 

int 
dxf_reopen_layer (int type, int cl_count, int o_count)
{
	FILE *fp;

    std::string filename = std::string(base_name) + "." + closed_layers[cl_count].name;

    if (type == DXF_ASCII)
    {
		if(!ascii_flag->answer) /* FOR USE IN BINARY FILE */
			fp = dxf_open_binary_layer(filename.data(), "ab");
		else
			fp = G_fopen_append ("dig_ascii", filename.data());
    }
    else
		fp = G_fopen_append ("dig_att",filename.data());

    if (fp == NULL)
    {
		fprintf(stderr,"error: unable to open dig file\n");
		exit (-1);
    }
    /* COPY INFO FROM CLOSED_LAYERS STRUCT TO LAYERS STRUCT */    
    layers[o_count].fd = fp; 
    layers[o_count].name = closed_layers[cl_count].name;
    layers[o_count].type = closed_layers[cl_count].type;
    layers[o_count].status = 0; /* INDICATES OPENED MOST RECENTLY */
    layers[o_count].Map = closed_layers[cl_count].Map;
    if (type == DXF_ASCII && !ascii_flag->answer)
    {
	layers[o_count].Map->dig_fp = fp;
	layers[o_count].fd = NULL;
    }

    /* CHANGE THE STATUS OF CLOSED FILE POSITION TO INACTIVE */
	closed_layers[cl_count].status = -2;


    return 0;
}

