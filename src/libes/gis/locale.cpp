#include "glocale.h"

#if defined(USE_NLS) && USE_NLS
#include <clocale>
#include <cstdlib>
#include <filesystem>
#include <mutex>

#include <libintl.h>
#endif

char *G_gettext(const char *package, const char *msgid)
{
#if defined(USE_NLS) && USE_NLS
    const char *base = std::getenv("GISBASE");
    if (base && *base) {
        static std::once_flag initialize;
        std::call_once(initialize, [] {
            std::setlocale(LC_CTYPE, "");
#ifdef LC_MESSAGES
            std::setlocale(LC_MESSAGES, "");
#endif
        });

        const std::string directory = (std::filesystem::path(base) / "locale").string();
        if (bindtextdomain(package, directory.c_str()) &&
            bind_textdomain_codeset(package, "UTF-8"))
            return dgettext(package, msgid);
    }
#else
    (void) package;
#endif
    return const_cast<char *>(msgid);
}
