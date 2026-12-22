#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/detail/gpu_timing.hpp>
#include <pico/graphics/render_stats.hpp>

#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

class PICO_API GpuTimeAverages
{
public:
    void add(std::span<const GpuTiming> frame, RenderStats& stats);

private:
    struct Series
    {
        const char* name = nullptr;
        std::array<float, RenderStats::GPU_TIME_WINDOW> samples{};
        std::uint32_t count = 0;
        std::uint32_t next = 0;
        float sum = 0.0f;
        std::uint32_t frames_missing = 0;

        void push(float ms) noexcept;
        [[nodiscard]] float average() const noexcept { return count == 0 ? 0.0f : sum / static_cast<float>(count); }
    };

    void forget_passes();

    std::vector<Series> series_;
    std::vector<GpuTiming> summed_;
};

}
