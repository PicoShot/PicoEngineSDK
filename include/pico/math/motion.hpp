#pragma once

#include <pico/math/types.hpp>

#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>

#include <algorithm>
#include <cmath>

namespace pico
{

[[nodiscard]] inline float move_towards(float current, float target, float max_change) noexcept
{
    return std::abs(target - current) <= max_change ? target : current + std::copysign(max_change, target - current);
}

template <glm::length_t N>
[[nodiscard]] glm::vec<N, float> move_towards(const glm::vec<N, float>& current, const glm::vec<N, float>& target,
                                              float max_change) noexcept
{
    const auto change = target - current;
    const float distance = glm::length(change);
    return distance <= max_change ? target : current + change * (max_change / distance);
}

[[nodiscard]] inline float smoothing_share(float rate, float delta_seconds) noexcept
{
    return 1.0f - std::exp(-rate * delta_seconds);
}

[[nodiscard]] inline float smooth_towards(float current, float target, float rate, float delta_seconds) noexcept
{
    return current + (target - current) * smoothing_share(rate, delta_seconds);
}

template <glm::length_t N>
[[nodiscard]] glm::vec<N, float> smooth_towards(const glm::vec<N, float>& current, const glm::vec<N, float>& target,
                                                float rate, float delta_seconds) noexcept
{
    return current + (target - current) * smoothing_share(rate, delta_seconds);
}

[[nodiscard]] inline Quat smooth_towards(const Quat& current, const Quat& target, float rate,
                                         float delta_seconds) noexcept
{
    return glm::normalize(glm::slerp(current, target, smoothing_share(rate, delta_seconds)));
}

[[nodiscard]] inline float smooth_angle_towards(float current, float target, float rate, float delta_seconds) noexcept
{
    const float shortest_turn = std::remainder(target - current, glm::two_pi<float>());
    return current + shortest_turn * smoothing_share(rate, delta_seconds);
}

}
