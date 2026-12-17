#ifndef GRASS_SMAP_REGION_H
#define GRASS_SMAP_REGION_H

struct Region
{
    int xmin,xmax;
    int ymin,ymax;
    struct Free
    {
        int left;
	int right;
        int top;
        int bottom;
    } free;
};

/* decimate.cpp */
void make_pyramid(LIKELIHOOD ****pyramid, Region *region, int classes,
                  double *alpha, int depth);
char ***get_pyramid(int width, int height, unsigned int size);
void free_pyramid(char *pyramid, int width, int height);
char ****get_cubic_pyramid(int width, int height, int classes, unsigned int size);
void free_cubic_pyramid(char *pyramid, int width, int height);
int levels(int width, int height);
/* interp.cpp */
void seq_MAP(unsigned char ***segmentation, Region *region, LIKELIHOOD ****pyramid,
             int classes, double *alpha, int verbose);
void MLE(unsigned char **classes, LIKELIHOOD ***likelihood, Region *region, int class_count);
/* reg_util.cpp */
int levels_reg(Region *region);
void dec_reg(Region *region);
void copy_reg(Region *source, Region *destination);
void reg_to_wdht(Region *region, int *width, int *height);
/* read_block.cpp */
int read_block(CELL ***samples, Region *region, struct files *input,
               unsigned char *present, int width);
/* segment.cpp */
#ifdef GRASS_IMAGERY_H
/* model.cpp */
void extract_init(struct SigSet *signatures);
void extract(CELL ***samples, Region *region, LIKELIHOOD ***likelihood, struct SigSet *signatures);
#endif

#endif
