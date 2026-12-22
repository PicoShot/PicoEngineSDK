#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico
{

enum class ProcessorType : std::uint8_t
{
    DEADZONE,
    INVERT,
    SCALE,
    NORMALIZE,
    CLAMP,
};

struct InputProcessor
{
    ProcessorType type = ProcessorType::SCALE;
    Vec2 params{1.0f};

    bool operator==(const InputProcessor&) const = default;

    static constexpr InputProcessor deadzone(float min = 0.125f, float max = 0.925f)
    {
        return {ProcessorType::DEADZONE, Vec2(min, max)};
    }
    static constexpr InputProcessor invert(bool x = true, bool y = true)
    {
        return {ProcessorType::INVERT, Vec2(x ? 1.0f : 0.0f, y ? 1.0f : 0.0f)};
    }
    static constexpr InputProcessor invert_x() { return invert(true, false); }
    static constexpr InputProcessor invert_y() { return invert(false, true); }
    static constexpr InputProcessor scale(float factor) { return {ProcessorType::SCALE, Vec2(factor)}; }
    static constexpr InputProcessor scale(Vec2 factor) { return {ProcessorType::SCALE, factor}; }
    static constexpr InputProcessor normalize() { return {ProcessorType::NORMALIZE, Vec2(0.0f)}; }
    static constexpr InputProcessor clamp(float min, float max) { return {ProcessorType::CLAMP, Vec2(min, max)}; }

    [[nodiscard]] PICO_API Vec2 apply(Vec2 value, bool is_vector) const noexcept;
};

[[nodiscard]] PICO_API Vec2 apply_radial_deadzone(Vec2 value, float min, float max) noexcept;
[[nodiscard]] PICO_API float apply_axis_deadzone(float value, float min, float max) noexcept;

}
