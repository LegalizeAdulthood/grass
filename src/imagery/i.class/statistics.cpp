#include <chrono>
#include "globals.h"
#include "local_proto.h"
#include "statistics.h"

#define PN Region.perimeter_npoints
#define P  Region.perimeter

int *Band_min;
int *Band_max;
float *Band_sum;		/* for means, variances */
float **Band_product;
int **Band_histo;
int np;			/* number of points in sample */
static int usable_signature = 0;

/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
int
init_sig_routines (int nbands)
{
  int i;
  if ((Band_min= (int *) G_calloc(nbands, sizeof(int)))==NULL ||
      (Band_max= (int *) G_calloc(nbands, sizeof(int)))==NULL ||
      (Band_sum= (float *) G_calloc(nbands, sizeof(float)))==NULL ||
      (Band_product= (float **) G_calloc(nbands, sizeof(float *)))==NULL ||
      (Band_histo= (int **) G_calloc(nbands, sizeof(int *)))==NULL)
    G_fatal_error("Unable to allocate space for signature statistics.");
  for(i=0; i<nbands; i++){
    if ((Band_product[i]= (float *) G_calloc(nbands, sizeof(float)))==NULL ||
	(Band_histo[i]= (int *) G_calloc(MAX_CATS, sizeof(int)))==NULL)
      G_fatal_error("Unable to allocate space for signature statistics.");
  }

  return 0;
}


/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
int
prepare_signature (int nbands)
{
  char msg[100];
  int b, b2;
  int n;
  int i;
  int x0, x1;
  int x;
  int y;
  using Clock = std::chrono::steady_clock;

  Menu_msg("Preparing signature...");

  usable_signature = 0;
  if (PN%2)
    {
      G_warning("prepare_signature: outline has odd number of points");
      return(0);
    }

  for (b = 0; b < nbands; b++)
    {
      Band_sum[b] = 0.0;
      for (b2 = 0; b2 < nbands; b2++)
	Band_product[b][b2] = 0.0;
      for (b2 = 0; b2 < MAX_CATS; b2++)
	Band_histo[b][b2] = 0;
    }
  np = 0;

  Clock::time_point next_update = Clock::now() + std::chrono::seconds(10);
  for (i = 1; i < PN; i += 2)
    {
      if (signalflag.interrupt) break;

      if (Clock::now() >= next_update)
	{
	  sprintf(msg,"Preparing signature... %.0f%% complete", (float) i/PN * 100.0);
	  Menu_msg(msg);
	  next_update = Clock::now() + std::chrono::seconds(10);
	}

      y = P[i].y ;
      if (y != P[i-1].y)
	{
	  sprintf (msg,"prepare_signature: scan line %d has odd number of points", (i+1)/2);
	  G_warning("%s", msg);
	  return(0);
	}
      readbands(nbands, y);

      x0 = P[i-1].x - 1;
      x1 = P[i].x - 1;

      if (x0 < 0 || x0 > x1 || x1 >= G_window_cols())
	{
	  G_warning ("signature: invalid perimeter points");
	  return(0);
	}

      for (x=x0; x<=x1; x++)
	{
	  np++;			/* count interior points */
	  for (b=0; b<nbands; b++)
	    {
	      n = Bandbuf[b][x];
	      if (n < 0 || n > MAX_CATS-1)
		{
		  G_warning("prepare_signature: data error");
		  return (0);
		}
	      Band_sum[b] += n;	/* sum for means */
	      Band_histo[b][n]++;	/* histogram */
	      if (np == 1)
		Band_min[b] = Band_max[b] = n;
	      if (Band_min[b] > n) Band_min[b] = n; /* absolute min, max */
	      if (Band_max[b] < n) Band_max[b] = n;

	      for (b2 = 0 ; b2 <= b; b2++) /* products for variance */
		Band_product[b][b2] += n * Bandbuf[b2][x];
	    }
	}
    }
  Menu_msg("");

  return (usable_signature = !signalflag.interrupt && np > 1);
}

/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/

/* for menu to know if we have a signature */
int
have_signature (void)
{
	return (usable_signature);
}

/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
void assign_signature(One_Sig &signature, int nbands)
{
  int b, b2;
  signature.npoints = np;
  signature.status = 1;
  for (b = 0; b < nbands; b++)
    {
      signature.mean[b] = MEAN(b);
      for (b2 = 0; b2 <= b; b2++)
	signature.var[b][b2] = VAR(b,b2)/(np-1);
    }
}
