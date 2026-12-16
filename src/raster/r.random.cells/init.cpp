/*
 * $Id$
 */

/* init.c								*/

#define TRACE
#undef TRACE
#define DEBUG
#undef DEBUG

#undef MAIN
#include "ransurf.h"
#include <algorithm>
#include <cstdlib>
#include <random>

static void check_map_name(char *name);

void Init(int argc, char *argv[])
{
    struct Option 	*SeedStuff;
    struct Cell_head	Region;
    int Count;
    int			FD, row, col;
    double MinRes;
    FUNCTION(Init);

    Output 		= G_define_option() ;
    Output->key       	= "output";
    Output->type      	= TYPE_STRING;
    Output->required  	= YES;
    Output->multiple  	= NO;
    Output->description	= "Name of indepent cells map";
    Output->gisprompt  	= "new,cell,raster" ;

    Distance             = G_define_option() ;
    Distance->key        = "distance";
    Distance->type       = TYPE_DOUBLE;
    Distance->required   = YES;
    Distance->multiple   = NO;
    Distance->description=
    "Input value: max. distance of spatial correlation (value(s) >= 0.0)";

    SeedStuff             = G_define_option() ;
    SeedStuff->key        = "seed";
    SeedStuff->type       = TYPE_INTEGER;
    SeedStuff->required   = NO;
    SeedStuff->description=
   "Input value: random seed (SEED_MIN >= value >= SEED_MAX), default [random]";

    if (G_parser(argc, argv))
        exit (1);

    Rs = G_window_rows();
    Cs = G_window_cols();
    G_get_set_window(&Region);
    EW = Region.ew_res;
    NS = Region.ns_res;
    if( EW < NS)	MinRes = EW;
    else		MinRes = NS;
    CellBuffer = G_allocate_cell_buf();
    /* Out = FlagCreate( Rs, Cs); */
    Out = (CELL **) G_malloc( sizeof(CELL *) * Rs);
    for( row = 0; row < Rs; row++) {
	Out[ row] = G_allocate_cell_buf();
	G_zero_cell_buf( Out[ row]);
    }
    Cells = FlagCreate(Rs, Cs);
    if (!Cells)
        G_fatal_error("Unable to allocate the cell mask");
    CellCount = 0;
    if (NULL != G_find_file( "cell", "MASK", G_mapset())) {
        if ((FD = G_open_cell_old( "MASK", G_mapset())) < 0) {
                G_fatal_error(" unable to open MASK");
                exit( -1);
        } else {
                for (row = 0; row < Rs; row++)     {
                        if (G_get_map_row_nomask(FD, CellBuffer, row) < 0)
                            G_fatal_error("Unable to read mask row");
                        for( col = 0; col < Cs; col++)     {
                                if( CellBuffer[ col]) {
                                        FLAG_SET( Cells, row, col);
					CellCount++;
                                }
                        }
                }
                G_close_cell ( FD);
        }
    } else {
	for (row = 0; row < Rs; row++)     {
                for( col = 0; col < Cs; col++)     {
                       FLAG_SET( Cells, row, col);
                }
	}
	CellCount = Rs * Cs;
    }
    if( ! Output->answer) {
        G_fatal_error("There should be an output map");
    } else {
        check_map_name(Output->answer);
    }
    sscanf( Distance->answer, "%lf", &MaxDist);
    if (!std::isfinite(MaxDist) || MaxDist < 0.0) {
	G_fatal_error( "distance must be >= 0.0");
    }
    DOUBLE(MaxDist);
    MaxDistSq = MaxDist * MaxDist;
    if (!SeedStuff->answer) {
        std::random_device source;
        Seed = static_cast<int>(source() % SEED_MAX);
    }
    else {
        sscanf(SeedStuff->answer, "%d", &Seed);
        if (Seed > SEED_MAX || Seed < SEED_MIN) {
            Seed %= SEED_MAX;
            if (Seed < SEED_MIN)
                Seed += SEED_MAX;
        }
    }
    if (CellCount == 0)
        return;
    DoNext = (CELLSORTER *) G_malloc( CellCount * sizeof(CELLSORTER));
    Count = 0;
    for( row = 0; row < Rs; row++) {
	for( col = 0; col < Cs; col++)     {
		if( 0 != FlagGet( Cells, row, col)) {
			DoNext[ Count].R = row;
			DoNext[ Count].C = col;
			DoNext[ Count].Value = GasDev();
			if( ++Count == CellCount) {
				row = Rs;
				col = Cs;
			}
		}
	}
    }
    std::sort(DoNext, DoNext + CellCount, [](const CELLSORTER &left, const CELLSORTER &right) {
        return left.Value < right.Value;
    });
}

static void check_map_name(char *Name)
{
        if (G_legal_filename (Name) == -1) {
                snprintf(Buf, sizeof(Buf), "%s: map name [%s] not legal for GRASS\n",
                        G_program_name(), Name);
                G_fatal_error("%s", Buf);
                exit (1);
        }
}
