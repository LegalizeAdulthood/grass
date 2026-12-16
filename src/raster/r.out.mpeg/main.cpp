
/* Written by Bill Brown, USACERL (brown@zorro.cecer.army.mil)
 * May, 1994
 *
 * This code is in the public domain. Specifically, we give to the public
 * domain all rights for future licensing of the source code, all resale
 * rights, and all publishing rights.
 *
 * We ask, but do not require, that the following message be included in
 * all derived works:
 *     "Portions developed at the US Army Construction Engineering
 *     Research Laboratories, Champaign, Illinois."
 *
 * USACERL GIVES NO WARRANTY, EXPRESSED OR IMPLIED,
 * FOR THE SOFTWARE AND/OR DOCUMENTATION PROVIDED, INCLUDING, WITHOUT
 * LIMITATION, WARRANTY OF MERCHANTABILITY AND WARRANTY OF FITNESS FOR A
 * PARTICULAR PURPOSE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <filesystem>
#include <limits>
#include <regex>
#include <string>
#include <vector>
#include "config.h"
#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#include "run_command.h"

#include "gis.h"

#include "rom_proto.h"

#define MAXIMAGES 400
#define DEF_MAX 500
#define DEF_MIN 200
#define MAXVIEWS    4
#define BORDER_W    2


int     nrows, ncols, numviews, quality, quiet=0;
char 	*vfiles[MAXVIEWS][MAXIMAGES];
static std::string outfile;
static std::filesystem::path encoder;

float 	vscale, scale;  /* resampling scale factors */
int 	irows, icols, vrows, vcols;
int 	frames;

static std::filesystem::path find_encoder()
{
    const char *path = getenv("PATH");
    if (!path)
        return {};
#ifdef HAVE_SPAWNVP
    constexpr char separator = ';';
    constexpr const char *suffix = ".exe";
#else
    constexpr char separator = ':';
    constexpr const char *suffix = "";
#endif
    const std::string search(path);
    for (const char *name : {"ppmtompeg", "mpeg_encode"}) {
        size_t start = 0;
        for (size_t end = search.find(separator); ;
             end = search.find(separator, start)) {
            std::string directory = search.substr(start, end - start);
            if (directory.size() >= 2 && directory.front() == '"' && directory.back() == '"')
                directory = directory.substr(1, directory.size() - 2);
            const std::filesystem::path candidate = std::filesystem::path(directory) /
                                                   (std::string(name) + suffix);
            std::error_code error;
            if (std::filesystem::is_regular_file(candidate, error)) {
#ifdef HAVE_UNISTD_H
                if (access(candidate.c_str(), X_OK) == 0)
#endif
                    return std::filesystem::absolute(candidate);
            }
            if (end == std::string::npos)
                break;
            start = end + 1;
        }
    }
    return {};
}

static int run_encoder(const char *parameters)
{
    const std::string program = encoder.string();
    std::vector<std::string> arguments{program};
    if (quiet)
        arguments.push_back("-realquiet");
    arguments.push_back(parameters);
    return run_command(program, arguments);
}

int main ( int  argc, char **argv)
{
/*    int	     	i, j, d; */
    int       	*sdimp, longdim, r_out;
/*    char 	dummy, *p; */

    G_gisinit (argv[0]);
    parse_command(argc, argv, vfiles, &numviews, &frames, &quality, &r_out);


    /* Find a working encoder. */
    encoder = find_encoder();
    if (encoder.empty())
        G_fatal_error("Neither ppmtompeg nor mpeg_encode is available on PATH");
/*    G_debug(1, "encoder = [%s]\n", encoder.string().c_str()); */

    vrows = G_window_rows();
    vcols = G_window_cols();
    nrows = vrows;
    ncols = vcols;

    /* short dimension */
    sdimp = nrows>ncols? &ncols: &nrows;

    /* these proportions should work fine for 1 or 4 views, but for
    2 views, want to double the narrow dim & for 3 views triple it */
    if(numviews == 2)
	*sdimp *= 2;
    else if(numviews == 3)
	*sdimp *= 3;

    longdim = nrows>ncols? nrows: ncols;

    scale = 1.0;

    { /* find animation image size */
    int max, min;
    char *p;

    max = DEF_MAX;
    min = DEF_MIN;

    if ((p = getenv("GMPEG_SIZE")) && atoi(p) > 0)
        max = min = atoi(p);

    if(longdim > max)      /* scale down */
	scale = (float)max/longdim;
    else if(longdim < min) /* scale up */
	scale = (float)min/longdim;
    }
    /* TODO: align image size to 16 pixel width & height */

    vscale = scale;
    if(numviews == 4)
	vscale = scale / 2.;

    nrows = std::max(1, static_cast<int>(nrows * scale));
    ncols = std::max(1, static_cast<int>(ncols * scale));
    /* now nrows & ncols are the size of the combined - views image */
    vrows = std::max(1, static_cast<int>(vrows * vscale));
    vcols = std::max(1, static_cast<int>(vcols * vscale));
    /* now vrows & vcols are the size for each sub-image */

    /* add to nrows & ncols for borders */
    /* irows, icols used for vert/horizontal determination in loop below */
    irows = nrows;
    icols = ncols;
    nrows += (1 + (nrows/vrows)) * BORDER_W;
    ncols += (1 + (ncols/vcols)) * BORDER_W;

    return numviews == 1 && r_out ? use_r_out() : load_files();

}

int load_files(void)
{
void    *voidc;
RASTER_MAP_TYPE rtype;
int i, rowoff, row, col, vxoff, vyoff, offset;
int 	cnt, ret, fd, size, tsiz, coff;
int	vnum;
int	y_rows, y_cols;
char    *pr, *pg, *pb;
unsigned char *tr, *tg, *tb, *tset;
/* int     R, G, B; */
char *mpfilename, *mapset;
char *yfiles[MAXIMAGES];
struct Colors colors;

    if (nrows <= 0 || ncols <= 0 || nrows > std::numeric_limits<int>::max() / ncols)
        G_fatal_error("Invalid MPEG frame dimensions");
    size = nrows * ncols;
    std::vector<char> red(size), green(size), blue(size);
    pr = red.data();
    pg = green.data();
    pb = blue.data();
    tsiz = G_window_cols();
    std::vector<unsigned char> red_row(tsiz), green_row(tsiz), blue_row(tsiz), defined(tsiz);
    tr = red_row.data();
    tg = green_row.data();
    tb = blue_row.data();
    tset = defined.data();

    for (cnt = 0; cnt < frames; cnt++)
    {

	for(i=0; i< size; i++)
	    pr[i] = pg[i] = pb[i] = 0;

	for(vnum = 0; vnum < numviews; vnum++){
	    if(icols == vcols){
		vxoff =  BORDER_W;
		vyoff = (irows == vrows)? BORDER_W :
			    BORDER_W + vnum*(BORDER_W+vrows);
	    }
	    else if (irows == vrows){
		vxoff = (icols == vcols)? BORDER_W :
			    BORDER_W + vnum*(BORDER_W+vcols);
		vyoff =  BORDER_W;
	    }
	    else{ /* 4 views */
		/* assumes we want :
		    view1	view2

		    view3	view4
		*/
		vxoff = vnum % 2 ? vcols + 2 * BORDER_W : BORDER_W;
		vyoff = vnum>1? vrows+2*BORDER_W: BORDER_W;
	    }

	    char *name = vfiles[vnum][cnt];
	    if(!quiet)
		fprintf (stderr, "\rReading file '%s'\n", name);
	    char any_mapset[] = "";
	    mapset = G_find_cell2(name, any_mapset);
	    if (!mapset)
		G_fatal_error("Raster <%s> not found", name);
	    fd = G_open_cell_old (name, mapset);
	    if (fd < 0)
		exit(1);

	    ret = G_read_colors(name, mapset, &colors);
	    if (ret < 0)
		exit(1);

            rtype = G_raster_map_type(name, mapset);
            if (rtype == CELL_TYPE)
                voidc = G_allocate_c_raster_buf();
            else if (rtype == FCELL_TYPE)
                voidc = G_allocate_f_raster_buf();
            else if (rtype == DCELL_TYPE)
                voidc = G_allocate_d_raster_buf();
            else
                exit(1);

	    for (row = 0; row < vrows; row++){
		if (G_get_raster_row (fd, voidc,
                                      std::min(G_window_rows() - 1, static_cast<int>(row / vscale)), rtype) < 0)
		    exit(1);
		rowoff = (vyoff+row)*ncols;
                G_lookup_raster_colors(voidc, tr, tg, tb,
				       tset, tsiz, &colors, rtype);
                for (col = 0; col < vcols; col++){
                    coff = std::min(tsiz - 1, static_cast<int>(col / vscale));
		    offset = rowoff + col + vxoff;
                    if(!tset[coff])
                        pr[offset] = pg[offset] = pb[offset] = (char) 255;
		    else{
			pr[offset] = (char) tr[coff];
			pg[offset] = (char) tg[coff];
			pb[offset] = (char) tb[coff];
		    }
                }
	    }

	    G_free_colors(&colors);
	    G_free(voidc);
	    G_close_cell(fd);
	}

	yfiles[cnt] = G_tempfile();

#ifdef USE_PPM
	write_ppm(pr, pg, pb, nrows, ncols, &y_rows, &y_cols, yfiles[cnt]);
#else
	write_ycc(pr, pg, pb, nrows, ncols, &y_rows, &y_cols, yfiles[cnt]);
#endif


    }

    mpfilename = G_tempfile();
    write_params(mpfilename, yfiles, outfile.c_str(), cnt, quality, y_rows, y_cols, false);
    const int status = run_encoder(mpfilename);
    clean_files(mpfilename, yfiles, cnt);
    if (status != 0)
        G_fatal_error("MPEG encoder failed");
    return 0;
}

int use_r_out(void)
{
    for (int frame = 0; frame < frames; ++frame) {
        const std::string name = vfiles[0][frame];
        if (name.find_first_of("\"'\r\n") != std::string::npos)
            G_fatal_error("Cannot quote raster name <%s> for encoder input", name.c_str());
#ifdef HAVE_SPAWNVP
        if (name.find_first_of("%!") != std::string::npos)
            G_fatal_error("Cannot quote raster name <%s> for encoder input", name.c_str());
#endif
    }
    char *parameters = G_tempfile();
    write_params(parameters, vfiles[0], outfile.c_str(), frames, quality, 0, 0, true);
    const int status = run_encoder(parameters);
    clean_files(parameters, nullptr, 0);
    if (status != 0)
        G_fatal_error("MPEG encoder failed");
    return 0;
}

/* ###################################################### */
static std::regex map_pattern(const std::string &wildcard)
{
    std::string pattern;
    for (size_t pos = 0; pos < wildcard.size(); ++pos) {
        const char ch = wildcard[pos];
        if (ch == '*')
            pattern += ".*";
        else if (ch == '?')
            pattern += '.';
        else if (ch == '[') {
            const size_t end = wildcard.find(']', pos + 1);
            if (end == std::string::npos)
                pattern += "\\[";
            else {
                std::string group = wildcard.substr(pos + 1, end - pos - 1);
                if (!group.empty() && group.front() == '!')
                    group.front() = '^';
                pattern += '[' + group + ']';
                pos = end;
            }
        }
        else {
            if (std::string("().^$+{}|\\").find(ch) != std::string::npos)
                pattern += '\\';
            pattern += ch;
        }
    }
    try {
        return std::regex(pattern);
    }
    catch (const std::regex_error &) {
        G_fatal_error("Invalid raster name pattern <%s>", wildcard.c_str());
    }
    return {};
}

static std::vector<std::string> matching_maps(const std::string &wildcard)
{
    const std::regex pattern = map_pattern(wildcard);
    std::vector<std::string> files;
    /* Build a sorted list of filenames for each mapset in the search path. */
    for (int index = 0; char *mapset = G_mapset_name(index); ++index) {
        if (strcmp(mapset, ".") == 0)
            mapset = G_mapset();
        const std::filesystem::path directory =
            std::filesystem::path(G_gisdbase()) / G_location() / mapset / "cell";
        std::error_code error;
        std::vector<std::string> matches;
        for (std::filesystem::directory_iterator entry(directory, error), end;
             !error && entry != end; entry.increment(error)) {
            const std::string name = entry->path().filename().string();
            if (!name.empty() && name[0] != '.' && std::regex_match(name, pattern))
                matches.push_back(name);
        }
        std::sort(matches.begin(), matches.end());
        files.insert(files.end(), matches.begin(), matches.end());
    }
    return files;
}

/********************************************************************/
void parse_command(int argc, char **argv, char *vfiles[4][400], int *numviews,
                   int *numframes, int *quality, int *convert)
{
	struct GModule *module;
    struct Option *viewopts[MAXVIEWS], *out, *qual;
    struct Flag *qt, *conv;
    char buf[BUFSIZ];
    int i;

	module = G_define_module();
	module->description =
		"Raster File Series to MPEG Conversion Program.";

    *numviews = *numframes = 0;
    for(i=0; i<MAXVIEWS; i++){
	viewopts[i] = G_define_option();
	sprintf(buf,"view%d", i+1);
	viewopts[i]->key		= G_store(buf);
	viewopts[i]->type 		= TYPE_STRING;
	viewopts[i]->required 		= (i? NO: YES);
	viewopts[i]->multiple 		= YES;
	viewopts[i]->gisprompt 		= "old,cell,Raster";;
	sprintf(buf,"Raster file(s) for View%d", i+1);
	viewopts[i]->description 	= G_store(buf);
    }

    out = G_define_option();
    out->key		= "output";
    out->type 		= TYPE_STRING;
    out->required 	= NO;
    out->multiple 	= NO;
    out->answer 	= G_store("gmovie.mpg");
    out->description 	= "Name for output file";

    qual = G_define_option();
    qual->key		= "qual";
    qual->type 		= TYPE_INTEGER;
    qual->required 	= NO;
    qual->multiple 	= NO;
    qual->answer 	= G_store("3");
    qual->options       = "1-5" ;
    qual->description 	=
	    "Quality factor (1 = highest quality, lowest compression)";

    qt = G_define_flag ();
    qt->key = 'q';
    qt->description = "Quiet - suppress progress report";

    conv = G_define_flag ();
    conv->key = 'c';
    conv->description = "Convert on the fly, use less disk space\n\t(requires r.out.ppm with stdout option)";

    if (G_parser (argc, argv))
	    exit (-1);

    *convert = 0;
    if(qt->answer) quiet = 1;
    if(conv->answer) *convert = 1;

    *quality = 3;
    if(qual->answer != NULL)
	sscanf(qual->answer,"%d", quality);
    if(*quality > 5 || *quality < 1)
	*quality = 3;

    outfile = out->answer;
    for (i = 0; i < MAXVIEWS; ++i) {
        if (!viewopts[i]->answers)
            continue;
        int count = 0;
        const int view = *numviews;
        for (int index = 0; viewopts[i]->answers[index]; ++index) {
            const std::string value = viewopts[i]->answers[index];
            const std::vector<std::string> matches = value.find_first_of("*?[") !=
                std::string::npos ? matching_maps(value) : std::vector<std::string>{value};
            if (matches.size() > static_cast<size_t>(MAXIMAGES - count))
                G_fatal_error("View %d has more than %d raster frames", i + 1, MAXIMAGES);
            for (const std::string &map : matches)
                vfiles[view][count++] = G_store(map.c_str());
        }
        if (!count)
            G_fatal_error("No raster frames matched view %d", i + 1);
        *numframes = !view ? count : std::min(*numframes, count);
        ++*numviews;
    }

}

/*********************************************************************/
/*********************************************************************/
