#pragma once

#include <atomic>
#include <cstdint>

namespace pico::profiler::detail
{

using WaitingZoneDepth = std::atomic<std::uint32_t>;

[[nodiscard]] WaitingZoneDepth& current_thread_waiting_zone_depth() noexcept;

}
