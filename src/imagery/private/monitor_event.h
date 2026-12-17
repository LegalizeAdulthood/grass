#ifndef GRASS_IMAGERY_MONITOR_EVENT_H
#define GRASS_IMAGERY_MONITOR_EVENT_H

#include <type_traits>

template <auto Handler>
int monitor_event(int x, int y, int button)
{
    if constexpr (std::is_invocable_r_v<int, decltype(Handler), int, int, int>)
        return Handler(x, y, button);
    else if constexpr (std::is_invocable_r_v<int, decltype(Handler), int, int>)
        return Handler(x, y);
    else
        return Handler();
}

#endif
