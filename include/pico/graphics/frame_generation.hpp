#pragma once

#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

enum class FrameGenerationMode : std::uint32_t
{
    OFF = 0,
    AMD_FSR = 1,
};

[[nodiscard]] constexpr std::string_view to_string(FrameGenerationMode mode) noexcept
{
    switch (mode)
    {
    case FrameGenerationMode::OFF:
        return "Off";
    case FrameGenerationMode::AMD_FSR:
        return "AMD FSR Frame Generation";
    }
    return "Unknown";
}

struct FrameGenerationSettings
{
    FrameGenerationMode mode = FrameGenerationMode::OFF;
    std::int32_t version_override = -1;
    bool pauses_when_fast = true;

    [[nodiscard]] constexpr bool enabled() const noexcept { return mode != FrameGenerationMode::OFF; }

    bool operator==(const FrameGenerationSettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<FrameGenerationMode>)
{
    return reflect::enumeration<FrameGenerationMode>(
        "FrameGenerationMode", {{FrameGenerationMode::OFF, "Off"}, {FrameGenerationMode::AMD_FSR, "AMD FSR"}});
}

constexpr auto describe(reflect::TypeTag<FrameGenerationSettings>)
{
    return reflect::type<FrameGenerationSettings>(
        "FrameGenerationSettings", {.display_name = "Frame Generation", .category = render_settings_categories::IMAGE},
        reflect::field<&FrameGenerationSettings::mode>("mode"),
        reflect::field<&FrameGenerationSettings::version_override>("version_override", {.hidden = true}),
        reflect::field<&FrameGenerationSettings::pauses_when_fast>("pauses_when_fast", {.hidden = true}));
}

}
