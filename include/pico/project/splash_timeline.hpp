#pragma once

#include <pico/core/api.hpp>

namespace pico
{

class PICO_API SplashTimeline
{
public:
    explicit SplashTimeline(float minimum_seconds) noexcept : minimum_seconds_(minimum_seconds) {}

    void fill(float delta_seconds, float loaded) noexcept;
    void fade(float delta_seconds) noexcept;

    [[nodiscard]] float progress() const noexcept { return progress_; }
    [[nodiscard]] float opacity() const noexcept { return opacity_; }
    [[nodiscard]] bool full() const noexcept { return progress_ >= 1.0f; }
    [[nodiscard]] bool gone() const noexcept { return opacity_ <= 0.0f; }

private:
    float minimum_seconds_;
    float elapsed_ = 0.0f;
    float progress_ = 0.0f;
    float opacity_ = 1.0f;
};

}
