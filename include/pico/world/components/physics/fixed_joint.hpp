#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/joint_hints.hpp>
#include <pico/world/entity.hpp>

namespace pico
{

struct FixedJoint
{
    bool enabled = true;
    Entity connected;
    bool collide_connected = false;
    bool breakable = false;
    float break_force = 5000.0f;
    float break_torque = 5000.0f;

    bool operator==(const FixedJoint&) const = default;
};

constexpr auto describe(reflect::TypeTag<FixedJoint>)
{
    return reflect::type<FixedJoint>(
        "FixedJoint",
        {.display_name = "Fixed Joint", .category = component_categories::PHYSICS, .remembered_with_transform = true},
        reflect::field<&FixedJoint::enabled>("enabled"),
        reflect::field<&FixedJoint::connected>("connected", joint_hints::CONNECTED),
        reflect::field<&FixedJoint::collide_connected>("collide_connected", joint_hints::COLLIDE_CONNECTED),
        reflect::field<&FixedJoint::breakable>("breakable"),
        reflect::field<&FixedJoint::break_force>("break_force", joint_hints::BREAK_FORCE),
        reflect::field<&FixedJoint::break_torque>("break_torque", joint_hints::BREAK_TORQUE));
}

}
