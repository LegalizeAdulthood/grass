#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>
#include <stdlib.h>
#include "gis.h"
#include "display.h"
#include "D.h"
#include <string.h>
#include "raster.h"
#include "font_faces.h"

int main( int argc , char **argv )
{
    struct GModule *module;
    struct Option *opt1;
	G_gisinit(argv[0]);

		module = G_define_module();
		module->description =
			"Selects the font in which text will be displayed "
			"on the user's graphics monitor.";

        /* find out what fonts we have */
        const std::filesystem::path directory = std::filesystem::path(G_gisbase()) / "fonts";
        std::error_code error;
        std::vector<std::string> names;
        const char *override_name = getenv("MONITOR_OVERRIDE");
        char *selected = override_name ? G_store(override_name) : G_getenv_optional("MONITOR");
        MON_CAP *profile = selected ? R_parse_monitorcap(MON_NAME, selected) : nullptr;
        if (profile && std::filesystem::path(profile->path).filename() == "GKS")
            for (const GrassGksFont &face : gks_font_faces)
                names.emplace_back(face.name);
        if (profile)
            G_free(profile->name);
        for (const std::filesystem::directory_entry &entry :
             std::filesystem::directory_iterator(directory, error)) {
            if (entry.is_regular_file())
                names.push_back(entry.path().filename().string());
        }
        if (names.empty())
            G_fatal_error("No fonts available under <%s>", directory.string().c_str());

        std::sort(names.begin(), names.end());
        names.erase(std::unique(names.begin(), names.end()), names.end());
        std::string fonts;
        for (const std::string &name : names) {
            if (!fonts.empty())
                fonts += ',';
            fonts += name;
        }

        opt1 = G_define_option() ;
        opt1->key        = "font" ;
        opt1->type       = TYPE_STRING ;
        opt1->required   = YES ;
        opt1->options    = fonts.data();
        opt1->answer     = "romans";
        opt1->description= "Choose new current font" ;

        /* Check command line */
        if (G_parser(argc, argv))
                exit(-1);

        /* load the font */
        if (R_open_driver() != 0)
		G_fatal_error ("No graphics device selected");
        R_font(opt1->answer) ;

        /* add this command to the list */
		D_add_to_list(G_recreate_command()) ;

        R_close_driver();

        exit(0);
}
