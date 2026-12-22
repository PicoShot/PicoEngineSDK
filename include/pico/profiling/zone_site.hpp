#pragma once

#include <cstddef>
#include <cstdint>
#include <source_location>

namespace pico::profiler
{

enum class ZoneCategory : std::uint8_t
{
    INHERITED,
    SIMULATION,
    RENDERING,
    UI,
    ASSETS,
    WAITING,
};

inline constexpr std::size_t ZONE_CATEGORY_COUNT = 6;

struct ZoneSite
{
    const char* name;
    std::source_location location;
    ZoneCategory category = ZoneCategory::INHERITED;
};

}
