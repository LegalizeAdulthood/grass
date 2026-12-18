/*
 * This is basically tkAppInit.c from the tk4.0 distribution except
 * that we define Tcl_AppInit in tkAppInit.c.
 */

#include <tk.h>

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "gis.h"

/*
 * The following variable is a special hack that is needed in order for
 * Sun shared libraries to be used for Tcl.
 */

/* Current Tcl releases do not need the matherr link workaround. */


int NVIZ_AppInit(Tcl_Interp *interp);


/*
 *----------------------------------------------------------------------
 *
 * main --
 *
 *	This is the main program for the application.
 *
 * Results:
 *	None: Tk_Main never returns here, so this procedure never
 *	returns either.
 *
 * Side effects:
 *	Whatever the application does.
 *
 *----------------------------------------------------------------------
 */

int main(int argc,		/* Number of command-line arguments. */
	 char **argv		/* Values of command-line arguments. */
    )
{
    const std::filesystem::path runtime = std::filesystem::path(G_gisbase()) / "etc/nviz2.2";
    std::filesystem::path script = runtime / "scripts/nviz2.2_script";
    int first = 1;
    if (argc >= 3 && std::string(argv[1]) == "-f") {
        script = argv[2];
        first = 3;
    }
    if (!std::filesystem::is_regular_file(script))
        G_fatal_error("Cannot locate the NVIZ startup script <%s>", script.string().c_str());

    std::vector<std::string> arguments{argv[0], "-f", script.string()};
    for (int index = first; index < argc; ++index)
        arguments.emplace_back(argv[index]);
    std::vector<char *> tk_args;
    for (std::string &argument : arguments)
        tk_args.push_back(argument.data());
    tk_args.push_back(nullptr);
    Tk_Main(static_cast<int>(arguments.size()), tk_args.data(), NVIZ_AppInit);
    return 0;			/* Needed only to prevent compiler warning. */
}
