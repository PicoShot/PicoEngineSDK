#pragma once

#include <pico/core/api.hpp>

#include <cstdint>

namespace pico
{

struct TimeDesc
{
    float max_delta_seconds = 0.1f;
    float fixed_delta_seconds = 1.0f / 60.0f;
    float smoothing_factor = 0.1f;
    bool frozen = false;
};

class PICO_API Time
{
public:
    explicit Time(TimeDesc desc = {}) noexcept;

    void advance(float raw_delta_seconds) noexcept;
    void record_cpu_frame(float cpu_seconds) noexcept;
    void reset() noexcept;

    void set_time_scale(float scale) noexcept;
    void set_paused(bool paused) noexcept { paused_ = paused; }
    void set_max_delta(float seconds) noexcept;
    void set_fixed_delta(float seconds) noexcept;
    void set_frozen(bool frozen) noexcept { desc_.frozen = frozen; }

    [[nodiscard]] float delta() const noexcept { return delta_seconds_; }
    [[nodiscard]] float unscaled_delta() const noexcept { return unscaled_delta_seconds_; }
    [[nodiscard]] float raw_delta() const noexcept { return raw_delta_seconds_; }
    [[nodiscard]] float fixed_delta() const noexcept { return desc_.fixed_delta_seconds; }
    [[nodiscard]] float time_scale() const noexcept { return time_scale_; }
    [[nodiscard]] bool paused() const noexcept { return paused_; }
    [[nodiscard]] bool frozen() const noexcept { return desc_.frozen; }
    [[nodiscard]] double elapsed() const noexcept { return elapsed_seconds_; }
    [[nodiscard]] double unscaled_elapsed() const noexcept { return unscaled_elapsed_seconds_; }
    [[nodiscard]] std::uint64_t frame_index() const noexcept { return frame_index_; }
    [[nodiscard]] float frame_time_ms() const noexcept { return smoothed_frame_seconds_ * 1000.0f; }
    [[nodiscard]] float cpu_time_ms() const noexcept { return smoothed_cpu_seconds_ * 1000.0f; }
    [[nodiscard]] float fps() const noexcept
    {
        return smoothed_frame_seconds_ > 0.0f ? 1.0f / smoothed_frame_seconds_ : 0.0f;
    }

private:
    [[nodiscard]] float smooth(float smoothed, float sample) const noexcept;

    TimeDesc desc_{};
    float time_scale_ = 1.0f;
    bool paused_ = false;
    float raw_delta_seconds_ = 0.0f;
    float unscaled_delta_seconds_ = 0.0f;
    float delta_seconds_ = 0.0f;
    float smoothed_frame_seconds_ = 0.0f;
    float smoothed_cpu_seconds_ = 0.0f;
    double elapsed_seconds_ = 0.0;
    double unscaled_elapsed_seconds_ = 0.0;
    std::uint64_t frame_index_ = 0;
};

}
