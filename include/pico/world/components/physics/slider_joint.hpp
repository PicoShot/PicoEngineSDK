#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/joint_hints.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct SliderJoint
{
    bool enabled = true;
    Entity connected;
    Vec3 axis{1.0f, 0.0f, 0.0f};
    bool limit_position = false;
    float min_position = 0.0f;
    float max_position = 1.0f;
    bool spring = false;
    float spring_position = 0.0f;
    float spring_frequency = 1.0f;
    float spring_damping = 0.7f;
    bool motor = false;
    float motor_speed = 1.0f;
    float motor_force = 20000.0f;
    bool collide_connected = false;
    bool breakable = false;
    float break_force = 5000.0f;
    float break_torque = 5000.0f;

    bool operator==(const SliderJoint&) const = default;
};

constexpr auto describe(reflect::TypeTag<SliderJoint>)
{
    constexpr auto position_when = [](const char* shown_when)
    {
        return reflect::FieldHints{
            .display_step = 0.01f, .display_format = "%.2f m", .shown_when = reflect::when(shown_when)};
    };
    return reflect::type<SliderJoint>(
        "SliderJoint",
        {.display_name = "Slider Joint", .category = component_categories::PHYSICS, .remembered_with_transform = true},
        reflect::field<&SliderJoint::enabled>("enabled"),
        reflect::field<&SliderJoint::connected>("connected", joint_hints::CONNECTED),
        reflect::field<&SliderJoint::axis>("axis", {.display_step = 0.01f}),
        reflect::field<&SliderJoint::limit_position>("limit_position"),
        reflect::field<&SliderJoint::min_position>("min_position", position_when("limit_position")),
        reflect::field<&SliderJoint::max_position>("max_position", position_when("limit_position")),
        reflect::field<&SliderJoint::spring>("spring"),
        reflect::field<&SliderJoint::spring_position>("spring_position", position_when("spring")),
        reflect::field<&SliderJoint::spring_frequency>("spring_frequency", joint_hints::SPRING_FREQUENCY),
        reflect::field<&SliderJoint::spring_damping>("spring_damping", joint_hints::SPRING_DAMPING),
        reflect::field<&SliderJoint::motor>("motor"),
        reflect::field<&SliderJoint::motor_speed>(
            "motor_speed", {.display_step = 0.05f, .display_format = "%.2f m/s", .shown_when = reflect::when("motor")}),
        reflect::field<&SliderJoint::motor_force>(
            "motor_force", {.display_step = 10.0f, .display_format = "%.0f N", .shown_when = reflect::when("motor")}),
        reflect::field<&SliderJoint::collide_connected>("collide_connected", joint_hints::COLLIDE_CONNECTED),
        reflect::field<&SliderJoint::breakable>("breakable"),
        reflect::field<&SliderJoint::break_force>("break_force", joint_hints::BREAK_FORCE),
        reflect::field<&SliderJoint::break_torque>("break_torque", joint_hints::BREAK_TORQUE));
}

}
