#pragma once

#include <chrono>

namespace pico::detail
{

class FramePacer
{
public:
    void wait_for_turn(double shortest_frame_seconds);

    void begin_work(double blocked_seconds) noexcept;
    void end_work(double blocked_seconds) noexcept;
    [[nodiscard]] double work_seconds() const noexcept { return work_seconds_; }

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point earliest_start_{};
    Clock::time_point work_started_{};
    double blocked_before_work_ = 0.0;
    double work_seconds_ = 0.0;
};

}
