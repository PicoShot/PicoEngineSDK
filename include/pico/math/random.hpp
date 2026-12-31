#pragma once

#include <cstdint>

namespace pico
{

[[nodiscard]] constexpr std::uint32_t mix_bits(std::uint32_t bits) noexcept
{
    bits ^= bits >> 16;
    bits *= 0x7feb352du;
    bits ^= bits >> 15;
    bits *= 0x846ca68bu;
    return bits ^ bits >> 16;
}

[[nodiscard]] constexpr std::uint32_t mix_bits(std::uint32_t first, std::uint32_t second) noexcept
{
    return mix_bits(first * 0x9e3779b1u ^ mix_bits(second + 0x85ebca77u));
}

[[nodiscard]] constexpr float share_of_bits(std::uint32_t bits) noexcept
{
    return static_cast<float>(bits >> 8) / static_cast<float>(1u << 24);
}

class RandomSequence
{
public:
    explicit constexpr RandomSequence(std::uint32_t seed) noexcept : seed_(mix_bits(seed)) {}

    [[nodiscard]] constexpr std::uint32_t next_bits() noexcept { return mix_bits(seed_, count_++); }
    [[nodiscard]] constexpr float next() noexcept { return share_of_bits(next_bits()); }
    [[nodiscard]] constexpr float between(float low, float high) noexcept { return low + (high - low) * next(); }

private:
    std::uint32_t seed_;
    std::uint32_t count_ = 0;
};

}
