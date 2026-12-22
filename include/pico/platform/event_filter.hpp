#pragma once

#include <pico/events/event.hpp>

union SDL_Event;

namespace pico::detail
{

class EventFilter
{
public:
    virtual ~EventFilter() = default;

    virtual void observe(const SDL_Event& event) = 0;
    [[nodiscard]] virtual bool captures(const Event& event) const = 0;
};

}
