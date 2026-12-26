#pragma once

#include <pico/audio/audio_buses.hpp>

#include <array>
#include <atomic>
#include <cstdint>

namespace pico::detail
{

struct StereoPeak
{
    float left = 0.0f;
    float right = 0.0f;
};

class MixMeters
{
public:
    void add_peak(std::uint32_t bus, const StereoPeak& peak) noexcept
    {
        raise(peaks_[bus].left, peak.left);
        raise(peaks_[bus].right, peak.right);
    }

    void add_limiter_gain(float gain) noexcept { raise(limiter_reduction_, 1.0f - gain); }

    [[nodiscard]] StereoPeak take_peak(std::uint32_t bus) noexcept
    {
        return {.left = take(peaks_[bus].left), .right = take(peaks_[bus].right)};
    }

    [[nodiscard]] float take_limiter_gain() noexcept { return 1.0f - take(limiter_reduction_); }

private:
    struct AtomicPeak
    {
        std::atomic<float> left = 0.0f;
        std::atomic<float> right = 0.0f;
    };

    static void raise(std::atomic<float>& highest, float value) noexcept
    {
        float current = highest.load(std::memory_order_relaxed);
        while (value > current && !highest.compare_exchange_weak(current, value, std::memory_order_relaxed))
        {
        }
    }

    static float take(std::atomic<float>& highest) noexcept
    {
        return highest.exchange(0.0f, std::memory_order_relaxed);
    }

    std::array<AtomicPeak, MAX_AUDIO_BUSES> peaks_;
    std::atomic<float> limiter_reduction_ = 0.0f;
};

}
