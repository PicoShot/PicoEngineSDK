#pragma once

#include <array>
#include <bit>
#include <cstddef>

namespace pico::detail
{

template <std::size_t CAPACITY>
    requires(std::has_single_bit(CAPACITY))
class DelayLine
{
public:
    void push(float sample) noexcept { samples_[next_++ % CAPACITY] = sample; }
    [[nodiscard]] float at(std::size_t delay) const noexcept { return samples_[(next_ - delay) % CAPACITY]; }

    [[nodiscard]] float between(float delay) const noexcept
    {
        const auto whole = static_cast<std::size_t>(delay);
        const float fraction = delay - static_cast<float>(whole);
        return at(whole) * (1.0f - fraction) + at(whole + 1) * fraction;
    }

    void clear() noexcept { samples_.fill(0.0f); }

private:
    std::array<float, CAPACITY> samples_{};
    std::size_t next_ = CAPACITY;
};

}
