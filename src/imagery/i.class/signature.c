#include <string.h>
#include <unistd.h>
#include <math.h>
#include <stdio.h>
#include <signal.h>
#include "globals.h"
#include "local_proto.h"
#ifdef __cplusplus
#include "statistics.h"
#endif


#define SN  Sigs.nsigs
#define SIG Sigs.sig[SN-1]

#define MEAN(b)		(Band_sum[b]/np)
#define STD_DEV(b)	((float) sqrt ((double) VAR(b,b) / np))
#define VAR(b1,b2)	(Band_product[b1][b2] - Band_sum[b1]*Band_sum[b2]/np)

static int *Range_max, *Range_min;
static int dont_save(void);
static int yes_save(void);
static int done(void);


static int use = 1;
int first_display;
extern int Display_color;
extern char *Display_color_name;
extern float Nstd;
#define INP_STD 1
#define INP_COLOR 2
#define DISPLAY 3
#define DONE 4

int
show_signature (int nbands, double default_nstd)
{
  if (Range_min == nullptr)
    {
      Range_min = static_cast<int *>(G_calloc(nbands, sizeof(int)));
      Range_max = static_cast<int *>(G_calloc(nbands, sizeof(int)));
    }
  int b;
  int input_std();
  int display_signature();
  int input_color();
  int done();
  int selection = 0;
  char std_str[50], color_str[50];
  float dist, mean;

  static Objects objects[] =
    {
      INFO("Signature Menu:",&use),
      MENU("",input_std,&use),
      MENU("",input_color, &use),
      MENU(" Display matches ",display_signature, &use),
      MENU(" Done ", done,&use),
      {0}
    };
  objects[1].label = std_str;
  objects[2].label = color_str;

  Menu_msg("Drawing histograms...");
  histograms(nbands, Band_sum, Band_product, Band_histo, np,
	     Band_min, Band_max, Nstd, BEFORE_STD);
  Nstd = 1.5;
  for (b = 0; b < nbands; b++) {
    dist = Nstd * STD_DEV(b);
    mean = MEAN(b) ;
    Range_min[b] = mean - dist + 0.5;
    Range_max[b] = mean + dist + 0.5;
  }
  first_display = 1;

  while (selection != DONE) {
    sprintf(std_str," Set std dev's (%5.2f) ",Nstd);
    sprintf(color_str," Set color (%s) ", Display_color_name);
    selection = Input_pointer (objects);
    switch (selection) {
    case INP_STD: /* Input Number of Std. Deviations */
      /* set min/max for each band - Nstd standard deviations from mean
         not exceed actual min and max */
      for (b = 0; b < nbands; b++) {
	dist = Nstd * STD_DEV(b);
	mean = MEAN(b) ;
	Range_min[b] = mean - dist + 0.5;
	Range_max[b] = mean + dist + 0.5;
      }
      Menu_msg("Drawing histograms...");
      histograms(nbands, Band_sum, Band_product, Band_histo, np,
		 Range_min, Range_max, Nstd, AFTER_STD);

      /* remove the mask file, if it exists */
      first_display = 1;
      remove_mask();
      break;
    case INP_COLOR: /* Input Color for Display */
      break;
    case DISPLAY: /* Display the matching cells */
      first_display = 0;
      break;
    case DONE: /* done here, go back to command menu */
      Menu_msg("");
      break;
    default:
      G_warning("Unknown Menu selection in show_signature().");
    }

  }

  /* remove the created mask file */
  remove_mask();

  return 0;
}

static int done (void)
{
  return (DONE);
}

/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
int display_signature (void)
{
  int fd;
  CELL *buffer;
  struct Cell_head cellhd;
  register int n;
  register int col;
  register int nbands;
  int row, nrows, ncols;
  struct Colors mask_colors;

  if (first_display) {
    Menu_msg("Finding cells that match the signature...");

    nbands = Refer.nfiles;

    /* build new mask based on current signature and Nstd */
    G_set_window(&VIEW_MAP1->cell.head);
    open_band_files();

    if ((fd=G_open_cell_new(MASK))<0)
      G_fatal_error("Unable to open the cell map MASK.");
    if ((buffer=G_allocate_cell_buf()) == NULL)
      G_fatal_error("Unable to allocate the cell buffer in display_signature()");
    nrows = G_window_rows();
    ncols = G_window_cols();

    for (row=0; row<nrows; row++) {
      readbands(nbands, row);
      for (col=0; col<ncols; col++) {
	buffer[col] = (CELL) 0;
	for(n=0; n<nbands; n++) {
	  if (Bandbuf[n][col]<Range_min[n] || Bandbuf[n][col]>Range_max[n])
	    goto past; /* if not in range jump out past the assignment */
	}
	buffer[col] = (CELL) 1;
      past: ;
      }
      G_put_raster_row(fd, buffer, CELL_TYPE);
    }

    G_close_cell(fd);
    close_band_files();
  } /* end of if first_display */

  /* generate and write the color table for the mask */
  G_init_colors(&mask_colors);
  G_set_color((CELL) 1, Color_table[Display_color].red,
	      Color_table[Display_color].grn,
	      Color_table[Display_color].blue, &mask_colors);
  G_write_colors(MASK, G_mapset(), &mask_colors);

  /* display new mask */
  if(G_get_cellhd(MASK, G_mapset(), &cellhd)!=0)
    G_fatal_error("Did not find input cell map MASK");
  G_adjust_window_to_box(&cellhd, &VIEW_MASK1->cell.head, VIEW_MASK1->nrows,
			 VIEW_MASK1->ncols);
  draw_cell(VIEW_MASK1,OVER_LAY);

  return(DISPLAY);
}


/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
/* routine to save the signature into the signature structure */
static int use2 = 1;

int save_signature (void)
{
    int yes_save();
    int dont_save();

    static Objects objects[] =
    {
      INFO("Do you want to save this Signature?",&use2),
      MENU(" Yes ",yes_save,&use2),
      MENU(" No ",dont_save, &use2),
      {0}
    };

    Input_pointer (objects);
    Menu_msg ("");

    return 0;
}

static int yes_save (void)
{
  char tempstr[100];

  /* get a new signature */
  I_new_signature(&Sigs);

  /* get signature name */
  tempstr[0] = '\0';
  Menu_msg("Input signature description on keyboard...");
  Curses_prompt_gets("Signature Description? ", tempstr);
  strcpy(SIG.desc, tempstr);
  use_mouse_msg();

  /* save the signature in a Sig structure */
  assign_signature(SIG, Sigs.nbands);
  Menu_msg("");

  return (1);
}


static int dont_save (void)
{
  return (1);
}


/**********************************************************************/
/************************** ###### ************************************/
/**********************************************************************/
/* routine to write out the signature structure */
int write_signatures (void)
{
  Menu_msg("Saving Signature File...");
  I_write_signatures(Outsigfile_fd, &Sigs);
  fclose(Outsigfile_fd);
  sleep(1);
  Menu_msg("Done.");

  return 0;
}
