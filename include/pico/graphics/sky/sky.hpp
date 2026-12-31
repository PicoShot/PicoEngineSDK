#pragma once

#include <pico/graphics/sky/atmosphere_sky.hpp>
#include <pico/graphics/sky/cloud_sky.hpp>
#include <pico/graphics/sky/cubemap_sky.hpp>
#include <pico/graphics/sky/gradient_sky.hpp>
#include <pico/graphics/sky/high_cloud_sky.hpp>
#include <pico/graphics/sky/night_sky.hpp>
#include <pico/graphics/sky/panorama_sky.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class SkyMode : std::uint8_t
{
    NONE = 0,
    GRADIENT = 1,
    PANORAMA = 2,
    ATMOSPHERE = 3,
    CUBEMAP = 4,
};

struct SkyLayers
{
    StarSettings stars;
    MoonSettings moon;
    CloudSettings clouds;
    HighCloudSettings high_clouds;

    bool operator==(const SkyLayers&) const = default;
};

struct Sky
{
    SkyMode mode = SkyMode::NONE;
    SkySettings gradient;
    PanoramaSkySettings panorama;
    AtmosphereSkySettings atmosphere;
    CubemapSkySettings cubemap;
    SkyLayers layers;

    [[nodiscard]] bool visible() const noexcept { return mode != SkyMode::NONE; }
    [[nodiscard]] bool hides_far_ground() const noexcept
    {
        return mode == SkyMode::ATMOSPHERE && atmosphere.distance_haze > 0.0f;
    }
    [[nodiscard]] bool shows_clouds() const noexcept
    {
        return visible() && layers.clouds.enabled && layers.clouds.density > 0.0f;
    }
    [[nodiscard]] bool shows_high_clouds() const noexcept
    {
        const auto& high = layers.high_clouds;
        return visible() && high.enabled && high.density > 0.0f && high.coverage > 0.0f;
    }
    [[nodiscard]] bool uses_images() const noexcept { return mode == SkyMode::PANORAMA || mode == SkyMode::CUBEMAP; }

    bool operator==(const Sky&) const = default;
};

[[nodiscard]] inline Sky gradient_sky(const SkySettings& settings) noexcept
{
    return {.mode = settings.enabled ? SkyMode::GRADIENT : SkyMode::NONE, .gradient = settings};
}

[[nodiscard]] inline Sky panorama_sky(const PanoramaSkySettings& settings) noexcept
{
    return {.mode = settings.texture ? SkyMode::PANORAMA : SkyMode::NONE, .panorama = settings};
}

[[nodiscard]] inline Sky atmosphere_sky(const AtmosphereSkySettings& settings) noexcept
{
    return {.mode = SkyMode::ATMOSPHERE, .atmosphere = settings};
}

[[nodiscard]] inline Sky cubemap_sky(const CubemapSkySettings& settings) noexcept
{
    return {.mode = settings.has_all_images() ? SkyMode::CUBEMAP : SkyMode::NONE, .cubemap = settings};
}

constexpr auto describe(reflect::TypeTag<SkyMode>)
{
    return reflect::enumeration<SkyMode>("SkyMode", {{SkyMode::NONE, "None"},
                                                     {SkyMode::GRADIENT, "Gradient", "Procedural"},
                                                     {SkyMode::PANORAMA, "HDRI Panorama"},
                                                     {SkyMode::CUBEMAP, "Cubemap"},
                                                     {SkyMode::ATMOSPHERE, "Atmosphere"}});
}

}
