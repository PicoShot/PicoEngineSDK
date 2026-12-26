#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/gpu_memory.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace pico
{

class PICO_API TextureBudget
{
public:
    static constexpr std::size_t SAMPLE_COUNT = 8;
    static constexpr std::uint64_t MINIMUM_BYTES = 64ull * 1024 * 1024;

    void sample(const std::optional<GpuMemoryBudget>& memory, std::uint64_t card_bytes, std::uint64_t texture_bytes);
    [[nodiscard]] std::uint64_t bytes() const noexcept { return bytes_; }
    [[nodiscard]] std::uint64_t bytes_within(float share_of_card) const noexcept;

private:
    [[nodiscard]] std::uint64_t lowest_other_bytes(std::uint64_t other_bytes) noexcept;

    std::array<std::uint64_t, SAMPLE_COUNT> other_bytes_{};
    std::size_t sample_count_ = 0;
    std::uint64_t bytes_ = MINIMUM_BYTES;
    std::uint64_t card_bytes_ = 0;
};

}
