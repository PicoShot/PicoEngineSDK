#pragma once

#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/world/components/component_categories.hpp>

#include <cstdint>

namespace pico
{

enum class BodyMotion : std::uint8_t
{
    DYNAMIC,
    KINEMATIC,
    STATIC,
};

enum class BodyRotation : std::uint8_t
{
    FREE,
    AROUND_X,
    AROUND_Y,
    AROUND_Z,
    LOCKED,
};

struct AxisLocks
{
    bool x = false;
    bool y = false;
    bool z = false;

    [[nodiscard]] constexpr bool any() const noexcept { return x || y || z; }
    bool operator==(const AxisLocks&) const = default;
};

struct RigidBody
{
    bool enabled = true;
    BodyMotion motion = BodyMotion::DYNAMIC;
    bool override_mass = false;
    float mass = 1.0f;
    bool override_center_of_mass = false;
    Vec3 center_of_mass{0.0f};
    Vec3 inertia_scale{1.0f};
    float gravity_scale = 1.0f;
    float linear_damping = 0.0f;
    float angular_damping = 0.05f;
    AxisLocks lock_position;
    BodyRotation rotation = BodyRotation::FREE;
    bool fast_moving = false;
    bool can_sleep = true;

    bool operator==(const RigidBody&) const = default;
};

constexpr auto describe(reflect::TypeTag<BodyMotion>)
{
    return reflect::enumeration<BodyMotion>(
        "BodyMotion",
        {{BodyMotion::DYNAMIC, "Dynamic"}, {BodyMotion::KINEMATIC, "Kinematic"}, {BodyMotion::STATIC, "Static"}});
}

constexpr auto describe(reflect::TypeTag<BodyRotation>)
{
    return reflect::enumeration<BodyRotation>("BodyRotation", {{BodyRotation::FREE, "Free"},
                                                               {BodyRotation::AROUND_X, "Only Around X"},
                                                               {BodyRotation::AROUND_Y, "Only Around Y"},
                                                               {BodyRotation::AROUND_Z, "Only Around Z"},
                                                               {BodyRotation::LOCKED, "Locked"}});
}

constexpr auto describe(reflect::TypeTag<AxisLocks>)
{
    return reflect::type<AxisLocks>("AxisLocks", {.display_name = "Axis Locks"}, reflect::field<&AxisLocks::x>("x"),
                                    reflect::field<&AxisLocks::y>("y"), reflect::field<&AxisLocks::z>("z"));
}

constexpr auto describe(reflect::TypeTag<RigidBody>)
{
    constexpr auto WHEN_DYNAMIC = reflect::when("motion", BodyMotion::DYNAMIC);
    return reflect::type<RigidBody>(
        "RigidBody", {.display_name = "Rigid Body", .category = component_categories::PHYSICS},
        reflect::field<&RigidBody::enabled>("enabled"), reflect::field<&RigidBody::motion>("motion"),
        reflect::field<&RigidBody::override_mass>("override_mass", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::mass>(
            "mass", {.display_step = 0.1f, .display_format = "%.3f kg", .shown_when = reflect::when("override_mass")}),
        reflect::field<&RigidBody::override_center_of_mass>("override_center_of_mass", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::center_of_mass>("center_of_mass",
                                                   {.display_step = 0.01f,
                                                    .display_format = "%.3f m",
                                                    .shown_when = reflect::when("override_center_of_mass")}),
        reflect::field<&RigidBody::inertia_scale>("inertia_scale", {.display_step = 0.01f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::gravity_scale>(
            "gravity_scale", {.display_range = {-10.0f, 10.0f}, .display_step = 0.05f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::linear_damping>(
            "linear_damping", {.display_range = {0.0f, 10.0f}, .display_step = 0.01f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::angular_damping>(
            "angular_damping", {.display_range = {0.0f, 10.0f}, .display_step = 0.01f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::lock_position>("lock_position", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::rotation>("rotation", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::fast_moving>("fast_moving", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::can_sleep>("can_sleep", {.shown_when = WHEN_DYNAMIC}));
}

}
