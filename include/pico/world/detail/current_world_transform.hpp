#pragma once

#include <pico/math/types.hpp>

#include <entt/entity/registry.hpp>

namespace pico::detail
{

[[nodiscard]] Mat4 current_world_matrix(const entt::registry& registry, entt::entity entity);
[[nodiscard]] Vec3 current_world_position(const entt::registry& registry, entt::entity entity);
[[nodiscard]] Quat current_world_rotation(const entt::registry& registry, entt::entity entity);

}
