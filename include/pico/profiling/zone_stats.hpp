#pragma once

#include <pico/core/api.hpp>
#include <pico/profiling/frame_record.hpp>

#include <cstdint>
#include <vector>

namespace pico::profiler
{

struct ZoneStats
{
    const ZoneSite* site;
    std::uint32_t calls;
    std::int64_t total_ns;
    std::int64_t self_ns;
};

PICO_API void compute_zone_stats(const FrameRecord& frame, std::vector<ZoneStats>& out);

}
