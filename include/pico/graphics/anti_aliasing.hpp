#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

enum class AntiAliasingMode : std::uint32_t
{
    NONE = 0,
    FXAA = 1,
    SMAA = 2,
    SMAA_T2X = 3,
    TAA = 4,
};

[[nodiscard]] constexpr std::string_view to_string(AntiAliasingMode mode) noexcept
{
    switch (mode)
    {
    case AntiAliasingMode::NONE:
        return "Off";
    case AntiAliasingMode::FXAA:
        return "FXAA";
    case AntiAliasingMode::SMAA:
        return "SMAA";
    case AntiAliasingMode::SMAA_T2X:
        return "SMAA T2x";
    case AntiAliasingMode::TAA:
        return "TAA";
    }
    return "Unknown";
}

enum class AntiAliasingQuality : std::uint32_t
{
    LOW = 0,
    MEDIUM = 1,
    HIGH = 2,
    ULTRA = 3,
};

[[nodiscard]] constexpr std::string_view to_string(AntiAliasingQuality quality) noexcept
{
    switch (quality)
    {
    case AntiAliasingQuality::LOW:
        return "Low";
    case AntiAliasingQuality::MEDIUM:
        return "Medium";
    case AntiAliasingQuality::HIGH:
        return "High";
    case AntiAliasingQuality::ULTRA:
        return "Ultra";
    }
    return "Unknown";
}

struct AntiAliasingSettings
{
    AntiAliasingMode mode = AntiAliasingMode::SMAA_T2X;
    AntiAliasingQuality quality = AntiAliasingQuality::HIGH;
    float fxaa_contrast_threshold = 0.0312f;
    float fxaa_relative_threshold = 0.063f;
    float fxaa_subpixel_blending = 0.75f;
    float smaa_threshold = 0.10f;
    std::uint32_t smaa_max_search_steps = 16;
    std::uint32_t smaa_max_search_steps_diag = 8;
    float smaa_corner_rounding = 25.0f;
    float smaa_t2x_weight = 0.50f;
    float taa_feedback = 0.90f;
    float taa_variance_gamma = 1.0f;
    std::uint32_t taa_jitter_samples = 8;
    float taa_sharpness = 0.35f;
    bool taa_bicubic_history = true;
    bool taa_variance_clipping = true;
    bool taa_velocity_dilation = true;

    constexpr void apply_quality_preset(AntiAliasingQuality preset) noexcept
    {
        quality = preset;
        switch (preset)
        {
        case AntiAliasingQuality::LOW:
            fxaa_contrast_threshold = 0.0833f;
            fxaa_relative_threshold = 0.166f;
            fxaa_subpixel_blending = 0.50f;
            smaa_threshold = 0.15f;
            smaa_max_search_steps = 4;
            smaa_max_search_steps_diag = 0;
            smaa_corner_rounding = 0.0f;
            taa_feedback = 0.85f;
            taa_variance_gamma = 1.0f;
            taa_jitter_samples = 4;
            taa_sharpness = 0.0f;
            taa_bicubic_history = false;
            taa_variance_clipping = false;
            taa_velocity_dilation = false;
            break;
        case AntiAliasingQuality::MEDIUM:
            fxaa_contrast_threshold = 0.0625f;
            fxaa_relative_threshold = 0.125f;
            fxaa_subpixel_blending = 0.75f;
            smaa_threshold = 0.10f;
            smaa_max_search_steps = 8;
            smaa_max_search_steps_diag = 0;
            smaa_corner_rounding = 0.0f;
            taa_feedback = 0.88f;
            taa_variance_gamma = 1.0f;
            taa_jitter_samples = 8;
            taa_sharpness = 0.20f;
            taa_bicubic_history = false;
            taa_variance_clipping = true;
            taa_velocity_dilation = false;
            break;
        case AntiAliasingQuality::HIGH:
            fxaa_contrast_threshold = 0.0312f;
            fxaa_relative_threshold = 0.063f;
            fxaa_subpixel_blending = 0.75f;
            smaa_threshold = 0.10f;
            smaa_max_search_steps = 16;
            smaa_max_search_steps_diag = 8;
            smaa_corner_rounding = 25.0f;
            taa_feedback = 0.90f;
            taa_variance_gamma = 1.0f;
            taa_jitter_samples = 8;
            taa_sharpness = 0.35f;
            taa_bicubic_history = true;
            taa_variance_clipping = true;
            taa_velocity_dilation = true;
            break;
        case AntiAliasingQuality::ULTRA:
            fxaa_contrast_threshold = 0.0312f;
            fxaa_relative_threshold = 0.063f;
            fxaa_subpixel_blending = 0.85f;
            smaa_threshold = 0.05f;
            smaa_max_search_steps = 32;
            smaa_max_search_steps_diag = 16;
            smaa_corner_rounding = 25.0f;
            taa_feedback = 0.92f;
            taa_variance_gamma = 1.15f;
            taa_jitter_samples = 16;
            taa_sharpness = 0.35f;
            taa_bicubic_history = true;
            taa_variance_clipping = true;
            taa_velocity_dilation = true;
            break;
        }
    }

    bool operator==(const AntiAliasingSettings&) const = default;
};

struct AntiAliasingOptions
{
    AntiAliasingMode mode = AntiAliasingMode::SMAA_T2X;
    AntiAliasingQuality quality = AntiAliasingQuality::HIGH;

    bool operator==(const AntiAliasingOptions&) const = default;
};

[[nodiscard]] constexpr AntiAliasingSettings anti_aliasing_settings_for(const AntiAliasingOptions& options) noexcept
{
    AntiAliasingSettings settings;
    settings.mode = options.mode;
    settings.apply_quality_preset(options.quality);
    return settings;
}

constexpr auto describe(reflect::TypeTag<AntiAliasingMode>)
{
    return reflect::enumeration<AntiAliasingMode>("AntiAliasingMode", {{AntiAliasingMode::NONE, "Off"},
                                                                       {AntiAliasingMode::FXAA, "FXAA"},
                                                                       {AntiAliasingMode::SMAA, "SMAA"},
                                                                       {AntiAliasingMode::SMAA_T2X, "SMAA T2x"},
                                                                       {AntiAliasingMode::TAA, "TAA"}});
}

constexpr auto describe(reflect::TypeTag<AntiAliasingQuality>)
{
    return reflect::enumeration<AntiAliasingQuality>("AntiAliasingQuality", {{AntiAliasingQuality::LOW, "Low"},
                                                                             {AntiAliasingQuality::MEDIUM, "Medium"},
                                                                             {AntiAliasingQuality::HIGH, "High"},
                                                                             {AntiAliasingQuality::ULTRA, "Ultra"}});
}

constexpr auto describe(reflect::TypeTag<AntiAliasingOptions>)
{
    return reflect::type<AntiAliasingOptions>(
        "AntiAliasingOptions", {.display_name = "Anti-Aliasing"}, reflect::field<&AntiAliasingOptions::mode>("mode"),
        reflect::field<&AntiAliasingOptions::quality>(
            "quality", {.shown_when = reflect::when_not("mode", AntiAliasingMode::NONE)}));
}

constexpr auto describe(reflect::TypeTag<AntiAliasingSettings>)
{
    using Settings = AntiAliasingSettings;
    constexpr auto WHEN_ACTIVE = reflect::when_not("mode", AntiAliasingMode::NONE);
    constexpr auto WHEN_FXAA = reflect::when("mode", AntiAliasingMode::FXAA);
    constexpr auto WHEN_SMAA = reflect::when("mode", AntiAliasingMode::SMAA, AntiAliasingMode::SMAA_T2X);
    constexpr auto WHEN_SMAA_T2X = reflect::when("mode", AntiAliasingMode::SMAA_T2X);
    constexpr auto WHEN_TAA = reflect::when("mode", AntiAliasingMode::TAA);
    return reflect::type<Settings>(
        "AntiAliasingSettings", {.display_name = "Anti-Aliasing", .category = render_settings_categories::IMAGE},
        reflect::field<&Settings::mode>("mode"),
        reflect::field<&Settings::quality>("quality", {.shown_when = WHEN_ACTIVE}),
        reflect::field<&Settings::fxaa_subpixel_blending>(
            "fxaa_subpixel_blending",
            {.display_name = "FXAA Subpixel Quality", .display_range = {0.0f, 1.0f}, .shown_when = WHEN_FXAA}),
        reflect::field<&Settings::fxaa_relative_threshold>(
            "fxaa_relative_threshold",
            {.display_name = "FXAA Edge Threshold", .display_range = {0.063f, 0.333f}, .shown_when = WHEN_FXAA}),
        reflect::field<&Settings::fxaa_contrast_threshold>("fxaa_contrast_threshold",
                                                           {.display_name = "FXAA Contrast Min",
                                                            .display_range = {0.01f, 0.1f},
                                                            .display_format = "%.4f",
                                                            .shown_when = WHEN_FXAA}),
        reflect::field<&Settings::smaa_threshold>(
            "smaa_threshold",
            {.display_name = "SMAA Threshold", .display_range = {0.03f, 0.25f}, .shown_when = WHEN_SMAA}),
        reflect::field<&Settings::smaa_max_search_steps>(
            "smaa_max_search_steps",
            {.display_name = "SMAA Search Steps", .display_range = {4.0f, 32.0f}, .shown_when = WHEN_SMAA}),
        reflect::field<&Settings::smaa_max_search_steps_diag>(
            "smaa_max_search_steps_diag",
            {.display_name = "SMAA Diagonal Steps", .display_range = {0.0f, 16.0f}, .shown_when = WHEN_SMAA}),
        reflect::field<&Settings::smaa_corner_rounding>("smaa_corner_rounding", {.display_name = "SMAA Corner Rounding",
                                                                                 .display_range = {0.0f, 100.0f},
                                                                                 .display_format = "%.0f%%",
                                                                                 .shown_when = WHEN_SMAA}),
        reflect::field<&Settings::smaa_t2x_weight>(
            "smaa_t2x_weight",
            {.display_name = "T2x Temporal Weight", .display_range = {0.0f, 0.5f}, .shown_when = WHEN_SMAA_T2X}),
        reflect::field<&Settings::taa_feedback>(
            "taa_feedback", {.display_name = "TAA Feedback", .display_range = {0.5f, 0.97f}, .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_variance_gamma>(
            "taa_variance_gamma",
            {.display_name = "TAA Variance Gamma", .display_range = {0.5f, 2.0f}, .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_sharpness>(
            "taa_sharpness",
            {.display_name = "TAA CAS Sharpening", .display_range = {0.0f, 1.0f}, .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_jitter_samples>(
            "taa_jitter_samples",
            {.display_name = "TAA Jitter Samples", .display_range = {2.0f, 16.0f}, .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_bicubic_history>("taa_bicubic_history",
                                                       {.display_name = "Catmull-Rom History", .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_variance_clipping>(
            "taa_variance_clipping", {.display_name = "YCoCg Variance Clip", .shown_when = WHEN_TAA}),
        reflect::field<&Settings::taa_velocity_dilation>("taa_velocity_dilation", {.shown_when = WHEN_TAA}));
}

}
