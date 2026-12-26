#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/sky/sky_lights.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <span>

namespace pico::detail
{

struct ProbeLighting
{
    SkyLights lights;
    Sky sky;
    std::uint64_t sky_texture_revision = 0;
    AmbientLight ambient;
};

struct LocalLights
{
    std::span<const PointLightDesc> points;
    std::span<const SpotLightDesc> spots;
};

[[nodiscard]] PICO_API bool has_visibly_changed(const ProbeLighting& captured, const ProbeLighting& now) noexcept;
[[nodiscard]] PICO_API std::uint64_t hash_lights(const LocalLights& lights) noexcept;
[[nodiscard]] PICO_API std::uint64_t hash_lights_reaching(const LocalLights& lights, const Vec4& sphere) noexcept;

}
