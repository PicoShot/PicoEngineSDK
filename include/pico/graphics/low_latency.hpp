#pragma once

#include <cstdint>
#include <string_view>

namespace pico
{

enum class LowLatencyBackend : std::uint8_t
{
    NONE,
    AMD_ANTI_LAG_2,
    NVIDIA_REFLEX,
};

[[nodiscard]] constexpr std::string_view to_string(LowLatencyBackend backend) noexcept
{
    switch (backend)
    {
    case LowLatencyBackend::NONE:
        return "None";
    case LowLatencyBackend::AMD_ANTI_LAG_2:
        return "AMD Anti-Lag 2";
    case LowLatencyBackend::NVIDIA_REFLEX:
        return "NVIDIA Reflex";
    }
    return "None";
}

[[nodiscard]] constexpr bool supports_low_latency_boost(LowLatencyBackend backend) noexcept
{
    return backend == LowLatencyBackend::NVIDIA_REFLEX;
}

[[nodiscard]] constexpr std::uint32_t low_latency_min_interval_us(std::uint32_t max_fps) noexcept
{
    return max_fps > 0u ? (1'000'000u / max_fps) : 0u;
}

enum class LowLatencyMarker : std::uint8_t
{
    SIMULATION_START,
    SIMULATION_END,
    INPUT_SAMPLE,
    RENDER_SUBMIT_START,
    RENDER_SUBMIT_END,
    PRESENT_START,
    PRESENT_END,
};

struct LowLatencySettings
{
    bool enabled = false;
    bool boost = false;
    std::uint32_t max_fps = 0;

    bool operator==(const LowLatencySettings&) const = default;
};

}
