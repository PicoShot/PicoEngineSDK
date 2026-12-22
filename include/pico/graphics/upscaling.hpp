#pragma once

#include <pico/core/geometry.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace pico
{

enum class UpscalerMode : std::uint32_t
{
    OFF = 0,
    AMD_FSR = 1,
};

[[nodiscard]] constexpr std::string_view to_string(UpscalerMode mode) noexcept
{
    switch (mode)
    {
    case UpscalerMode::OFF:
        return "Off";
    case UpscalerMode::AMD_FSR:
        return "AMD FSR";
    }
    return "Unknown";
}

enum class UpscalerQuality : std::uint32_t
{
    NATIVE_AA = 0,
    QUALITY = 1,
    BALANCED = 2,
    PERFORMANCE = 3,
    ULTRA_PERFORMANCE = 4,
};

[[nodiscard]] constexpr std::string_view to_string(UpscalerQuality quality) noexcept
{
    switch (quality)
    {
    case UpscalerQuality::NATIVE_AA:
        return "Native AA";
    case UpscalerQuality::QUALITY:
        return "Quality";
    case UpscalerQuality::BALANCED:
        return "Balanced";
    case UpscalerQuality::PERFORMANCE:
        return "Performance";
    case UpscalerQuality::ULTRA_PERFORMANCE:
        return "Ultra Performance";
    }
    return "Unknown";
}

[[nodiscard]] constexpr float upscaler_scale_ratio(UpscalerQuality quality) noexcept
{
    switch (quality)
    {
    case UpscalerQuality::NATIVE_AA:
        return 1.0f;
    case UpscalerQuality::QUALITY:
        return 1.5f;
    case UpscalerQuality::BALANCED:
        return 1.7f;
    case UpscalerQuality::PERFORMANCE:
        return 2.0f;
    case UpscalerQuality::ULTRA_PERFORMANCE:
        return 3.0f;
    }
    return 1.0f;
}

[[nodiscard]] inline Size compute_upscaler_render_size(Size display_size, UpscalerQuality quality) noexcept
{
    if (display_size.width <= 0 || display_size.height <= 0)
    {
        return display_size;
    }
    const float ratio = upscaler_scale_ratio(quality);
    if (ratio <= 1.0f)
    {
        return display_size;
    }
    return {
        std::max(1, static_cast<int>(std::lround(static_cast<float>(display_size.width) / ratio))),
        std::max(1, static_cast<int>(std::lround(static_cast<float>(display_size.height) / ratio))),
    };
}

[[nodiscard]] inline float compute_upscaler_mip_bias(Size render_size, Size display_size) noexcept
{
    if (render_size.width <= 0 || display_size.width <= 0 || render_size.width >= display_size.width)
    {
        return 0.0f;
    }
    const float ratio = static_cast<float>(render_size.width) / static_cast<float>(display_size.width);
    return std::clamp(std::log2(ratio) - 1.0f, -4.0f, 0.0f);
}

struct UpscalingSettings
{
    UpscalerMode mode = UpscalerMode::OFF;
    UpscalerQuality quality = UpscalerQuality::NATIVE_AA;
    float sharpness = 0.0f;
    std::int32_t version_override = -1;

    [[nodiscard]] constexpr bool enabled() const noexcept { return mode != UpscalerMode::OFF; }

    bool operator==(const UpscalingSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<UpscalerMode>)
{
    return reflect::enumeration<UpscalerMode>("UpscalerMode",
                                              {{UpscalerMode::OFF, "Off"}, {UpscalerMode::AMD_FSR, "AMD FSR"}});
}

constexpr auto describe(reflect::TypeTag<UpscalerQuality>)
{
    return reflect::enumeration<UpscalerQuality>("UpscalerQuality",
                                                 {{UpscalerQuality::NATIVE_AA, "Native AA"},
                                                  {UpscalerQuality::QUALITY, "Quality"},
                                                  {UpscalerQuality::BALANCED, "Balanced"},
                                                  {UpscalerQuality::PERFORMANCE, "Performance"},
                                                  {UpscalerQuality::ULTRA_PERFORMANCE, "Ultra Performance"}});
}

constexpr auto describe(reflect::TypeTag<UpscalingSettings>)
{
    constexpr auto WHEN_FSR = reflect::when("mode", UpscalerMode::AMD_FSR);
    return reflect::type<UpscalingSettings>(
        "UpscalingSettings", {.display_name = "Upscaling", .category = render_settings_categories::IMAGE},
        reflect::field<&UpscalingSettings::mode>("mode"),
        reflect::field<&UpscalingSettings::quality>("quality", {.display_name = "FSR Quality", .shown_when = WHEN_FSR}),
        reflect::field<&UpscalingSettings::sharpness>(
            "sharpness", {.display_name = "RCAS Sharpness", .display_range = {0.0f, 1.0f}, .shown_when = WHEN_FSR}),
        reflect::field<&UpscalingSettings::version_override>("version_override", {.hidden = true}));
}

}
