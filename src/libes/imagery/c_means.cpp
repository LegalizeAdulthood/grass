#include "imagery.h"
#include <math.h>

int I_cluster_means (struct Cluster *C)
{
    int band;
    int class_index;
    double m,v; /* m=mean, v=variance then std dev */
    double s;

/*
fprintf(stderr,"I_cluster_means(nbands=%d,nclasses=%d)\n",C->nbands, C->nclasses);
*/
    for (band = 0; band < C->nbands; band++)
    {
	s = (double) C->band_sum[band] ;
	m = s / (double) C->npoints;
	v = (double) C->band_sum2[band]  - s * m;
	v = sqrt (v / (double) (C->npoints - 1));
	for (class_index = 0; class_index < C->nclasses; class_index++)
	    C->mean[band][class_index] = m;
	if (C->nclasses > 1)
	    for (class_index = 0; class_index < C->nclasses; class_index++)
		C->mean[band][class_index] +=
		    ((2.0 * class_index) / (C->nclasses-1) - 1.0) * v;
    }

    return 0;
}
