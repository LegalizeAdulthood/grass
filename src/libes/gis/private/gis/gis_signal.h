#ifndef GRASS_GIS_SIGNAL_H
#define GRASS_GIS_SIGNAL_H

#include <config.h>
#include <csignal>

class GisIgnoredSignal
{
public:
    explicit GisIgnoredSignal(int signum) : number(signum)
    {
#ifdef HAVE_SIGACTION
        struct sigaction ignored = {};
        ignored.sa_handler = SIG_IGN;
        sigemptyset(&ignored.sa_mask);
        saved = sigaction(number, &ignored, &previous) == 0;
#else
        previous = std::signal(number, SIG_IGN);
#endif
    }

    ~GisIgnoredSignal()
    {
#ifdef HAVE_SIGACTION
        if (saved)
            sigaction(number, &previous, nullptr);
#else
        if (previous != SIG_ERR)
            std::signal(number, previous);
#endif
    }

    GisIgnoredSignal(const GisIgnoredSignal &) = delete;
    GisIgnoredSignal &operator=(const GisIgnoredSignal &) = delete;

private:
    int number;
#ifdef HAVE_SIGACTION
    struct sigaction previous = {};
    bool saved = false;
#else
    void (*previous)(int signum) = SIG_ERR;
#endif
};

#endif
