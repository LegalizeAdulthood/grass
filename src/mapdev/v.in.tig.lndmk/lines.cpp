#include <string.h>
#include "gis.h"
#include "globals.h"

int do_lines (void)
{
int nrec, both_kinds;
char *tmpfile, buff[300];
FILE *fp1;

if (feature_type[3][0] != 'L') return 0;

both_kinds = both_conds(); /* init for good_one() */
is_a_match("~!~start!","");   /* init for good_one() */

fp1 = fopen(tmpfile=G_tempfile(),"w");
if (!fp1)
  G_fatal_error("Cannot create TIGER TLID selection");
nrec = 0;
tig_open('1');
while (get_tiger_record(tiger[1].fp,'1',buff+1)!=EOF) {
  if (good_one('L',buff,both_kinds)) { /* got line of right cat/fename */
    fprintf(fp1,"%.10s\n",buff+6);
    nrec++;
  }
}
fclose(fp1);
fprintf(stderr,"%d records matching requested CFCC's found for map %s \n",
     nrec, vect_name);
tig_close('1');
if (nrec)
  run_tiger_basic(tmpfile);
remove(tmpfile);
G_free(tmpfile);
if (nrec)
  build_tiger_topology();

return nrec;
}
