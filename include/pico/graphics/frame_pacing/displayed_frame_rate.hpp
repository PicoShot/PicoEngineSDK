#pragma once

#include <chrono>
#include <cstdint>

namespace pico::detail
{

class DisplayedFrameRate
{
public:
    void update(std::uint64_t displayed_frames) noexcept;
    [[nodiscard]] float fps() const noexcept { return fps_; }

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point counting_since_ = Clock::now();
    std::uint64_t frames_before_ = 0;
    float fps_ = 0.0f;
};

}
