#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/joint_hints.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct HingeJoint
{
    bool enabled = true;
    Entity connected;
    Vec3 anchor{0.0f};
    Vec3 axis{0.0f, 1.0f, 0.0f};
    bool limit_angle = false;
    float min_angle = -1.57079633f;
    float max_angle = 1.57079633f;
    bool spring = false;
    float spring_angle = 0.0f;
    float spring_frequency = 1.0f;
    float spring_damping = 0.7f;
    bool motor = false;
    float motor_speed = 3.14159265f;
    float motor_torque = 100.0f;
    bool collide_connected = false;
    bool breakable = false;
    float break_force = 5000.0f;
    float break_torque = 5000.0f;

    bool operator==(const HingeJoint&) const = default;
};

constexpr auto describe(reflect::TypeTag<HingeJoint>)
{
    return reflect::type<HingeJoint>(
        "HingeJoint",
        {.display_name = "Hinge Joint", .category = component_categories::PHYSICS, .remembered_with_transform = true},
        reflect::field<&HingeJoint::enabled>("enabled"),
        reflect::field<&HingeJoint::connected>("connected", joint_hints::CONNECTED),
        reflect::field<&HingeJoint::anchor>("anchor", {.display_step = 0.01f}),
        reflect::field<&HingeJoint::axis>("axis", {.display_step = 0.01f}),
        reflect::field<&HingeJoint::limit_angle>("limit_angle"),
        reflect::field<&HingeJoint::min_angle>("min_angle", joint_hints::angle_when(-178.0f, 178.0f, "limit_angle")),
        reflect::field<&HingeJoint::max_angle>("max_angle", joint_hints::angle_when(-178.0f, 178.0f, "limit_angle")),
        reflect::field<&HingeJoint::spring>("spring"),
        reflect::field<&HingeJoint::spring_angle>("spring_angle", joint_hints::angle_when(-178.0f, 178.0f, "spring")),
        reflect::field<&HingeJoint::spring_frequency>("spring_frequency", joint_hints::SPRING_FREQUENCY),
        reflect::field<&HingeJoint::spring_damping>("spring_damping", joint_hints::SPRING_DAMPING),
        reflect::field<&HingeJoint::motor>("motor"),
        reflect::field<&HingeJoint::motor_speed>("motor_speed", {.display_step = 1.0f,
                                                                 .display_format = "%.0f deg/s",
                                                                 .angle_degrees = true,
                                                                 .shown_when = reflect::when("motor")}),
        reflect::field<&HingeJoint::motor_torque>(
            "motor_torque", {.display_step = 1.0f, .display_format = "%.0f Nm", .shown_when = reflect::when("motor")}),
        reflect::field<&HingeJoint::collide_connected>("collide_connected", joint_hints::COLLIDE_CONNECTED),
        reflect::field<&HingeJoint::breakable>("breakable"),
        reflect::field<&HingeJoint::break_force>("break_force", joint_hints::BREAK_FORCE),
        reflect::field<&HingeJoint::break_torque>("break_torque", joint_hints::BREAK_TORQUE));
}

}
