/***************************************************************************
 * $Id$
 *
 * MODULE: 	v.in.atlas (of NRCS?)
 * AUTHOR(S):	R. L. Glenn ?, unknown GRASS author
 * PURPOSE: 	Single program that converts ATLAS ASCII files to
 *              GRASS vector files.
 *              Creates a logfile in the working directory.
 *
 * COPYRIGHT:  	(C) 2000 by the GRASS Development Team
 *
 *   	    	This program is free software under the GPL (>=v2)
 *   	    	Read the file COPYING that comes with GRASS for details.
 ****************************************************************************
 * $Log$
 * Revision 1.4  2000-11-28 13:07:29  andreas
 * added module descr.
 *
 * Revision 1.3  2000/11/06 19:42:22  andreas
 * changed sequence of call to G_parser and opening log file
 *
 */

/* vinatnrcs.c */

#include "atlas.h"
#include <filesystem>
#include <memory>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gis.h"

namespace fs = std::filesystem;

struct ScratchFiles {
    std::string prepared, deduplicated, temporary;

    ~ScratchFiles()
    {
        std::error_code error;
        fs::remove(prepared, error);
        fs::remove(deduplicated, error);
        fs::remove(temporary, error);
    }
};

static std::string temporary_path()
{
    const std::unique_ptr<char, decltype(&G_free)> name(G_tempfile(), G_free);
    return name.get();
}

int main(int argc, char *argv[])
{
	struct Option *input, *type, *globe;
	struct Flag *flag;
	struct GModule *module;

	G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Import ATLAS GIS vector files into GRASS binary vector files. ";

	input = G_define_option();
	input->key = "input";
	input->description = "Atlas filename, no extension";
	input->type = TYPE_STRING;
	input->required = YES;

	type = G_define_option();
	type->key = "type";
	type->description = "Type: a=Area, l=Line, p=Point";
	type->type = TYPE_STRING;
	type->required = NO;
	type->answer = "A";
	type->options = "A,a,L,l,P,p";

	flag = G_define_flag();
	flag->key = 'd';
	flag->description = "Do areas or lines adjoin creating duplicate arcs";

	if (G_parser(argc,argv))
		exit(-1);

    const std::string source = std::string(input->answer) + ".bna";
    std::string map_name = fs::path(input->answer).filename().string();
    if (G_legal_filename(map_name.data()) < 0)
        return EXIT_FAILURE;
    if (G_find_file2("dig", map_name.data(), G_mapset()))
        G_fatal_error("Vector map <%s> already exists", map_name.c_str());

    const char kind = type->answer[0];
    const bool area = kind == 'A' || kind == 'a';
    const bool points = kind == 'P' || kind == 'p';
    ScratchFiles scratch{temporary_path(), temporary_path(), temporary_path()};

    std::string prepared = source;
    if (area) {
        if (isle(source.c_str(), scratch.prepared.c_str()) != 0)
            return EXIT_FAILURE;
        prepared = scratch.prepared;
    }
    else if (flag->answer && !points) {
        /* The duplicate-arc pass alternates between two scratch inputs. */
        std::error_code error;
        if (!fs::copy_file(source, scratch.prepared, error)) {
            G_warning("Could not copy ATLAS input <%s>: %s", source.c_str(),
                      error.message().c_str());
            return EXIT_FAILURE;
        }
        prepared = scratch.prepared;
    }

    if (Vimport1(prepared.c_str(), map_name.data()) != 0)
        return EXIT_FAILURE;
    if (flag->answer && !points) {
        if (grfix(prepared.c_str(), scratch.deduplicated.c_str(),
                  scratch.temporary.c_str()) != 0)
            return EXIT_FAILURE;
        prepared = scratch.deduplicated;
    }

    return Vimport2(prepared.c_str(), map_name.data()) == 0
        ? EXIT_SUCCESS : EXIT_FAILURE;
}
