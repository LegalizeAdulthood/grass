#include "gis.h"
/**********************************************************************
 *
 *   char *
 *   G_program_name()
 *
 *   returns the current program name
 *
 **********************************************************************
 *
 *   G_set_program_name(name)
 *        char *name 
 *
 *   program name set to name (name will be returned by G_program_name
 *
 **********************************************************************/
#include <filesystem>
#include <string>
static char unknown[] = "?";
static char *name = unknown;


/*!
 * \brief return module name
 *
 * Routine returns the name
 * of the module as set by the call to <i>G_gisinit.</i>
 *
 *  \param ~
 *  \return char * 
 */

char *G_program_name(void)
{
    return name;
}

int G_set_program_name(const char *s)
{
    const std::string filename = std::filesystem::path(s).filename().string();
    name = G_store(filename.c_str());

    return 0;
}
