#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/sky/atmosphere_sky.hpp>
#include <pico/math/types.hpp>

namespace pico::detail
{

struct AtmosphereMedia
{
    Vec3 air_scattering{0.0f};
    float air_height = 8.0f;
    Vec3 ozone_absorption{0.0f};
    float ozone_center = 25.0f;
    float ozone_width = 15.0f;
    float haze_scattering = 0.0f;
    float haze_extinction = 0.0f;
    float haze_height = 1.2f;
    float haze_anisotropy = 0.0f;
    float planet_radius = 6360.0f;
    float thickness = 100.0f;
    float viewer_altitude = 0.0f;
    Vec3 ground_albedo{0.0f};

    bool operator==(const AtmosphereMedia&) const = default;
};

[[nodiscard]] PICO_API AtmosphereMedia make_atmosphere_media(const AtmosphereSkySettings& settings) noexcept;
[[nodiscard]] PICO_API Vec3 sunlight_through(const AtmosphereMedia& media, const Vec3& to_sun) noexcept;

}
