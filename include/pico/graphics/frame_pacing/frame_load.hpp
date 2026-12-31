#pragma once

#include <algorithm>

namespace pico::detail
{

struct FrameLoad
{
    double cpu_seconds = 0.0;
    double gpu_seconds = 0.0;

    [[nodiscard]] constexpr double longest() const noexcept { return std::max(cpu_seconds, gpu_seconds); }
    [[nodiscard]] constexpr double total() const noexcept { return cpu_seconds + gpu_seconds; }
};

}
