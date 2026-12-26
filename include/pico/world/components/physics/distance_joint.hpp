#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/joint_hints.hpp>
#include <pico/world/entity.hpp>

#include <cstdint>

namespace pico
{

enum class DistanceJointMode : std::uint8_t
{
    SPRING,
    ROPE,
    ROD,
};

struct DistanceJoint
{
    bool enabled = true;
    Entity connected;
    Vec3 anchor{0.0f};
    Vec3 connected_anchor{0.0f};
    DistanceJointMode mode = DistanceJointMode::SPRING;
    bool automatic_length = true;
    float length = 1.0f;
    float spring_frequency = 2.0f;
    float spring_damping = 0.3f;
    bool collide_connected = true;
    bool breakable = false;
    float break_force = 5000.0f;

    bool operator==(const DistanceJoint&) const = default;
};

constexpr auto describe(reflect::TypeTag<DistanceJointMode>)
{
    return reflect::enumeration<DistanceJointMode>(
        "DistanceJointMode",
        {{DistanceJointMode::SPRING, "Spring"}, {DistanceJointMode::ROPE, "Rope"}, {DistanceJointMode::ROD, "Rod"}});
}

constexpr auto describe(reflect::TypeTag<DistanceJoint>)
{
    constexpr auto WHEN_SPRING = reflect::when("mode", DistanceJointMode::SPRING);
    return reflect::type<DistanceJoint>(
        "DistanceJoint",
        {.display_name = "Distance Joint",
         .category = component_categories::PHYSICS,
         .remembered_with_transform = true},
        reflect::field<&DistanceJoint::enabled>("enabled"),
        reflect::field<&DistanceJoint::connected>("connected", joint_hints::CONNECTED),
        reflect::field<&DistanceJoint::anchor>("anchor", {.display_step = 0.01f}),
        reflect::field<&DistanceJoint::connected_anchor>("connected_anchor", {.display_step = 0.01f}),
        reflect::field<&DistanceJoint::mode>("mode"),
        reflect::field<&DistanceJoint::automatic_length>("automatic_length"),
        reflect::field<&DistanceJoint::length>(
            "length",
            {.display_step = 0.01f, .display_format = "%.2f m", .shown_when = reflect::when_not("automatic_length")}),
        reflect::field<&DistanceJoint::spring_frequency>(
            "spring_frequency",
            {.display_range = {0.0f, 20.0f}, .display_format = "%.2f Hz", .shown_when = WHEN_SPRING}),
        reflect::field<&DistanceJoint::spring_damping>("spring_damping",
                                                       {.display_range = {0.0f, 2.0f}, .shown_when = WHEN_SPRING}),
        reflect::field<&DistanceJoint::collide_connected>("collide_connected", joint_hints::COLLIDE_CONNECTED),
        reflect::field<&DistanceJoint::breakable>("breakable"),
        reflect::field<&DistanceJoint::break_force>("break_force", joint_hints::BREAK_FORCE));
}

}
