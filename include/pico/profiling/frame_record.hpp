#pragma once

#include <pico/profiling/zone_site.hpp>

#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::profiler
{

struct ZoneRecord
{
    const ZoneSite* site;
    std::int64_t start_ns;
    std::int64_t end_ns;
    std::uint32_t thread;
    std::uint32_t depth;

    [[nodiscard]] std::int64_t duration_ns() const noexcept { return end_ns - start_ns; }
};

struct GpuZoneRecord
{
    const char* name;
    std::int64_t duration_ns;
};

struct FrameRecord
{
    std::uint64_t index{};
    std::int64_t start_ns{};
    std::int64_t end_ns{};
    std::uint32_t frame_thread{};
    std::uint32_t dropped_zones{};
    std::vector<ZoneRecord> zones;
    std::vector<GpuZoneRecord> gpu_zones;

    [[nodiscard]] std::int64_t duration_ns() const noexcept { return end_ns - start_ns; }

    [[nodiscard]] std::span<const ZoneRecord> thread_zones(std::uint32_t thread) const
    {
        const auto range = std::ranges::equal_range(zones, thread, {}, &ZoneRecord::thread);
        return {range.begin(), range.end()};
    }
};

}
