#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/anti_aliasing.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/upscaling.hpp>

#include <cstdint>

namespace pico::detail
{

struct ViewResolve
{
    AntiAliasingSettings anti_aliasing{.mode = AntiAliasingMode::NONE};
    bool upscaled = false;

    [[nodiscard]] bool uses(AntiAliasingMode mode) const noexcept { return !upscaled && anti_aliasing.mode == mode; }
    [[nodiscard]] bool temporal() const noexcept
    {
        return upscaled || uses(AntiAliasingMode::TAA) || uses(AntiAliasingMode::SMAA_T2X);
    }
    [[nodiscard]] std::uint32_t history_key() const noexcept;
};

[[nodiscard]] ViewResolve resolve_for(const Camera& camera, const AntiAliasingSettings* aa_override,
                                      const UpscalingSettings& upscaling) noexcept;
[[nodiscard]] Size scaled_render_size(Size display_size, float render_scale) noexcept;

}
