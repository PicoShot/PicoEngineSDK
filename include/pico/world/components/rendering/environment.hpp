#pragma once

#include <pico/graphics/light.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

#include <cstdint>

namespace pico
{

enum class SkyMode : std::uint8_t
{
    NONE = 0,
    PROCEDURAL = 1,
};

struct Environment
{
    bool enabled = true;
    SkyMode sky_mode = SkyMode::PROCEDURAL;
    SkySettings sky{
        .enabled = true,
    };
    AmbientLight ambient{};

    bool operator==(const Environment&) const = default;
};

constexpr auto describe(reflect::TypeTag<SkyMode>)
{
    return reflect::enumeration<SkyMode>("SkyMode", {{SkyMode::NONE, "None"}, {SkyMode::PROCEDURAL, "Procedural"}});
}

constexpr auto describe(reflect::TypeTag<Environment>)
{
    return reflect::type<Environment>(
        "Environment", {.display_name = "Environment", .category = component_categories::ENVIRONMENT},
        reflect::field<&Environment::enabled>("enabled"),
        reflect::field<&Environment::sky_mode>("sky_mode", {.display_name = "Sky Mode"}),
        reflect::field<&Environment::sky>(
            "sky", {.display_name = "Procedural Sky", .shown_when = reflect::when("sky_mode", SkyMode::PROCEDURAL)}),
        reflect::field<&Environment::ambient>("ambient", {.display_name = "Ambient Light"}));
}

}
