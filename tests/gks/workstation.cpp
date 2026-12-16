#include <gks/gks.h>
#include <gks/gkserror.h>

#include <cstdio>

#ifdef GRASS_TEST_GKS_X11
#if !defined(GKS_X11) || !defined(GESC_X11_INQUIRE_HANDLES)
#error The installed package is missing the X11 workstation API
#endif
constexpr Gwstype workstation = GWSTYPE_X11;
#else
#if !defined(GKS_WIN32) || !defined(GESC_WIN32_INQUIRE_WINDOW)
#error The installed package is missing the Win32 workstation API
#endif
constexpr Gwstype workstation = GWSTYPE_WIN32;
#endif

int main()
{
    if (gopengks(stderr, 0) != GERROR_NONE)
        return 1;

    Gwscat category{};
    const Gint inquiry = ginqwscategory(workstation, &category);
    const Gint closed = gclosegks();
    if (inquiry != GERROR_NONE || category != GOUTIN || closed != GERROR_NONE)
    {
        std::fprintf(stderr, "GKS workstation inquiry returned %d, category %d\n",
                     inquiry, static_cast<int>(category));
        return 1;
    }
    return 0;
}
