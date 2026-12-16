/* main.c								*/

#define TRACE
#undef TRACE
#define DEBUG
#undef DEBUG

#define MAIN
#include "ransurf.h"
#undef MAIN

int main(int argc, char *argv[])
{
	struct GModule *module;
	int	DoMap, DoFilter, MapSeed;
	FUNCTION(main);

	G_gisinit( argv[0]);

	module = G_define_module();
	module->description =
		"Generates random surface(s) with spatial dependence.";

	Init( argc, argv);
	if( Uniform->answer)
		GenNorm();
	CalcSD();
	for( DoMap = 0; DoMap < NumMaps; DoMap++) {
		if(! Verbose->answer)
			printf( "\nStarting map [%s]\n", OutNames[DoMap]);
		if( Seeds[DoMap] == SEED_MIN - 1)
			Seeds[ DoMap] = (int) (ran1() * SEED_MAX);
		MapSeed = Seeds[DoMap];
		reset_random(MapSeed);
		ZeroMapCells();
		for( DoFilter = 0; DoFilter < NumFilters; DoFilter++) {
		    CopyFilter( &Filter, AllFilters[DoFilter]);
		    if(! Verbose->answer) {
			printf(
    "\nStarting filter #%d, distance: %.*lf, exponent: %.*lf, flat: %.*lf",
			DoFilter,
			Digits( 2.0 * Filter.MaxDist, 6),
			2.0 * Filter.MaxDist,
			Digits( 1.0 / Filter.Exp, 6),
			1.0 / Filter.Exp,
			Digits( Filter.Mult, 6),
			Filter.Mult);
			printf( "\nPercent done:");
		    }
		    MakeBigF();
		    CalcSurface();
		}
		if(! Verbose->answer) printf( "\n");
		SaveMap( DoMap, MapSeed);
	}
    if (FDM >= 0)
        G_close_cell(FDM);
    for (int map = 0; map < NumMaps; ++map)
        G_free(OutNames[map]);
    for (int row = 0; row < Rs; ++row)
        G_free(Surface[row]);
    for (int row = 0; row < BigF.NumR; ++row)
        G_free(BigF.F[row]);
    G_free(BigF.F);
    G_free(BigF.LowBF);
    G_free(BigF.HihBF);
    G_free(OutNames);
    G_free(Surface);
    G_free(Seeds);
    G_free(Norm);
    G_free(CellBuffer);
    G_free(AllFilters);
    G_free(CatInfo.NumValue);
    G_free(CatInfo.Average);
    G_free(CatInfo.Min);
    G_free(CatInfo.Max);
    return 0;
}
