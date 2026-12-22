#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

#include <string>

namespace pico
{

struct Name
{
    std::string value;
};

constexpr auto describe(reflect::TypeTag<Name>)
{
    return reflect::type<Name>("Name", {.category = component_categories::CORE},
                               reflect::field<&Name::value>("value", {.display_name = "Name"}));
}

}
