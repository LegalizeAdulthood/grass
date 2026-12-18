#include <filesystem>
#include <string>
#include <vector>
#include "display.h"
#include "run_command.h"
#include "gis.h"
#include <stdlib.h>
#include "raster.h"
int main(int argc,char *argv[])
{
	struct GModule *module;
    struct Option *element, *prompt;
    struct Flag *quiet;
    char *tempfile;

    G_gisinit(argv[0]);

	module = G_define_module();
	module->description =
		"Prompts the user to select a GRASS data base file from among "
		"files displayed in a menu on the graphics monitor.";

    element = G_define_option();
    element->key = "element";
    element->key_desc = "name,description";
    element->type = TYPE_STRING;
    element->required = YES;
    element->multiple = YES;
    element->description = "Database element , one word description";

    prompt = G_define_option();
    prompt->key = "prompt";
    prompt->key_desc = "\"message\"";
    prompt->type = TYPE_STRING;
    prompt->description = "Short user prompt message";

/*
    quiet = G_define_flag();
    quiet->key = 'q';
    quiet->description = "quiet";
*/

    G_disable_interactive();
    if (G_parser(argc,argv))
	exit(1);

/* make sure we can do graphics */
    if (R_open_driver() != 0)
	    G_fatal_error ("No graphics device selected");
    R_close_driver();

    if (!element->answers || !element->answers[0] || !element->answers[1] || element->answers[2])
        G_fatal_error("Specify the database element and its description");

    tempfile = G_tempfile();
    remove(tempfile);
    const std::filesystem::path base(G_gisbase());
    const std::string find = grass_command_path(G_gisbase(), "i.find");
    const int found = run_command(find, {find, G_location(), G_mapset(), element->answers[0], tempfile});
    if (found != 0)
        G_fatal_error("Cannot list files in <%s>", element->answers[0]);

    if (std::filesystem::is_regular_file(tempfile)) {
        const std::string ask = (base / "etc" / "i.ask").string();
        std::vector<std::string> args{ask, tempfile};
        if (prompt->answer)
            args.emplace_back(prompt->answer);
        const int status = run_command(ask, args);
        remove(tempfile);
        G_free(tempfile);
        return status;
    }

    G_free(tempfile);
    if (R_open_driver() != 0)
        G_fatal_error("No graphics device selected");
    std::string message = "** no " + std::string(element->answers[1]) + " files found **";
    char continue_text[] = "Click here to CONTINUE";
    char *choices[] = {message.data(), continue_text, nullptr};
    D_popup(D_translate_color("black"), D_translate_color("red"),
            D_translate_color("white"), 100, 0, 3, choices);
    R_close_driver();
    return 0;
}
