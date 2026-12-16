#include        <stdio.h>
#include        <cstdlib>
#include        <filesystem>
#include        <string>
#include        <vector>
#include        "run_command.h"
#include        "gis.h"

/*
v.in.dlg:

usage v.in.dlg -bl in=input file out=outfile

             -b   "     "   = binary dlg (default is ascii dlg)
	     -l  force lines instead of areas (areas is default)
*/
/**  data directories   **/
#define         B_DIG           "dig"
#define         A_DIG           "dig_ascii"
#define         B_DLG           "bdlg"
#define         A_DLG           "dlg"
#define         ATT             "dig_att"
#define         PLUS            "dig_plus"

static int run_helper(const char *name, std::vector<std::string> arguments)
{
    const std::filesystem::path path = std::filesystem::path(G_gisbase()) /
        "etc" / (std::string(name) + GRASS_EXECUTABLE_SUFFIX);
    const std::string program = path.string();
    arguments.insert(arguments.begin(), program);
    const int status = run_command(program, arguments);
    return status < 0 ? 1 : status;
}

int main(int argc, char *argv[])
{
    const char *program = argv[0];
    struct GModule *module;
    struct Option *old, *output;
    /*struct Flag *a_flag;*/
    struct Flag *b_flag, *l_flag;

    G_gisinit (argv[0]);
    setbuf (stdout, NULL);

	module = G_define_module();
	module->description =
		"Converts an ASCII or binary USGS DLG-3 "
		"(bdlg) file to a binary GRASS vector (dig) file.";

    /*
    a_flag = G_define_flag();
    a_flag->key             = 'a';
    a_flag->description     = "convert Ascii DLG file to Vector file (default)";
    */

    b_flag = G_define_flag();
    b_flag->key             = 'b';
    b_flag->description     = "Input is Binary DLG file (default is Ascii)";

    l_flag = G_define_flag();
    l_flag->key             = 'l';
    l_flag->description     = "Give precedence to Line information (default is Area)";


    old = G_define_option();
    old->key			= "input";
    old->type			= TYPE_STRING;
    old->required		= YES;
    old->multiple		= NO;
    /*
    old->gisprompt		= "old,dlg,dlg";
    */
    old->description		= "dlg input file";

    output = G_define_option();
    output->key			= "output";
    output->type			= TYPE_STRING;
    output->required		= YES;
    output->multiple		= NO;
    output->gisprompt		= "new,dig,vector";
    output->description		= "vector output file";

    if (G_parser (argc, argv))
	exit (-1);

    if (!*old->answer || !*output->answer)
    {
        fprintf(stderr, "%s: Command line error: missing input or output name.\n", program);
        G_usage();
        return EXIT_FAILURE;
    }
    if (G_legal_filename(output->answer) < 0)
        return EXIT_FAILURE;

    /* If there is no -b flag, convert the ASCII DLG to binary first. */
    char *const current_mapset = G_mapset();
    char name[4096];
    char mapset_name[4096];
    char ascii_dlg[4096];
    char binary_dlg[4096];
    char attfile[4096];
    char *input_name = old->answer;
    if (G_name_is_fully_qualified(input_name, name, mapset_name))
        input_name = name;

    if (b_flag->answer)
    {
        /* Locate an existing binary DLG. */
        char *mapset = G_find_file2(B_DLG, old->answer, "");
        if (!mapset)
            G_fatal_error("Binary DLG file <%s> not found.", old->answer);
        G_file_name(binary_dlg, B_DLG, input_name, mapset);
    }
    else
    {
        char *mapset = G_find_file2(A_DLG, old->answer, "");
        if (!mapset)
            G_fatal_error("Ascii DLG file <%s> not found.", old->answer);
        G_file_name(ascii_dlg, A_DLG, input_name, mapset);

        /* The newly created binary DLG belongs to the current mapset. */
        G_make_mapset_element(B_DLG);
        G_file_name(binary_dlg, B_DLG, input_name, current_mapset);

        /* Execute the a.b.dlg program. */
        const int status = run_helper("v.a.b.dlg", {ascii_dlg, binary_dlg});
        if (status != 0)
        {
            fprintf(stderr, "ERROR(%s): Could not convert ASCII DLG file '%s' to '%s'\n",
                    program, ascii_dlg, binary_dlg);
            return status;
        }
    }

    /* Convert the binary DLG to digit format and write its attributes. */
    G_make_mapset_element(B_DIG);
    G_make_mapset_element(ATT);
    G_file_name(attfile, ATT, output->answer, current_mapset);

    std::vector<std::string> arguments{binary_dlg, output->answer, attfile};
    /* Unlabeled area boundaries are areas unless the caller selects lines. */
    if (l_flag->answer)
        arguments.emplace_back("line");

    const int status = run_helper("v.dlg.to.digit", arguments);
    if (status != 0)
        fprintf(stderr, "ERROR(%s): Could not import binary DLG file '%s' as '%s'\n",
                program, binary_dlg, output->answer);
    return status;
}

#ifdef FOO
xx/**************************  phase:   a.b.dlg  **************************/
xx
xx	if (level == 1 )
xx	{
xx		ask_for_name( file1, " DLG FILENAME ", name, A_DLG, "ascii dlg") ;
xx		force_areas = ask_force() ;
xx		snap = ask_snap()  ;
xx		show_phase( &phase, "Convert ascii dlg file to binary dlg file.\n") ;
xx		run_a_b_dlg( command, name, file1, file2) ;
xx	}
xx
xx
xx/**************************  phase:  dlg.to.digit  **************************/
xx/*  file2 - binary dlg,   file1 - binary digit,   file3 - att file    */
xx
xx	if (level < 3 )
xx	{
xx
xx		/*  starting with binary dlg file  */
xx		if (level == 2 )
xx		{
xx			ask_for_name( file2, " DLG FILENAME ", name, B_DLG, "binary dlg") ;
xx			force_areas = ask_force() ;
xx			snap = ask_snap()  ;
xx		}
xx
xx		show_phase( &phase, "Convert binary dlg file to binary digit file.\n") ;
xx		run_dlg_to_digit( command, name, file2, file1, file3, force_areas) ;
xx	}
xx
xx
#endif /*FOO*/
