#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

namespace pico
{

struct Remembered
{
    bool transform = true;
};

constexpr auto describe(reflect::TypeTag<Remembered>)
{
    return reflect::type<Remembered>("Remembered", {.category = component_categories::CORE},
                                     reflect::field<&Remembered::transform>("transform"));
}

}
