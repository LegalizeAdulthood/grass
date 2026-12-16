/* cpfilter.c								*/

#define TRACE
#undef TRACE
#define DEBUG
#undef DEBUG

#undef MAIN
#include "ransurf.h"

void CopyFilter(FILTER *FPtr, FILTER Filter)
{
	FUNCTION(CopyFilter);

	FPtr->Mult = Filter.Mult;
	FPtr->MaxDist = Filter.MaxDist;
	FPtr->MaxSq = Filter.MaxSq;
	FPtr->Exp = Filter.Exp;
}
