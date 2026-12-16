#include <gks/gks.h>
#include <gks/gkserror.h>

#include <cstdio>

#if !defined(GKS_WIN32) || !defined(GESC_WIN32_INQUIRE_WINDOW)
#error The installed package is missing the Win32 workstation API
#endif

int main()
{
    if (gopengks(stderr, 0) != GERROR_NONE)
        return 1;

    Gwscat category{};
    const Gint inquiry = ginqwscategory(GWSTYPE_WIN32, &category);
    const Gint closed = gclosegks();
    if (inquiry != GERROR_NONE || category != GOUTIN || closed != GERROR_NONE)
    {
        std::fprintf(stderr, "Win32 workstation inquiry returned %d, category %d\n",
                     inquiry, static_cast<int>(category));
        return 1;
    }
    return 0;
}
