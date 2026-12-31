#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

namespace pico
{

struct LandscapeQuality
{
    TerrainQuality terrain = TerrainQuality::HIGH;
    VegetationDistance vegetation_distance = VegetationDistance::HIGH;
    GrassQuality grass = GrassQuality::HIGH;

    bool operator==(const LandscapeQuality&) const = default;
};

struct GrassScale
{
    float density = 1.0f;
    float distance = 1.0f;
};

[[nodiscard]] float terrain_error_scale(TerrainQuality quality) noexcept;
[[nodiscard]] float vegetation_distance_scale(VegetationDistance distance) noexcept;
[[nodiscard]] PICO_API GrassScale grass_scale(GrassQuality quality) noexcept;

constexpr auto describe(reflect::TypeTag<LandscapeQuality>)
{
    return reflect::type<LandscapeQuality>(
        "LandscapeQuality", {.category = render_settings_categories::ENVIRONMENT},
        reflect::field<&LandscapeQuality::terrain>("terrain"),
        reflect::field<&LandscapeQuality::vegetation_distance>("vegetation_distance"),
        reflect::field<&LandscapeQuality::grass>("grass"));
}

}
