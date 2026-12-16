/* save.c								*/

#define TRACE
#undef TRACE
#define DEBUG
#undef DEBUG

#undef MAIN
#include "ransurf.h"
#include <algorithm>
#include <cstring>
#include <limits>

void SaveMap(int NumMap, int MapSeed)
{
	int	Index, Row, Col, NormIndex;
	int	LowColor, MidColor, HighColor;
	double	DownInterval, UpInterval, Value,
		Ratio, Mean, StdDev, MeanMod;
        double  MaxDist, Me, Va, SD, DI, UI, AD, Sk, Cu;
	struct Categories	Cats;
        struct Colors 		Colr;
	char	String[80], Label[240];
	FUNCTION(SaveMap);

	OutFD = G_open_cell_new( OutNames[ NumMap]);
	if( OutFD < 0) {
		sprintf( Buf, "%s: unable to open new raster map [%s]",
			G_program_name(), OutNames[ NumMap]);
		G_fatal_error("%s", Buf);
	}
    DownInterval = std::numeric_limits<double>::infinity();
    UpInterval = -DownInterval;
    for (Row = 0; Row < Rs; ++Row) {
        if (FDM >= 0 && G_get_map_row_nomask(FDM, CellBuffer, Row) < 0)
            G_fatal_error("Unable to read mask row");
        for (Col = 0; Col < Cs; ++Col) {
            if (FDM >= 0 && !CellBuffer[Col])
                continue;
            /* Value = (Value - MeanMod) / FilterSD + MeanMod / FilterSD; */
            Value = Surface[Row][Col] / FilterSD;
            Surface[Row][Col] = Value;
            UpInterval = std::max(UpInterval, Value);
            DownInterval = std::min(DownInterval, Value);
        }
    }
    if (MapCount == 0)
        DownInterval = UpInterval = 0;
	if(! Verbose->answer) {
		printf("\n%s: saving [%s] raster map layer.\nPercent complete:",
			G_program_name(), OutNames[ NumMap]);
	}
        for (Index = 0; Index < CatInfo.NumCat; Index++) {
                CatInfo.Max[Index] =  DownInterval;
                CatInfo.Min[Index] =  UpInterval;
                CatInfo.NumValue[Index] = 0;
                CatInfo.Average[Index] =  0.0;
        }
	if( DownInterval == UpInterval)
		UpInterval += .1;
        if( ! Uniform->answer) {
	     FUNCTION(NOT_UNIFORM);
             /* normal distribution */
             for (Row = 0; Row < Rs; Row++) {
                if (FDM >= 0 && G_get_map_row_nomask(FDM, CellBuffer, Row) < 0)
                    G_fatal_error("Unable to read mask row");
                for (Col = 0; Col < Cs; Col++) {
                    if (FDM >= 0 && !CellBuffer[Col])
                        continue;
			Value = Surface[ Row][ Col];
			if( Value > UpInterval) {
				Value = UpInterval;
			} else if( Value < DownInterval) {
				Value = DownInterval;
			}
                        Ratio = (Value - DownInterval) /
                                        (UpInterval - DownInterval);
                        /* Ratio in the range of [0..1] */
                        Index = (int) ((Ratio * CatInfo.NumCat) - .5);
                        CatInfo.NumValue[Index]++;
                        CatInfo.Average[Index] += Value;
                        if ( Value > CatInfo.Max[Index])
                                CatInfo.Max[Index] = Value;
                        if ( Value < CatInfo.Min[Index])
                                CatInfo.Min[Index] = Value;
                        Surface[Row][ Col] = 1 + Index;
                }
             }
        } else {
             /* mapping to cumulative normal distribution function */
             for (Row = 0; Row < Rs; Row++) {
                if (FDM >= 0 && G_get_map_row_nomask(FDM, CellBuffer, Row) < 0)
                    G_fatal_error("Unable to read mask row");
                for (Col = 0; Col < Cs; Col++) {
                    if (FDM >= 0 && !CellBuffer[Col])
                        continue;
			Value = Surface[ Row][ Col];
                        Ratio = (double) (Value - MIN_INTERVAL)/
                                        (MAX_INTERVAL - MIN_INTERVAL);
                        Index = static_cast<int>(std::clamp(Ratio, 0.0, 1.0) *
                                                 (SIZE_OF_DISTRIBUTION - 1));
                        /* Norm[Index] is always smaller than 1.  */
                        NormIndex = std::min(static_cast<int>(Norm[Index] * CatInfo.NumCat),
                                             CatInfo.NumCat - 1);
                        /* record the catogory information */
                        CatInfo.NumValue[NormIndex]++;
                        CatInfo.Average[NormIndex] += Value;
                        if ( Value > CatInfo.Max[NormIndex])
                                CatInfo.Max[NormIndex] = Value;
                        if ( Value < CatInfo.Min[NormIndex])
                                CatInfo.Min[NormIndex] = Value;
                        /* NormIndex in range of [0 .. (CatInfo.NumCat-1)] */
                        Surface[ Row][ Col] = 1 + NormIndex;
                }
             }
        }
    for (Row = 0; Row < Rs; ++Row) {
        if (FDM >= 0 && G_get_map_row_nomask(FDM, CellBuffer, Row) < 0)
            G_fatal_error("Unable to read mask row");
        for (Col = 0; Col < Cs; ++Col) {
            if (FDM >= 0 && !CellBuffer[Col])
                G_set_c_null_value(CellBuffer + Col, 1);
            else
                CellBuffer[Col] = static_cast<CELL>(Surface[Row][Col]);
        }
        if (G_put_raster_row(OutFD, CellBuffer, CELL_TYPE) < 0)
            G_fatal_error("Unable to write random surface row %d", Row + 1);
        if (!Verbose->answer)
            G_percent(Row + 1, Rs, 1);
    }
    if (G_close_cell(OutFD) < 0)
        G_fatal_error("Unable to close random surface");
	strcpy( Label, Buf);
	sprintf( String, " seed=%d", MapSeed);
	strcat ( Label, String);
	/*
	if( NumMap == 0 && Theory > 0)
		TheoryCovariance( TheoryName, Label);
	*/
	G_init_cats( CatInfo.NumCat, Label, &Cats);
	for( Index = 0; Index < CatInfo.NumCat; Index++) {
	      if( CatInfo.NumValue[Index] != 0){
	              CatInfo.Average[Index] /= CatInfo.NumValue[Index];
	              sprintf( Label, "%+lf %+lf to %+lf",
				CatInfo.Average[Index],
                                CatInfo.Min[Index],
				CatInfo.Max[Index]);
	              G_set_cat( 1 + Index, Label, &Cats);
	      }
	}
	G_write_cats( OutNames[ NumMap], &Cats);
	G_free_cats(&Cats);
        G_init_colors( &Colr);
	LowColor = (int) (127.5 * (CatInfo.Average[0] + 3.5) / 3.5);
	HighColor = (int) (255.0 - 127.5 *
			(3.5 - CatInfo.Average[CatInfo.NumCat-1]) / 3.5);
	if( Uniform->answer || LowColor < 0) LowColor = 0;
	if( Uniform->answer || HighColor > 255) HighColor = 255;
	INT(LowColor);
	INT(HighColor);
        G_add_color_rule( 1, LowColor, LowColor, LowColor,
			  High, HighColor, HighColor, HighColor, &Colr);
        if( G_write_colors( OutNames[ NumMap], G_mapset(), &Colr) == -1) {
                sprintf( Buf, "%s: unable to write colr file for %s\n",
                        G_program_name(), OutNames[ NumMap]);
                G_warning("%s", Buf);
        }
	G_free_colors(&Colr);
}
