#pragma once

#include <cstdint>

namespace pico
{

struct PipelineProgress
{
    std::uint32_t finished = 0;
    std::uint32_t total = 0;

    [[nodiscard]] constexpr bool done() const noexcept { return finished == total; }
    [[nodiscard]] constexpr float fraction() const noexcept
    {
        return total == 0 ? 1.0f : static_cast<float>(finished) / static_cast<float>(total);
    }
};

}
