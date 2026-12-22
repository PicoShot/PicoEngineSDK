#pragma once

#include <pico/reflection/describe.hpp>

#include <cstdint>
#include <string_view>

namespace pico
{

enum class ToneMapMode : std::uint32_t
{
    NONE = 0,
    PBR_NEUTRAL = 1,
    ACES = 2,
    AGX = 3,
};

[[nodiscard]] constexpr std::string_view to_string(ToneMapMode mode) noexcept
{
    switch (mode)
    {
    case ToneMapMode::NONE:
        return "None";
    case ToneMapMode::PBR_NEUTRAL:
        return "PBR Neutral";
    case ToneMapMode::ACES:
        return "ACES";
    case ToneMapMode::AGX:
        return "AgX";
    }
    return "Unknown";
}

constexpr auto describe(reflect::TypeTag<ToneMapMode>)
{
    return reflect::enumeration<ToneMapMode>("ToneMapMode", {{ToneMapMode::NONE, "None"},
                                                             {ToneMapMode::PBR_NEUTRAL, "PBR Neutral"},
                                                             {ToneMapMode::ACES, "ACES"},
                                                             {ToneMapMode::AGX, "AgX"}});
}

}
