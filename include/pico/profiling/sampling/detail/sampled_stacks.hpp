#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::profiler::detail
{

struct SampledStacks
{
    std::vector<std::uint64_t> addresses_innermost_first;
    std::vector<std::size_t> stack_ends;
    std::vector<bool> inside_waiting_zone;

    [[nodiscard]] std::size_t count() const noexcept { return stack_ends.size(); }

    [[nodiscard]] std::span<const std::uint64_t> stack(std::size_t index) const noexcept
    {
        const auto first = index == 0 ? 0 : stack_ends[index - 1];
        return std::span(addresses_innermost_first).subspan(first, stack_ends[index] - first);
    }
};

}
