#include <algorithm>
#include <limits>
#include <memory>
#include <vector>

#include "imagery.h"
#include "bouman.h"
#include "region.h"

static void init_reg(Region *region, int width, int height, int block_size);
static int increment_reg(Region *region, int width, int height, int block_size);

int segment(SigSet *signatures, parms *options, files *input)
{
    const int width = G_window_cols();
    const int height = G_window_rows();
    const int bands = signatures->nbands;
    const int classes = signatures->nclasses;
    if (classes < 1 || classes > 256 || bands < 1 || height < 1 || width < 1)
        G_fatal_error("Invalid dimensions or class count for imagery segmentation");

    /* Use power-of-two blocks that can form the likelihood pyramid. */
    const int requested = std::max(8, options->blocksize);
    int block_size = 8;
    while (block_size <= requested / 2 && block_size < std::max(width, height))
        block_size *= 2;

    const auto free_image = [](CELL ***value) {
        multifree(reinterpret_cast<char *>(value), 3);
    };
    const std::unique_ptr<CELL **, decltype(free_image)> image(
        reinterpret_cast<CELL ***>(multialloc(sizeof(CELL), 3, bands, block_size, block_size)),
        free_image);
    const auto free_likelihood = [block_size](LIKELIHOOD ****value) {
        free_cubic_pyramid(reinterpret_cast<char *>(value), block_size, block_size);
    };
    const std::unique_ptr<LIKELIHOOD ***, decltype(free_likelihood)> likelihood(
        reinterpret_cast<LIKELIHOOD ****>(get_cubic_pyramid(block_size, block_size,
                                                            classes, sizeof(LIKELIHOOD))),
        free_likelihood);
    const auto free_segmentation = [width, height](unsigned char ***value) {
        free_pyramid(reinterpret_cast<char *>(value), width, height);
    };
    const std::unique_ptr<unsigned char **, decltype(free_segmentation)> segmentation(
        reinterpret_cast<unsigned char ***>(get_pyramid(width, height, sizeof(unsigned char))),
        free_segmentation);
    if (static_cast<std::size_t>(height) > std::numeric_limits<std::size_t>::max() / width)
        G_fatal_error("Raster is too large to classify");
    std::vector<unsigned char> present(static_cast<std::size_t>(width) * height);
    std::vector<double> alpha(levels(block_size, block_size));

    /* Tile the input and likelihood buffers. Keep global segmentation
     * coordinates to carry the already classified neighbors across tiles. */
    const int verbose = options->quiet ? 0 : 1;
    Region tile{};
    init_reg(&tile, width, height, block_size);
    extract_init(signatures);
    do
    {
        if (verbose)
            fprintf(stderr, "Processing rows %d-%d (of %d), cols=%d-%d (of %d)\n",
                    tile.ymin + 1, tile.ymax, height, tile.xmin + 1, tile.xmax, width);
        read_block(image.get(), &tile, input, present.data(), width);
        extract(image.get(), &tile, likelihood.get()[0], signatures);
        if (options->ml)
            MLE(segmentation.get()[0], likelihood.get()[0], &tile, classes);
        else
        {
            std::fill(alpha.begin(), alpha.end(), 1.0);
            seq_MAP(segmentation.get(), &tile, likelihood.get(), classes, alpha.data(), verbose);
        }
    } while (increment_reg(&tile, width, height, block_size));

    return write_img(segmentation.get()[0], present.data(), width, height,
                     signatures, options, input);
}

static void init_reg (struct Region *region, int wd, int ht, int block_size)
{
   region->xmin = 0;
   region->ymin = 0;

   region->xmax = block_size;
   if(region->xmax>wd)
     region->xmax=wd;

   region->ymax = block_size;
   if(region->ymax>ht)
     region->ymax=ht;

   region->free.left = 1;
   region->free.top = 1;
   region->free.right = 1;
   region->free.bottom = 1;
}

static int increment_reg (struct Region *region, int wd, int ht, int block_size)
{

   /* shift one block to right */
   if(region->xmax<wd) {
     region->xmin = region->xmax;
     region->xmax = region->xmin + std::min(block_size, wd - region->xmin);
   }
   else {
     /* shift one block down */
     if(region->ymax<ht) {
       region->xmin = 0;
       region->xmax = region->xmin + block_size;
       if(region->xmax>wd) region->xmax = wd;

       region->ymin = region->ymax;
       region->ymax = region->ymax + block_size;
       if(region->ymax>ht) region->ymax = ht;
     }
     /* finished shifting */
     else {
       return(0);
     }
   }

   if(region->xmin == 0) region->free.left = 1;
   else region->free.left = 0;

   if(region->ymin == 0) region->free.top = 1;
   else region->free.top = 0;

   region->free.right = 1;
   region->free.bottom = 1;

   return(1);
}

#ifdef COMMENTED_OUT
int read_block (CELL ***img, int wd, int ht, int nbands, struct Region *region, char *infn)
{
     static first=1;
     static unsigned char ***img_buf;

     int b,i,j;
     int xstop,ystop;
     char *infn_num;

     /* allocate image buffer first time called */
     if(first) {
       img_buf = (unsigned char ***)multialloc(sizeof(unsigned char),3,nbands,ht,wd);

       /* allocate memory for name extension */
       infn_num = (char *)G_malloc((strlen(optarg)+10)*sizeof(char));

       /* read data */
       if(nbands==1) {
         read_img(img_buf[0],wd,ht,infn);
       }
       else {
         for(b=1; b<=nbands; b++) {
           sprintf(infn_num,"%s.%d",infn,b);
           read_img(img_buf[b-1],wd,ht,infn_num);
         }
       }
       first=0;
     }

     /* copy data from buffer */
     xstop = region->xmax; if(xstop>wd) xstop=wd;
     ystop = region->ymax; if(ystop>ht) ystop=ht;
     for(b=0; b<nbands; b++)
     for(i=region->ymin; i<ystop; i++)
     for(j=region->xmin; j<xstop; j++)
       img[b][i][j] = img_buf[b][i][j];

     return 0;
}
#endif
