#pragma once

#include <pico/events/event.hpp>

union SDL_Event;

namespace pico::detail
{

class EventFilter
{
public:
    virtual ~EventFilter() = default;

    virtual void observe(const SDL_Event& event) { (void)event; }
    [[nodiscard]] virtual bool captures(const Event& event) = 0;
};

}
