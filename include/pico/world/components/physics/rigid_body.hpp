#pragma once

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

struct RigidBody
{
    bool enabled = true;
    BodyMotion motion = BodyMotion::DYNAMIC;
    bool override_mass = false;
    float mass = 1.0f;
    float gravity_scale = 1.0f;
    float linear_damping = 0.0f;
    float angular_damping = 0.05f;
    bool lock_rotation = false;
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

constexpr auto describe(reflect::TypeTag<RigidBody>)
{
    constexpr auto WHEN_DYNAMIC = reflect::when("motion", BodyMotion::DYNAMIC);
    return reflect::type<RigidBody>(
        "RigidBody", {.display_name = "Rigid Body", .category = component_categories::PHYSICS},
        reflect::field<&RigidBody::enabled>("enabled"), reflect::field<&RigidBody::motion>("motion"),
        reflect::field<&RigidBody::override_mass>("override_mass", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::mass>(
            "mass", {.display_step = 0.1f, .display_format = "%.3f kg", .shown_when = reflect::when("override_mass")}),
        reflect::field<&RigidBody::gravity_scale>(
            "gravity_scale", {.display_range = {-10.0f, 10.0f}, .display_step = 0.05f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::linear_damping>(
            "linear_damping", {.display_range = {0.0f, 10.0f}, .display_step = 0.01f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::angular_damping>(
            "angular_damping", {.display_range = {0.0f, 10.0f}, .display_step = 0.01f, .shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::lock_rotation>("lock_rotation", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::fast_moving>("fast_moving", {.shown_when = WHEN_DYNAMIC}),
        reflect::field<&RigidBody::can_sleep>("can_sleep", {.shown_when = WHEN_DYNAMIC}));
}

}
