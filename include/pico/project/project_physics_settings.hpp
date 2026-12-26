#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/physics/collision_layers.hpp>

namespace pico
{

class Physics;

struct ProjectPhysicsSettings
{
    Vec3 gravity{0.0f, -9.81f, 0.0f};
    CollisionLayers layers;

    bool operator==(const ProjectPhysicsSettings&) const = default;
};

PICO_API void apply_project_physics_settings(Physics& physics, const ProjectPhysicsSettings& settings);

}
