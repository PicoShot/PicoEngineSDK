#pragma once

#include <chrono>

namespace pico
{

class TimeBudget
{
public:
    using Clock = std::chrono::steady_clock;

    explicit TimeBudget(Clock::duration duration) noexcept : deadline_(Clock::now() + duration) {}
    [[nodiscard]] static TimeBudget unlimited() noexcept { return TimeBudget(Clock::time_point::max()); }

    [[nodiscard]] bool spent() const noexcept
    {
        return deadline_ != Clock::time_point::max() && Clock::now() >= deadline_;
    }

private:
    explicit TimeBudget(Clock::time_point deadline) noexcept : deadline_(deadline) {}

    Clock::time_point deadline_;
};

}
