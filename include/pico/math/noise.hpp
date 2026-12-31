#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico
{

struct FractalNoise
{
    std::uint32_t seed = 0;
    std::uint32_t octaves = 4;
    float roughness = 0.5f;
    float lacunarity = 2.0f;
};

[[nodiscard]] PICO_API float gradient_noise(const Vec2& position, std::uint32_t seed = 0) noexcept;
[[nodiscard]] PICO_API float fractal_noise(const Vec2& position, const FractalNoise& noise = {}) noexcept;
[[nodiscard]] PICO_API float ridged_noise(const Vec2& position, const FractalNoise& noise = {}) noexcept;

}
