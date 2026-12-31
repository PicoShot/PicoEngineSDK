#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/anti_aliasing.hpp>
#include <pico/graphics/frame_generation.hpp>
#include <pico/graphics/upscaling.hpp>

#include <optional>

namespace pico
{

class Renderer;

struct UpscalingOptions
{
    UpscalerMode mode = UpscalerMode::OFF;
    UpscalerQuality quality = UpscalerQuality::NATIVE_AA;
    float sharpness = 0.0f;

    bool operator==(const UpscalingOptions&) const = default;
};

[[nodiscard]] PICO_API UpscalingOptions clamped(UpscalingOptions options) noexcept;

PICO_API void apply_anti_aliasing(Renderer& renderer, const std::optional<AntiAliasingOptions>& player_choice);
PICO_API void apply_upscaling(Renderer& renderer, const UpscalingOptions& options);
PICO_API void apply_frame_generation(Renderer& renderer, FrameGenerationMode mode);
PICO_API void apply_low_latency(Renderer& renderer, bool enabled);

}
