#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/joint_hints.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct BallJoint
{
    bool enabled = true;
    Entity connected;
    Vec3 anchor{0.0f};
    Vec3 axis{0.0f, 1.0f, 0.0f};
    bool limit_swing = false;
    float max_swing = 0.78539816f;
    bool limit_twist = false;
    float min_twist = -0.78539816f;
    float max_twist = 0.78539816f;
    bool spring = false;
    float spring_frequency = 1.0f;
    float spring_damping = 0.7f;
    float friction = 0.0f;
    bool collide_connected = false;
    bool breakable = false;
    float break_force = 5000.0f;
    float break_torque = 5000.0f;

    bool operator==(const BallJoint&) const = default;
};

constexpr auto describe(reflect::TypeTag<BallJoint>)
{
    return reflect::type<BallJoint>(
        "BallJoint",
        {.display_name = "Ball Joint", .category = component_categories::PHYSICS, .remembered_with_transform = true},
        reflect::field<&BallJoint::enabled>("enabled"),
        reflect::field<&BallJoint::connected>("connected", joint_hints::CONNECTED),
        reflect::field<&BallJoint::anchor>("anchor", {.display_step = 0.01f}),
        reflect::field<&BallJoint::axis>("axis", {.display_step = 0.01f}),
        reflect::field<&BallJoint::limit_swing>("limit_swing"),
        reflect::field<&BallJoint::max_swing>("max_swing", joint_hints::angle_when(0.0f, 90.0f, "limit_swing")),
        reflect::field<&BallJoint::limit_twist>("limit_twist"),
        reflect::field<&BallJoint::min_twist>("min_twist", joint_hints::angle_when(-178.0f, 178.0f, "limit_twist")),
        reflect::field<&BallJoint::max_twist>("max_twist", joint_hints::angle_when(-178.0f, 178.0f, "limit_twist")),
        reflect::field<&BallJoint::spring>("spring"),
        reflect::field<&BallJoint::spring_frequency>("spring_frequency", joint_hints::SPRING_FREQUENCY),
        reflect::field<&BallJoint::spring_damping>("spring_damping", joint_hints::SPRING_DAMPING),
        reflect::field<&BallJoint::friction>("friction", {.display_step = 0.1f, .display_format = "%.1f Nm"}),
        reflect::field<&BallJoint::collide_connected>("collide_connected", joint_hints::COLLIDE_CONNECTED),
        reflect::field<&BallJoint::breakable>("breakable"),
        reflect::field<&BallJoint::break_force>("break_force", joint_hints::BREAK_FORCE),
        reflect::field<&BallJoint::break_torque>("break_torque", joint_hints::BREAK_TORQUE));
}

}
