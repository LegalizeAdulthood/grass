#include "gis.h"
#include "local_proto.h"

char *
get_current_painter (void)
{
    char *PAINTER;

    PAINTER = G_getenv_optional("PSPAINTER");
    std::error_code error;
    if (PAINTER && !std::filesystem::is_regular_file(ps_devices(PAINTER), error))
    {
	G_unsetenv("PSPAINTER");
	PAINTER = NULL;
    }
    return PAINTER;
}
