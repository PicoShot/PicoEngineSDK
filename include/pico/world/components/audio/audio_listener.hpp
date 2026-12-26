#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct AudioListener
{
    bool enabled = true;
};

constexpr auto describe(reflect::TypeTag<AudioListener>)
{
    return reflect::type<AudioListener>("AudioListener",
                                        {.display_name = "Audio Listener", .category = component_categories::AUDIO},
                                        reflect::field<&AudioListener::enabled>("enabled"));
}

}
