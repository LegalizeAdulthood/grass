#include "gis.h"
#include "local_proto.h"

void c_count(DCELL *result, DCELL *values, int n)
{
	int count;
	int i;

	count = 0;

	for (i = 0; i < n; i++)
		if (!G_is_d_null_value(&values[i]))
			count++;

	*result = count;
}

