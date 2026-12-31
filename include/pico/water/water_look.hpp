#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct WaterLook
{
    Vec3 color{0.05f, 0.15f, 0.13f};
    float clear_distance = 4.0f;
    float ripples = 0.35f;
    float ripple_size = 2.5f;
    float wave_height = 0.0f;
    float wave_length = 12.0f;
    float refraction = 1.0f;
    float caustics = 0.5f;
    float foam = 0.3f;
    float foam_width = 0.3f;

    [[nodiscard]] constexpr bool is_valid() const noexcept
    {
        return clear_distance > 0.0f && ripple_size > 0.0f && wave_height >= 0.0f && wave_length > 0.0f;
    }

    bool operator==(const WaterLook&) const = default;
};

constexpr auto describe(reflect::TypeTag<WaterLook>)
{
    using Look = WaterLook;
    return reflect::type<Look>(
        "WaterLook", {.display_name = "Look"},
        reflect::field<&Look::color>("color", {.color = true, .tooltip = "Color of deep water"}),
        reflect::field<&Look::clear_distance>("clear_distance", {.display_range = {0.1f, 100.0f},
                                                                 .display_step = 0.1f,
                                                                 .display_format = "%.1f m",
                                                                 .tooltip = "How far you can see into the water"}),
        reflect::field<&Look::ripples>("ripples",
                                       {.display_range = {0.0f, 1.0f}, .tooltip = "How rough the surface is"}),
        reflect::field<&Look::ripple_size>("ripple_size", {.display_range = {0.2f, 50.0f},
                                                           .display_step = 0.1f,
                                                           .display_format = "%.1f m",
                                                           .tooltip = "Size of the area that the ripples repeat in"}),
        reflect::field<&Look::wave_height>("wave_height", {.display_range = {0.0f, 10.0f},
                                                           .display_step = 0.01f,
                                                           .display_format = "%.2f m",
                                                           .tooltip = "Waves that move the surface up and down. They "
                                                                      "follow the wind. Rivers have no waves"}),
        reflect::field<&Look::wave_length>(
            "wave_length", {.display_range = {0.5f, 200.0f}, .display_step = 0.1f, .display_format = "%.1f m"}),
        reflect::field<&Look::refraction>(
            "refraction", {.display_range = {0.0f, 3.0f}, .tooltip = "How far ripples bend the view of the ground"}),
        reflect::field<&Look::caustics>(
            "caustics", {.display_range = {0.0f, 2.0f}, .tooltip = "Lines of sunlight on the ground below the water"}),
        reflect::field<&Look::foam>("foam",
                                    {.display_range = {0.0f, 1.0f}, .tooltip = "Foam at the shore and on waves"}),
        reflect::field<&Look::foam_width>("foam_width", {.display_range = {0.0f, 5.0f},
                                                         .display_step = 0.01f,
                                                         .display_format = "%.2f m",
                                                         .tooltip = "Foam grows where the water is less deep"}));
}

}
