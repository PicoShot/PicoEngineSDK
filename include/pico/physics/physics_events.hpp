#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <span>

namespace pico
{

struct TriggerEvent
{
    Entity trigger;
    Entity body;
};

struct ContactEvent
{
    Entity body_a;
    Entity body_b;
};

struct ImpactEvent
{
    Entity body_a;
    Entity body_b;
    Entity collider_a;
    Entity collider_b;
    Vec3 point{0.0f};
    Vec3 normal{0.0f};
    float speed = 0.0f;
};

struct PhysicsEvents
{
    std::span<const TriggerEvent> triggers_entered;
    std::span<const TriggerEvent> triggers_exited;
    std::span<const ContactEvent> contacts_began;
    std::span<const ContactEvent> contacts_ended;
    std::span<const ImpactEvent> impacts;
};

}
