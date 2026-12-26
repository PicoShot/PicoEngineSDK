#pragma once

#include <pico/physics/physics_events.hpp>
#include <pico/world/entity.hpp>

#include <entt/container/dense_map.hpp>

#include <span>
#include <vector>

namespace pico::detail
{

class TriggerOccupancy
{
public:
    void apply(std::span<const TriggerEvent> entered, std::span<const TriggerEvent> exited);
    void clear() { bodies_.clear(); }

    [[nodiscard]] std::span<const Entity> bodies_in(Entity trigger) const noexcept;

private:
    entt::dense_map<entt::entity, std::vector<Entity>> bodies_;
};

}
