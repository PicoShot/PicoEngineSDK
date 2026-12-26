#pragma once

#include <pico/reflection/describe.hpp>

namespace pico::joint_hints
{

inline constexpr reflect::FieldHints CONNECTED{.display_name = "Connected To"};
inline constexpr reflect::FieldHints COLLIDE_CONNECTED{.display_name = "Collide With Connected"};
inline constexpr reflect::FieldHints SPRING_FREQUENCY{
    .display_range = {0.0f, 20.0f}, .display_format = "%.2f Hz", .shown_when = reflect::when("spring")};
inline constexpr reflect::FieldHints SPRING_DAMPING{.display_range = {0.0f, 2.0f},
                                                    .shown_when = reflect::when("spring")};
inline constexpr reflect::FieldHints BREAK_FORCE{
    .display_step = 10.0f, .display_format = "%.0f N", .shown_when = reflect::when("breakable")};
inline constexpr reflect::FieldHints BREAK_TORQUE{
    .display_step = 10.0f, .display_format = "%.0f Nm", .shown_when = reflect::when("breakable")};

[[nodiscard]] constexpr reflect::FieldHints angle_when(float lowest_degrees, float highest_degrees,
                                                       const char* shown_when)
{
    return {.display_range = {lowest_degrees, highest_degrees},
            .angle_degrees = true,
            .shown_when = reflect::when(shown_when)};
}

}
