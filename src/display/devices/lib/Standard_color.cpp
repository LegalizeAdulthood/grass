#include "colors.h"
#include "driverlib.h"

int Standard_color(int number)
{
	if (get_table_type() == FIXED)
{
		color(get_standard_color(number)) ;
}
	else
		color(number);
	return 0;
}
