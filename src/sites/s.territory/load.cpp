/* Adapted from SG3d
*/
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <vector>
#include <utility>
#include "gis.h"
#include "site.h"
#include "local_proto.h"

#define SITE_BLOCK 512


/*
 ************************************************************
 * loads & caches sites with optional string compression
 * If wind != NULL, will only select those in wind region
 ************************************************************
*/
Site ** gu_load_cached_sites (
    FILE *sfd,
    int comp_str,   /* flag to compress string attributes */
    int ignore_str,   /* flag to ignore (don't cache) string attributes */
    int quiet,
    struct Cell_head *wind,
    int *nsites
)
{
    int dimensions = 0, strings = 0, numbers = 0;
    RASTER_MAP_TYPE category = -1;
    *nsites = 0;
    if (G_site_describe(sfd, &dimensions, &category, &strings, &numbers) != 0)
        return nullptr;
    if (!quiet)
        fprintf(stderr, "NDIM=%d, RTYPE=%d, NSTR=%d, NDEC=%d\n",
                dimensions, category, strings, numbers);

    using CachedSite = std::unique_ptr<Site, decltype(&G_site_free_struct)>;
    CachedSite input(G_site_new_struct(category, dimensions, strings, numbers),
                     G_site_free_struct);
    std::vector<CachedSite> cached;
    if (!input)
        return nullptr;

    int ignored = 0;
    int status = 0;
    while ((status = G_site_get(sfd, input.get())) == 0)
    {
        if (wind && !G_site_in_region(input.get(), wind))
        {
            ++ignored;
            continue;
        }
        if (strings && (comp_str || ignore_str))
            compress_cached_site(input.get(), ignore_str);
        cached.push_back(std::move(input));
        input.reset(G_site_new_struct(category, dimensions, strings, numbers));
        if (!input)
            return nullptr;
    }
    if (status != EOF || ferror(sfd))
        return nullptr;

    if (cached.empty())
        return nullptr;
    Site **output = static_cast<Site **>(G_malloc(cached.size() * sizeof(Site *)));
    std::size_t memory = 0;
    for (std::size_t index = 0; index < cached.size(); ++index)
    {
        memory += site_mem(cached[index].get(), ignore_str);
        output[index] = cached[index].release();
    }
    *nsites = static_cast<int>(cached.size());
    if (!quiet)
        fprintf(stderr, "Total sites cached: %d\nMinimum sites memory used: %.3f Kb\n"
                        "Total sites ignored: %d\n", *nsites, memory / 1000., ignored);
    return output;
}


int site_mem (Site *s, int nostrings)
{
int i, tot;

    tot = sizeof(Site);
    tot += s->dim_alloc * sizeof(double);
    tot += s->dbl_alloc * sizeof(double);
    tot += s->str_alloc * sizeof(char *);

    if(nostrings) return (tot);

    for (i=0; i<s->str_alloc; i++){
	tot += strlen(s->str_att[i]);
	tot++;
    }
    return(tot);

}

int compress_cached_site (Site *s, int zerostrings)
{
char *tofree;
int i;

    for (i=0; i<s->str_alloc; i++){
	tofree=s->str_att[i];
	if(zerostrings)
	    s->str_att[i]=NULL;
	else
	    s->str_att[i]=G_store(tofree);
	free(tofree);
    }

    return 0;
}

int gu_free_cached_sites (Site **tofree, int nsites)
{

    while (nsites > 0){
	G_site_free_struct (tofree[--nsites]);
    }
    free(tofree);

    return 0;
}
