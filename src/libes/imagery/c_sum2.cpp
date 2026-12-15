#include "imagery.h"

/* compute sum of squares for each class */
int I_cluster_sum2(struct Cluster *C)
{
    int p, band, class_index;
    double q;

/*
fprintf (stderr, "I_cluster_sum2(npoints=%d,nclasses=%d,nbands=%d)\n", C->npoints, C->nclasses, C->nbands);
*/
    for (class_index=0; class_index < C->nclasses; class_index++)
	for (band = 0; band < C->nbands; band++)
	    C->sum2[band][class_index] = 0;

    for (p = 0; p < C->npoints; p++)
    {
	class_index = C->class_index[p];
	if (class_index < 0)
	    continue;
	for (band = 0; band < C->nbands; band++)
	{
	    q = (double)C->points[band][p];
	    C->sum2[band][class_index] += q*q;
	}
    }

    return 0;
}
