#include "kappa.h"
#include <algorithm>
#include <limits>
#include <vector>

void calc_kappa(void)
{
  int i,j;
  int s,l;
  int ns, nl;
  double p0, pC;
  double kp, vkp;
  double obs, inter1, inter2;
  long total;
  FILE *fd;

/* initialize */
  s = 0;
  l = -1;
  nl = nlayers;
  ns = nstats;
  obs = 0;
  inter1 = inter2 = 0;
  p0 = pC = 0;

  if (output == NULL)
    fd = stdout;
  else
    if ((fd = fopen (output, "a")) == NULL) {
      fprintf (stderr,
	"ERROR: can't open file <%s> to write kappa and relevant parameters\n",
	output);
      G_fatal_error("Unable to write accuracy assessment");
    }

  total = count_sum (&s,l);

/* calculate the parameters of the kappa-calculation */
  std::vector<double> pi(ncat), pj(ncat), pii(ncat), kpp(ncat);

  for (i=0; i<ncat; i++) {
   for (j=0; j<ns; j++) {
    if (Gstats[j].cats[0] == rlst[i])
      pi[i] += Gstats[j].count;

    if (Gstats[j].cats[1] == rlst[i])
      pj[i] += Gstats[j].count;

    if ((Gstats[j].cats[0] == Gstats[j].cats[1]) &&
        (Gstats[j].cats[0] == rlst[i]))
      pii[i] += Gstats[j].count;
   }
   obs += pii[i];
  }

  for (i=0; i<ncat; i++) {
    pi[i] = pi[i]/total;
    pj[i] = pj[i]/total;
    pii[i] = pii[i]/total;
    p0 += pii[i];
    pC += pi[i] * pj[i];
  }

  for (i=0; i<ncat; i++)
    if (pi[i] == 0 || pj[i] == 0 || pj[i] == 1)
      kpp[i] = -999;
    else
      kpp[i] = (pii[i] - pi[i]*pj[i])/(pi[i] - pi[i]*pj[i]);

/* print out the commission and ommission accuracy, and conditional kappa */
  fprintf(fd,"\nCats\t%% Commission\t%% Ommission\tEstimated Kappa\n");
  for (i=0; i<ncat; i++)
    if (kpp[i] == -999)
      fprintf (fd, "%ld\tNA\t\tNA\t\tNA\n", rlst[i]);
    else
      fprintf(fd,"%ld\t%f\t%f\t%f\n",
	rlst[i],100*(1-pii[i]/pi[i]),100*(1-pii[i]/pj[i]),kpp[i]);
  fprintf (fd, "\n");

  for (i=0; i<ncat; i++) {
    inter1 += pii[i]*pow(((1-pC)-(1-p0)*(pi[i]+pj[i])), 2.);
  }
  for (j = 0; j < ns; ++j) {
    if (Gstats[j].cats[0] != Gstats[j].cats[1]) {
      const long *ref = std::lower_bound(rlst, rlst + ncat, Gstats[j].cats[0]);
      const long *classified = std::lower_bound(rlst, rlst + ncat, Gstats[j].cats[1]);
      inter2 += Gstats[j].count *
          pow(pi[ref - rlst] + pj[classified - rlst], 2.0) / total;
    }
  }
  if (pC == 1) {
    kp = std::numeric_limits<double>::quiet_NaN();
    vkp = kp;
  }
  else {
    kp = (p0 - pC) / (1 - pC);
    vkp = (inter1 + pow(1 - p0, 2.0) * inter2 -
           pow(p0 * pC - 2 * pC + p0, 2.0)) / pow(1 - pC, 4.0) / total;
  }
  fprintf (fd, "Kappa\t\tKappa Variance\n");
  fprintf (fd, "%f\t%f\n", kp, vkp);

  fprintf(fd,"\nObs Correct\tTotal Obs\t%% Observed Correct\n");
  fprintf(fd, "%ld\t\t%ld\t\t%f\n", (long) obs, total, (100.*obs/total));
  if (output != NULL)
    fclose (fd);
/* print labels for categories of maps */
  prt_label();
}
