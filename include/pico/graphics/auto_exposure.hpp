#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string_view>

namespace pico
{

inline constexpr std::uint32_t EXPOSURE_HISTOGRAM_BINS = 256;

inline constexpr float EXPOSURE_HISTOGRAM_MIN_EV = -10.0f;
inline constexpr float EXPOSURE_HISTOGRAM_MAX_EV = 16.0f;

enum class ExposureMode : std::uint32_t
{
    MANUAL = 0,
    AUTO_HISTOGRAM = 1,
};

[[nodiscard]] constexpr std::string_view to_string(ExposureMode mode) noexcept
{
    switch (mode)
    {
    case ExposureMode::MANUAL:
        return "Manual";
    case ExposureMode::AUTO_HISTOGRAM:
        return "Auto (Histogram)";
    }
    return "Unknown";
}

[[nodiscard]] inline float ev100_from_luminance(float luminance) noexcept
{
    return std::log2(std::max(luminance, 1e-6f)) + 3.0f;
}

[[nodiscard]] inline float luminance_from_ev100(float ev100) noexcept
{
    return std::exp2(ev100) * 0.125f;
}

[[nodiscard]] inline float exposure_from_ev100(float ev100, float ev_compensation = 0.0f) noexcept
{
    constexpr float MIDDLE_GRAY_SCALE = 0.18f * 8.0f;
    const float raw = (MIDDLE_GRAY_SCALE * std::exp2(ev_compensation)) / std::max(std::exp2(ev100), 1e-6f);
    return std::clamp(raw, 1e-4f, 1e4f);
}

struct AutoExposureSettings
{
    ExposureMode mode = ExposureMode::AUTO_HISTOGRAM;
    float min_ev = -2.5f;
    float max_ev = 10.0f;
    float ev_compensation = 0.0f;
    float low_percent = 0.50f;
    float high_percent = 0.95f;
    float speed_up = 3.0f;
    float speed_down = 1.2f;
    float center_weight = 0.65f;

    [[nodiscard]] constexpr bool auto_enabled() const noexcept { return mode == ExposureMode::AUTO_HISTOGRAM; }

    bool operator==(const AutoExposureSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<ExposureMode>)
{
    return reflect::enumeration<ExposureMode>(
        "ExposureMode", {{ExposureMode::MANUAL, "Manual"}, {ExposureMode::AUTO_HISTOGRAM, "Auto (Histogram)"}});
}

constexpr auto describe(reflect::TypeTag<AutoExposureSettings>)
{
    using Settings = AutoExposureSettings;
    constexpr auto WHEN_AUTOMATIC = reflect::when("mode", ExposureMode::AUTO_HISTOGRAM);
    return reflect::type<Settings>(
        "AutoExposureSettings", {.display_name = "Exposure", .category = render_settings_categories::IMAGE},
        reflect::field<&Settings::mode>("mode"),
        reflect::field<&Settings::ev_compensation>(
            "ev_compensation",
            {.display_range = {-4.0f, 4.0f}, .display_format = "%+.2f EV", .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::min_ev>("min_ev", {.display_name = "Min EV",
                                                     .display_range = {-8.0f, 4.0f},
                                                     .display_format = "%.1f EV",
                                                     .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::max_ev>("max_ev", {.display_name = "Max EV",
                                                     .display_range = {0.0f, 16.0f},
                                                     .display_format = "%.1f EV",
                                                     .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::low_percent>("low_percent", {.display_name = "Low Percentile",
                                                               .display_range = {0.0f, 90.0f},
                                                               .display_scale = 100.0f,
                                                               .display_format = "%.0f%%",
                                                               .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::high_percent>("high_percent", {.display_name = "High Percentile",
                                                                 .display_range = {10.0f, 100.0f},
                                                                 .display_scale = 100.0f,
                                                                 .display_format = "%.0f%%",
                                                                 .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::speed_up>("speed_up", {.display_name = "Adapt Up Speed",
                                                         .display_range = {0.2f, 10.0f},
                                                         .display_format = "%.2f /s",
                                                         .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::speed_down>("speed_down", {.display_name = "Adapt Down Speed",
                                                             .display_range = {0.2f, 10.0f},
                                                             .display_format = "%.2f /s",
                                                             .shown_when = WHEN_AUTOMATIC}),
        reflect::field<&Settings::center_weight>(
            "center_weight",
            {.display_name = "Center Metering", .display_range = {0.0f, 1.0f}, .shown_when = WHEN_AUTOMATIC}));
}

}
