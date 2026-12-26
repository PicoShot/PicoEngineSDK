#pragma once

#include <pico/core/api.hpp>
#include <pico/physics/collision_mesh.hpp>
#include <pico/world/components/physics/mesh_collider.hpp>
#include <pico/world/entity.hpp>

#include <vector>

namespace pico
{

[[nodiscard]] PICO_API CollisionMeshRef find_collision_mesh(const Entity& entity);
[[nodiscard]] PICO_API bool collides_as_convex(const Entity& entity);

PICO_API std::vector<Entity> add_mesh_colliders(Entity root, const MeshCollider& settings = {});

}
