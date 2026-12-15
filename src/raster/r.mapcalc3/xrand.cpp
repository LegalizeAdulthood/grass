
#include <stdlib.h>

#include "config.h"
#include "gis.h"
#include "globals.h"
#include "expression.h"
#include "func_proto.h"

/****************************************************************
rand(lo,hi) random values between a and b
****************************************************************/

#if !defined(HAVE_DRAND48)
#define drand48() ((double)rand()/RAND_MAX)
#define lrand48() ((long)rand())
#endif

int 
f_rand(int argc, const int *argt, void **args)
{
	int i;

	if (argc < 2)
		return E_ARG_LO;
	if (argc > 2)
		return E_ARG_HI;

	switch (argt[0])
	{
	case CELL_TYPE:
	{
		CELL *res = static_cast<CELL *>(args[0]);
		CELL *arg1 = static_cast<CELL *>(args[1]);
		CELL *arg2 = static_cast<CELL *>(args[2]);
		for (i = 0; i < columns; i++)
		{
			long x = lrand48();
			int lo = arg1[i];
			int hi = arg2[i];
			if (lo > hi) { int tmp = lo; lo = hi; hi = tmp; }
			res[i] = lo + x % (hi - lo);
		}
		return 0;
	}
	case FCELL_TYPE:
	{
		FCELL *res = static_cast<FCELL *>(args[0]);
		FCELL *arg1 = static_cast<FCELL *>(args[1]);
		FCELL *arg2 = static_cast<FCELL *>(args[2]);
		for (i = 0; i < columns; i++)
		{
			double x = drand48();
			FCELL lo = arg1[i];
			FCELL hi = arg2[i];
			if (lo > hi) { FCELL tmp = lo; lo = hi; hi = tmp; }
			res[i] = (FCELL) (lo + x * (hi - lo));
		}
		return 0;
	}
	case DCELL_TYPE:
	{
		DCELL *res = static_cast<DCELL *>(args[0]);
		DCELL *arg1 = static_cast<DCELL *>(args[1]);
		DCELL *arg2 = static_cast<DCELL *>(args[2]);
		for (i = 0; i < columns; i++)
		{
			double x = drand48();
			DCELL lo = arg1[i];
			DCELL hi = arg2[i];
			if (lo > hi) { DCELL tmp = lo; lo = hi; hi = tmp; }
			res[i] = lo + x * (hi - lo);
		}
		return 0;
	}
	default:
		return E_INV_TYPE;
	}
}
