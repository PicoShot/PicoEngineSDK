#pragma once

#include <pico/graphics/vegetation/plant_presser.hpp>
#include <pico/world/world.hpp>

#include <entt/entity/registry.hpp>

#include <vector>

namespace pico
{
struct Wheel;
}

namespace pico::detail
{

class PlantPresserCollector
{
public:
    PlantPresserCollector(World& world, std::vector<PlantPresser>& pressers) noexcept;

    void collect();

private:
    void add_characters();
    void add_bodies();
    void add_part(entt::entity part, const Vec3& axle);
    void add_colliders(entt::entity part, const Mat4& transform);
    void add_wheel(const Wheel& wheel, const Mat4& transform, const Vec3& axle);

    const World& world_;
    const entt::registry& registry_;
    std::vector<PlantPresser>& pressers_;
};

}
