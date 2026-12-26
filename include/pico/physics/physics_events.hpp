#pragma once

#include <pico/math/types.hpp>
#include <pico/world/entity.hpp>

#include <ranges>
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

struct JointBrokeEvent
{
    Entity joint;
    Entity body;
    Entity connected;
};

namespace detail
{
[[nodiscard]] inline auto bodies_of(std::span<const TriggerEvent> events, Entity trigger)
{
    return events | std::views::filter([trigger](const TriggerEvent& event) { return event.trigger == trigger; }) |
           std::views::transform([](const TriggerEvent& event) { return event.body; });
}
[[nodiscard]] inline auto others_of(std::span<const ContactEvent> events, Entity body)
{
    return events |
           std::views::filter([body](const ContactEvent& event)
                              { return event.body_a == body || event.body_b == body; }) |
           std::views::transform([body](const ContactEvent& event)
                                 { return event.body_a == body ? event.body_b : event.body_a; });
}
}

struct PhysicsEvents
{
    std::span<const TriggerEvent> triggers_entered;
    std::span<const TriggerEvent> triggers_exited;
    std::span<const ContactEvent> contacts_began;
    std::span<const ContactEvent> contacts_ended;
    std::span<const ImpactEvent> impacts;
    std::span<const JointBrokeEvent> joints_broken;

    [[nodiscard]] auto entered(Entity trigger) const { return detail::bodies_of(triggers_entered, trigger); }
    [[nodiscard]] auto exited(Entity trigger) const { return detail::bodies_of(triggers_exited, trigger); }
    [[nodiscard]] auto began_touching(Entity body) const { return detail::others_of(contacts_began, body); }
    [[nodiscard]] auto stopped_touching(Entity body) const { return detail::others_of(contacts_ended, body); }
    [[nodiscard]] auto impacts_of(Entity body) const
    {
        return impacts | std::views::filter([body](const ImpactEvent& impact)
                                            { return impact.body_a == body || impact.body_b == body; });
    }
};

}
