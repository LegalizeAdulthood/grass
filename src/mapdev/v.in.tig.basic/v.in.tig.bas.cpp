
/* Build GRASS dig file from Tiger Types 1 and 2 data and optionally
   update the rep. point(X,Y), etc., in the v.db.rim data base 
   Open Type 1, Type2, v.db.rim and dig files first
   1. Count the lines in Type 2 and
   2. Build Type 2 pointer table (TLID, position and RTSQ),
       in memory or on disk depending on size of Type 2 file and
       value of block2.  If -p, try to use existing file.
   3. Sort table by TLID in Tiger (by sections if disk file needed)
   4. Read each Type 1 record and associated Type 2 records (if any)
   5. If UTM, convert coords to UTM
   6. Calculate representative point for line
   7. Write line coordinates to dig (vector) file (as AREA boundary)
   8. Write representative point to dig_att (attribute) file
   9. Write mods file for v.db.rim data base, if requested
  10. Run v.support, if requested
*/

#include <string.h>
#include <algorithm>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <stdlib.h>
#include "gis.h"
#include "CC.h"
#include "dig_atts.h"
#include "Vect.h"
#include "run_command.h"

#define REC1_LEN 229
#define RECNUM 6
#define REC1_X 191
#define REC1_Y 201
#define REC1_X_LEN 10
#define REC1_Y_LEN 9

#define REC2_LEN 209
#define SEQ 16
#define SEQ_LEN 3
#define REC2_X1 19
#define REC2_Y1 29
#define REC2_X_LEN 10
#define REC2_Y_LEN 9

#define BLKL 183
#define BLKR 187

#define ARRAY_MAX 4000

int zone,proj;
char sphere[100];

struct r2 {
	int tlid;
	int rs;
	long pos;
	}
	*rec2,*p1,*p2,*pstop,*pstart ;

#include "v_in_tig_basic.h"

/* for qsort of type 2 records by tlid  and rtsq*/
int cmp_type2 (const void *qq1, const void *qq2)
{
  const struct r2 *q1 = static_cast<const struct r2 *>(qq1);
  const struct r2 *q2 = static_cast<const struct r2 *>(qq2);
  if (q1->tlid != q2->tlid)
    return q1->tlid < q2->tlid ? -1 : 1;
  return q1->rs - q2->rs;
}

int usage (char *p)
{
char msg[300];
switch(proj){
  case PROJECTION_LL:
    sprintf(msg, "USAGE: %s t1=Tiger1_file t2=Tiger2_file out=vect_map\n",p);
    break;
  case PROJECTION_UTM:
    sprintf(msg,
    "USAGE: %s t1=Tiger1_path t2=Tiger2_path out=vect_map z=utm_zone s=spheriod\n",p);
    break;
  default:
    strcpy(msg,
    "You are not in a UTM or Lat-Long location.  Don't use this program.");
    break;
  }
  G_fatal_error("%s", msg);
  return EXIT_FAILURE;
}

double mscale (double v)
{
  return v/1000000.0;
}

int main (int argc, char *argv[])
{
struct Map_info new_map;
struct line_pnts *lpts;
struct dig_head head = {};

FILE *tiger1;
FILE *tiger2; 
FILE *v_db;
FILE *fp_att;
FILE *tig2_tab_fp;
FILE *fp_tlid;

char *vdbrim_file = nullptr, *tlid_file;
char t1buf[250], t2buf[250];
int vdbrim_out,quiet,topology,dont_keep_pf; /* flags */
int type1_count, type2_count, type2_data[2] = {}, block2;
int in_mem,found,record,now_done,rtsq;
int i,ic,j,ip;
int leftbg, rightbg;
double max_x,max_y,min_x,min_y;
double xtmp[12],ytmp[12];
double rep_x, rep_y, d, xarray[ARRAY_MAX] = {}, yarray[ARRAY_MAX] = {};
long offset;

struct Flag *flag1 ;
struct Flag *flag2 ;
struct Flag *flag3 ;
struct Flag *flag4 ;
struct Option *opt1 ;
struct Option *opt2 ;
struct Option *opt3 ;
struct Option *opt4 ;
struct Option *opt5 ;
struct Option *opt6 ;
struct GModule *module ;

G_gisinit (argv[0]);

proj = G_projection();

    module = G_define_module();
    module->description = "Import U.S. Census Bureau TIGER files";

/* Define the different options */

    opt1 = G_define_option() ;
    opt1->key        = "t1";
    opt1->type       = TYPE_STRING;
    opt1->required   = YES;
    opt1->description= "TIGER Type 1 file path/name" ;

    opt2 = G_define_option() ;
    opt2->key        = "t2";
    opt2->type       = TYPE_STRING;
    opt2->required   = YES;
    opt2->description= "TIGER Type 2 file path/name" ;

    opt3 = G_define_option() ;
    opt3->key        = "out";
    opt3->type       = TYPE_STRING;
    opt3->required   = YES;
    opt3->description= "Name of vector map to create";

    opt4 = G_define_option() ;
    opt4->key        = "zone";
    opt4->type       = TYPE_INTEGER;
    opt4->required   = NO;
    if (proj == PROJECTION_UTM)
    {
      sprintf(t1buf,"%d",G_zone() );
      opt4->answer     = t1buf;
    }
    opt4->options    = "1-60";
    opt4->description= "UTM zone number; default is location zone";

    opt5 = G_define_option() ;
    opt5->key        = "spheroid";
    opt5->type       = TYPE_STRING;
    opt5->required   = NO;
    if (proj == PROJECTION_UTM)
    {
      opt5->answer     = "clark66";
    }
    opt5->description= "Spheroid for LL to UTM conversion; see m.gc.ll";

    opt6 = G_define_option() ;
    opt6->key        = "tlid";
    opt6->type       = TYPE_STRING;
    opt6->required   = NO;
    opt6->answer     = NULL;
    opt6->description= "Path/file with list of TLID numbers to extract";

/* Define the different flags */

    flag1 = G_define_flag() ;
    flag1->key         = 'q' ;
    flag1->description = "Perform functions quietly" ;

    flag2 = G_define_flag() ;
    flag2->key         = 't' ;
    flag2->description = "Build topology (dig_plus) file when done" ;

    flag3 = G_define_flag() ;
    flag3->key         = 'v' ;
    flag3->description = "Write update file for v.db.rim Tiger database" ;

    flag4 = G_define_flag() ;
    flag4->key        = 'p' ;
    flag4->description="Create Type 2 pointer file each time";

    if (G_parser(argc, argv) != 0)
	exit(-1);

    if (proj != PROJECTION_LL && proj != PROJECTION_UTM) usage(argv[0]);

    quiet        = flag1->answer;
    topology     = flag2->answer;
    vdbrim_out   = flag3->answer;
    dont_keep_pf = flag4->answer;

    v_db = NULL;

if (proj == PROJECTION_UTM) {
  zone = (int) strtol(opt4->answer, (char **)NULL, 10);
  G_strncpy(sphere, opt5->answer, sizeof(sphere) - 1);
}

char *dig_name = opt3->answer;

 /* open new map and files */
if (1 != Vect_open_new(&new_map,dig_name))
	G_fatal_error("Can't open the new binary dig file");

if ((fp_att = G_fopen_new("dig_att",dig_name)) == NULL)
	G_fatal_error("Can't open dig_att file for Master binary map");

if ((tiger1 = fopen(opt1->answer,"rb")) == NULL)
	G_fatal_error("Can't open Tiger Type 1 file.");

if ((tiger2 = fopen(opt2->answer,"rb")) == NULL)
	G_fatal_error("Can't open Tiger Type 2 file.");

fp_tlid = NULL;
if ((tlid_file=opt6->answer)!=NULL)
  if ((fp_tlid = fopen(opt6->answer,"r"))== NULL)
	G_fatal_error("Can't open TLID number file.");

if (vdbrim_out)
  if ((v_db = fopen(vdbrim_file=G_tempfile(),"w")) == NULL)
	G_fatal_error("Can't open v.db.rim temporary file.");

if (!quiet) fprintf(stderr,"Working . . .\n");
in_mem = 0;
type2_count = 0;

/* make sortfile  -  name of pointer file in tmp dir */
const std::string sortfile = make_sort_name(opt2->answer);
std::string active_sortfile = sortfile;

/* see if old pointer file needed and present */
if ( !dont_keep_pf && ((tig2_tab_fp=fopen(sortfile.c_str(),"rb")) != NULL) ) {
  /* if so, read first number */
  if (fread(type2_data, sizeof(type2_data), 1, tig2_tab_fp) != 1 ||
      type2_data[0] < 0 || type2_data[0] > type2_number(tiger2) ||
      type2_data[1] < 1 || type2_data[1] > std::max(1, type2_number(tiger2))) {
    fclose(tig2_tab_fp);
    goto makenewone;
  }
  type2_count = type2_data[0];
  block2      = type2_data[1];
  rec2=(struct r2 *) calloc(static_cast<size_t>(block2)+1,sizeof(struct r2));
  if (rec2 == NULL){
    G_warning("Could not allocate space to use old pointer file, making new");
    fclose(tig2_tab_fp);
    type2_count = 0;
    goto makenewone;
  }
  if (type2_count <= block2) { /*  do in_mem stuff if small enough */
    in_mem = 1;
    if(type2_count !=
       fread((char *)rec2,sizeof(struct r2),type2_count,tig2_tab_fp))
         G_fatal_error("Pointer read count wrong.");
  }
  fclose(tig2_tab_fp); tig2_tab_fp = NULL;
}

else { /* create a new pointer file */
makenewone:
  /* allocate as much space as possible */
  block2 = std::max(1, type2_number(tiger2));
  while ((rec2 = static_cast<struct r2 *>(calloc(static_cast<size_t>(block2) + 1,
                                                sizeof(struct r2)))) == nullptr) {
    if (block2 == 1)
      G_fatal_error("Cannot allocate a TIGER shape pointer");
    block2 = std::max(1, block2 / 2);
  }

  const std::unique_ptr<char, decltype(&G_free)> temporary(G_tempfile(), G_free);
  active_sortfile = temporary.get();
  tig2_tab_fp = fopen(active_sortfile.c_str(), "wb");
  if (tig2_tab_fp == NULL)
    G_fatal_error("Can't open temp Tiger Type 2 pointer file.");
  /* reserve space */
  fwrite((char *)type2_data,sizeof(type2_data),1,tig2_tab_fp);
  /* count type 2 records and build disk table of pointers */
  pstop = rec2 + block2;
  while (1) {
    for (p1=rec2; p1 < pstop; p1++) {
        p1->pos = ftell(tiger2);  /* get position in file */
        i = get_tiger_record(tiger2,'2',t2buf);
        if (i == EOF)  break;
	p1->tlid = my_atoi(t2buf+RECNUM-1,10);
	p1->rs   = my_atoi(t2buf+RECNUM+10-1,3);
	type2_count++;
    }
    if (p1 > rec2) {
      j = p1 - rec2;
      qsort(rec2,j,sizeof(struct r2),cmp_type2);
      if (i==EOF && type2_count<=block2)
        in_mem = 1;
      fwrite((char *) rec2,sizeof(struct r2),j,tig2_tab_fp);
    }
    if (i == EOF) break;
  }
  rewind(tig2_tab_fp); /* write actual count and allocate block size */
  type2_data[0] = type2_count;
  type2_data[1] = block2;
  fwrite((char *)type2_data,sizeof(type2_data),1,tig2_tab_fp);
  if (fclose(tig2_tab_fp) != 0)
    G_fatal_error("Cannot finish TIGER Type 2 pointer file.");
  tig2_tab_fp = nullptr;
  if (!dont_keep_pf) {
    std::error_code error;
    std::filesystem::rename(active_sortfile, sortfile, error);
    if (!error)
      active_sortfile = sortfile;
  }
}

if (!in_mem) {
  tig2_tab_fp = fopen(active_sortfile.c_str(), "rb");
  if (tig2_tab_fp == NULL)
    G_fatal_error("Can't reopen Type 2 temporary pointer file.");
}

if (!quiet){
  fprintf(stderr,"Type 2 pointer file: %s\n\nUsing ",active_sortfile.c_str());
  if (in_mem) fprintf(stderr,"memory copy of");
  else        fprintf(stderr,"disk (%d blocks)",(type2_count-1)/block2 +1);
fprintf(stderr," pointer list for %d type 2 records\n",type2_count);
}

  /* set default max and min coords */
max_x = max_y = -5.0E+9;
min_x = min_y = 1.0E+10;

/* The coordinate arrays are zeroed before the first record. */

pstop = rec2 + std::max(0, std::min(type2_count, block2) - 1);
pstart=rec2;
type1_count = 0;
lpts = Vect_new_line_struct();
/* The BIG LOOP */
while ((get_tiger_record(tiger1,'1',t1buf)) != EOF) /* get a type 1 record */
{
	  /* get record number */
	record = my_atoi(t1buf+RECNUM-1,10);
	if (tlid_file != NULL && !check_wanted(record,fp_tlid)) continue;

	type1_count++ ; /* count them */
        int last_shape = 0;

	 /* get starting node */
	ll_from_str(t1buf+REC1_X-1,xarray,yarray);

	if (!quiet){
	  if (!(record%50))
	    fprintf(stderr,"\nTLID=%d ",record);
	  else fprintf(stderr,".");
	}

	  /* extract the shape records -- the big job */
	  /* handles memory or disk pointer table */
        if (!in_mem) /* position file past first number */
	  fseek(tig2_tab_fp,(long) sizeof(type2_data),0);
	   
        while (1){
          if (!in_mem) {
	     j = fread((char *)rec2,sizeof(struct r2),block2,tig2_tab_fp);
             if (j == 0) goto tailend;
	     pstart=rec2;
             pstop = rec2 + (j-1);
	     if ((pstop->tlid < record) || (rec2->tlid > record)) continue;
                    /* can't be in this block! */
	  }
	     /* skip if no more pointers in memory */
	  if (pstart>=pstop && pstop->tlid==0 && in_mem) goto tailend;
	  for (p1=pstart; p1 <= pstop; p1++){
	           /* skip already used (zeroed) ones; in_mem only */
	    if ((i=p1->tlid) == 0) {
	        if (p1>=pstop) break;
	        p1 = p1 + (p1->rs - 1);
	        continue;
	    }
	    if ( i < record)  continue;
	    if ( i >  record) break; /* not here; they are sorted */
	    /* must be equal; there is a type 2, get points */
	    if ((rtsq=r_shape_file(p1,xtmp,ytmp,tiger2))==0)
	          goto tailend; /* should not happen! */
	    if (in_mem) {
	        p1->tlid = 0;    /* Zero pointer */
	          /* set offset to next good one */
	        p2 = p1 + 1;
	        if (p1<pstop && p2->tlid == 0){
	          i = p2->rs;
	          (p1+i)->rs = p1->rs =  i + 1;
	        }
	        else p1->rs = 1;

	        p2 = p1 > pstart ? p1 - 1 : nullptr;
	        if (p2 && p2->tlid == 0) {
	          p2 = p1 - (p2->rs);
	          p2->rs = p1->rs + (p1-1)->rs;
	          i = p1->rs - 1;
	          (p1+i)->rs = p2->rs;  
	          p1 = p2 + (p2->rs - 1);
	        }
	        else p1 = p1 + (p1->rs - 1);

	    }
	    for (i=1; i<=10; i++) { /* copy data to arrays */
		  ic = (rtsq-1)*10 + i;
                  if (ic >= ARRAY_MAX - 1)
                    G_fatal_error("Too many TIGER shape coordinates for TLID %d", record);
		  yarray[ic] = ytmp[i] ;
		  xarray[ic] = xtmp[i];
                  if (xtmp[i] == 0.0 && ytmp[i] == 0.0) break;
                  last_shape = std::max(last_shape, ic);
	    }
	   } /* end of for */
	   if (in_mem) goto tailend;
	} /* end of while(1) */

	tailend:
 	    /* count coord pairs */
	for (i=1; i < ARRAY_MAX && (xarray[i] != 0.0 || yarray[i] != 0.0); ++i) { }
        if (i >= ARRAY_MAX)
            G_fatal_error("Too many TIGER shape coordinates for TLID %d", record);

            /* stuff in the last point */
	ll_from_str(t1buf+REC1_X+REC1_X_LEN+REC1_Y_LEN -1,xarray+i,yarray+i);

            /* points now go from 0 to i ( i+1 points) */
	ip = i + 1; /* now there are ip LAT-LONG  points on line */

	if (proj==PROJECTION_UTM) make_utms(xarray,yarray,&zone,ip);

	/* update header coords */
	set_max_min(xarray,yarray,ip,&min_x,&min_y,&max_x,&max_y);

	    /* calc rep point */
	if (ip<3){rep_x= (xarray[0]+xarray[1]) / 2.0;
		  rep_y= (yarray[0]+yarray[1]) / 2.0;
		 }
	else	 {rep_x = xarray[ip/2];
	 	  rep_y = yarray[ip/2];
		 }

             /* write attribute point and record number */
	write_att(fp_att,'L',rep_x,rep_y,record);

             /* write line to dig file */
	Vect_copy_xy_to_pnts(lpts,xarray,yarray,ip);
	offset = Vect_write_line(&new_map,AREA,lpts);

     if (vdbrim_out) {
	  /* update rep point and other info in v.db.rim data base */

	fprintf(v_db,".c\ntlid %d\n",record);
	if (proj==PROJECTION_UTM){
	fprintf(v_db,"e %12.2f\nn %12.2f\n",rep_x,rep_y);
	fprintf(v_db,"freast %12.2f\ntoeast %12.2f\n",xarray[0],xarray[i]);
	fprintf(v_db,"frnorth %12.2f\ntonorth %12.2f\n",yarray[0],yarray[i]);
	}
	else {
	fprintf(v_db,"e %12.6f\nn %12.6f\n",rep_x,rep_y);
	fprintf(v_db,"freast %12.6f\ntoeast %12.6f\n",xarray[0],xarray[i]);
	fprintf(v_db,"frnorth %12.6f\ntonorth %12.6f\n",yarray[0],yarray[i]);
	}
	  /* compute block group values for left and right */
	leftbg  = my_atoi(t1buf+BLKL-1,3) / 100;
	rightbg = my_atoi(t1buf+BLKR-1,3) / 100;

	fprintf(v_db,"bgl %d\nbgr %d\n",leftbg,rightbg);
	fprintf(v_db,"vectoff %ld\n", offset);
	fprintf(v_db,"map 1\nvt L\n.e\n");
     }
     /* Zero the used part, including shape records beyond any sequence gap. */
     for (i = 1; i <= std::max(ip - 1, last_shape); ++i) {
         xarray[i] = 0.0;
         yarray[i] = 0.0;
     }
} /* end of big loop */

free (rec2); /* in case space needed for v.support */
if (tig2_tab_fp != NULL) 
  fclose(tig2_tab_fp);
if (active_sortfile != sortfile)
  remove(active_sortfile.c_str());

if (v_db != NULL)
  fclose(v_db);

if (fp_tlid != NULL)
  fclose(fp_tlid);

/* fill the dig header */
  /* get the current date */
const std::time_t now = std::time(nullptr);
const std::tm *date = std::localtime(&now);
if (date)
    std::strftime(head.date, sizeof(head.date), "%m/%d/%y", date);

strcpy(head.organization,"Family of TIGER users");
G_strncpy(head.your_name, G_whoami(), sizeof(head.your_name) - 1);
G_strncpy(head.map_name, dig_name, sizeof(head.map_name) - 1);
strcpy(head.source_date,"1990");
strcpy(head.line_3,"Map of TIGER lines");
 /* really 100000, but this may fool topology building for v.in.landmark */
head.orig_scale = 1000L;
d = 10.0;
if (proj==PROJECTION_LL) d = 0.0001;
head.digit_thresh = 0.0;
head.map_thresh = 0.0;
if (proj==PROJECTION_UTM)
  head.plani_zone = zone;
else
  head.plani_zone = 0;
/* set limits in dig header +/- some leaway */
head.W = min_x - d;
head.E = max_x + d;
head.N = max_y + d;
head.S = min_y - d;

/* write the dig header again*/
Vect_destroy_line_struct(lpts);
Vect_copy_head_data(&head,&(new_map.head));
Vect_close(&new_map);
fclose(fp_att);
fclose(tiger1);
fclose(tiger2);

if (topology) {
  const std::string program = (std::filesystem::path(G_gisbase()) /
      "etc" / ("v.build" GRASS_EXECUTABLE_SUFFIX)).string();
  if (run_command(program, {program, std::string("map=") + dig_name}) != 0)
      G_warning("Could not run v.support to build topology.");
}
if (!quiet) {
  fprintf(stderr,"\n%d Type 1 and %d ",type1_count,type2_count);  
  fprintf(stderr,"Type 2 TIGER records processed to\n");
  fprintf(stderr,"create the GRASS4 vector file <%s> in mapset <%s>\n",
     dig_name,G_mapset() );
}
if (vdbrim_out) {
  const std::filesystem::path source(vdbrim_file);
  const std::filesystem::path update = source.parent_path() / dig_name;
  std::error_code error;
  std::filesystem::rename(source, update, error);
  if (error)
    G_fatal_error("Cannot stage TIGER database update: %s", error.message().c_str());
  G_free(vdbrim_file);
  if (!quiet) {
  fprintf(stderr,"\nFile to update v.db.rim database written to:\n%s",
          update.string().c_str());
  fprintf(stderr,"\nIt may be destroyed when you exit GRASS.");
  fprintf(stderr,"\nUse it, move it, or loose it.\n");
  }
}

exit (0);
} /* end of main() */

/* Make a reusable sortfile name for this edition of the Type 2 file. */
std::string make_sort_name(const char *source)
{
    const std::unique_ptr<char, decltype(&G_free)> tmp(G_tempfile(), G_free);
    const std::filesystem::path directory = std::filesystem::path(tmp.get()).parent_path();
    std::error_code error;
    const std::filesystem::path input = std::filesystem::absolute(source, error);
    const std::filesystem::file_time_type timestamp =
        std::filesystem::last_write_time(source, error);
    const std::filesystem::file_time_type::duration since_epoch =
        timestamp.time_since_epoch();
    // Split the timestamp so a wide file-clock tick count need not be narrowed.
    const std::chrono::seconds seconds =
        std::chrono::duration_cast<std::chrono::seconds>(since_epoch);
    const long long subsecond_ticks =
        static_cast<long long>((since_epoch - seconds).count());
    const std::string key = (error ? source : input.string()) + ":" +
        std::to_string(seconds.count()) + ":" + std::to_string(subsecond_ticks);
    const std::string name = "tig2-" + std::to_string(std::hash<std::string>{}(key));
    return (directory / name).string();
}

int 
set_max_min (double *ax, double *ay, int n, double *min_x, double *min_y, double *max_x, double *max_y)
{
double x,y;
int i;

  for (i=0; i<n; i++) {
    x = ax[i];
    y = ay[i];
    if (x < *min_x) *min_x = x;
    if (y < *min_y) *min_y = y;
    if (x > *max_x) *max_x = x;
    if (y > *max_y) *max_y = y;
  }

  return 0;
}

static int init_once=0;

int 
make_utms (double *x, double *y, int *zone, int n)
{
int i;
double lt, ln;

	if (!init_once) {
		if (proj!=PROJECTION_UTM)
		  G_fatal_error("Can't do UTM conversions in this location!");
		if ((CC_u2ll_spheroid(sphere)!=1))
			G_fatal_error(
		"\nBad spheroid.  See m.gc.ll manual page for choices.");
		init_once = 1;
	}
	for (i=0; i<n; i++) {
		ln = x[i]*3600.0;
		if (ln == 0.0) return 0; /* done if x=0 */
		if (ln < 0.0) ln = -ln;
		lt =  y[i]*3600.0;
		CC_ll2u( lt, ln, &x[i], &y[i], zone);
	}

  return 0;
}


/* read the next shape record */
int 
r_shape_file (struct r2 *q1, double *xtmp, double *ytmp, FILE *f2)
{
char *cp,buf[300];
int shape_tlid,shape_rtsq,i;
double dx, dy;

  if (fseek(f2, q1->pos, SEEK_SET) != 0  ||
      get_tiger_record(f2,'2',buf) == EOF) return (0);
  shape_tlid = my_atoi(buf+RECNUM-1,10);
  shape_rtsq = my_atoi(buf+RECNUM+10-1,3);
  if ((shape_tlid != q1->tlid) || (shape_rtsq != q1->rs) || shape_rtsq < 1) {
    sprintf(buf,"\n TLID=%d %d or\n RTSQ=%d %d\n doesn't match for a Type 2 record!",
        shape_tlid,q1->tlid,shape_rtsq,q1->rs);
    G_fatal_error("%s", buf);
  }
	
  for (cp=buf+REC2_X1-1,i=1; i<=10; cp=cp+(REC2_X_LEN+REC2_Y_LEN), i++)
  {
  ll_from_str(cp,xtmp+i,ytmp+i);
  if (xtmp[i] == 0.0 && ytmp[i] == 0.0) break;
  }

  return(shape_rtsq);
}

int 
ll_from_str (char *cp, double *lon, double *lat)
{
	/* Fixed-width signed integer coordinates are in microdegrees. */
    *lon = mscale(my_atoi(cp, REC1_X_LEN));
    *lat = mscale(my_atoi(cp + REC1_X_LEN, REC1_Y_LEN));

  return 0;
}

int 
my_atoi (char *cp, int n)
{
char s[20];

  strncpy(s,cp,n);     /* get the n chars of string */
  *(s+n) = '\0';       /* add null */
  return ( (int) strtol(s, (char **)NULL, 10) ); /* convert */
}

/* General routine to get tiger records.  Should work whether they
   contain <LF> or <CR> or neither or both.
   Returns: EOF for end of file; 0 for bad record_type requested;
            actual record length including possible <LF> and <CR>.
*/

int 
get_tiger_record (FILE *fp, int type, char *buffer)
{
    static const int record_size[] = {0,228,208,111,58,52,76,74,36,98,52,44,46};
    static const char record_type[] = "\00012345678AIPR";
    const char *kind = strchr(record_type + 1, type);
    if (kind == nullptr || type == 0)
        return 0;
    const int size = record_size[kind - record_type];

    /* Skip optional line endings. The binary mode preserves record offsets. */
    int first;
    do {
        first = getc(fp);
    } while (first == '\r' || first == '\n');
    if (first == EOF || first == 0x1a)
        return EOF;
    if (first != type)
        G_fatal_error("Expected TIGER Type %c record", type);
    buffer[0] = static_cast<char>(first);
    if (fread(buffer + 1, 1, size - 1, fp) != static_cast<size_t>(size - 1))
        G_fatal_error("Truncated TIGER Type %c record", type);
    buffer[size] = '\0';
    return size;
} /* end of get_tiger_record() */

int type2_number (FILE *t2)
{
long n;
  fseek(t2,0L,2);
  n = ftell(t2);
  rewind(t2);
  return ((int) (n/208));
}

int check_wanted (int rec, FILE *fp)
{
static int max;
static int tlid_first = 1;
static int *r_list;

int *r,val;
char buff[302];

if (tlid_first){
  tlid_first = 0;
  max=0; /* count lines */
  while (fgets(buff,300,fp)!=NULL)
    if(1 == (sscanf(buff,"%d",&val)) )
       max++;
  rewind(fp);
  if( ((r_list = (int *) calloc(max+2,sizeof(int)))!=NULL) ) {
    r = r_list;
    while (fgets(buff,300,fp)!=NULL) 
      if (1 == (sscanf(buff,"%d",r)) )
        r++;
    *r = 0;
  }
  else max = 0; /* can't use memory list */
} /* end of first time */

if (max) {
  for (r=r_list; *r != 0; r++)
    if (*r == rec) return 1;
}
else {
  rewind(fp);
    while (fgets(buff,300,fp)!=NULL)
      if (1 == (sscanf(buff,"%d",&val)) )
        if (val == rec) return 1;
}
return 0;
}
