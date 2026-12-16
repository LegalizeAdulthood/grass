#include "gis.h"
#include <algorithm>
#include <string>
#include "Paintlib.h"
#include "table.h"

int assign_color (char *mapname, char *mapset,
	int min_cat, int max_cat, struct ctable *tble, char outdev[])
{
	int R,G,B;
	int i,j;
	float red,grn,blu;
	struct Colors color;

/** SET THE DEVICE ENVIROMENT VARAIBLE ************************/

    const std::string paint = std::string(G_gisbase()) + "/etc/paint";
    G_setenv("PAINT", paint.c_str());
    G_setenv("PAINTER", outdev);
    G_setenv("PAINT_DRIVER_SHELL", (paint + "/driver.sh/" + outdev).c_str());
    G_setenv("PAINT_DRIVER", (paint + "/driver/" + outdev).c_str());
	Pconnect();

/** INIT THE COLOR STRUCTURE **********************************/

	G_init_colors(&color);

/** SET COLOR FOR CATEGORY 0 **********************************/

	Pcolorvalue(tble->color_nums[0],&red,&grn,&blu);
	R = std::clamp(static_cast<int>(red * 256), 0, 255);
	G = std::clamp(static_cast<int>(grn * 256), 0, 255);
	B = std::clamp(static_cast<int>(blu * 256), 0, 255);
	G_set_color ((CELL) 0,R,G,B,&color);

/** SET COLORS FOR CATEGORIES MIN_CAT TO MAX_CAT **************/

	j = 1;
	for ( i = min_cat; i <= max_cat; i++)
	{
		Pcolorvalue (tble->color_nums[j],&red,&grn,&blu);
		R = std::clamp(static_cast<int>(red * 256), 0, 255);
		G = std::clamp(static_cast<int>(grn * 256), 0, 255);
		B = std::clamp(static_cast<int>(blu * 256), 0, 255);
		G_set_color((CELL) i, R, G, B, &color);
		j++;
	}
	Pdisconnect();

/** WRITE COLOR STRUCTURE TO COLOR TABLE FILE *****************/

	const int status = G_write_colors(mapname,mapset,&color);
	G_free_colors(&color);
	return status < 0 ? 1 : 0;
}
