#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class TerrainPlantShape : std::uint8_t
{
    NONE,
    CAPSULE,
    MODEL,
};

struct TerrainPlantColliding
{
    TerrainPlantShape shape = TerrainPlantShape::NONE;
    float radius = 0.25f;
    float height = 3.0f;
    AssetRef<PhysicsMaterial> material;

    bool operator==(const TerrainPlantColliding&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainPlantShape>)
{
    using Shape = TerrainPlantShape;
    return reflect::enumeration<Shape>("TerrainPlantShape",
                                       {{Shape::NONE, "None"}, {Shape::CAPSULE, "Capsule"}, {Shape::MODEL, "Model"}});
}

constexpr auto describe(reflect::TypeTag<TerrainPlantColliding>)
{
    using Colliding = TerrainPlantColliding;
    constexpr auto CAPSULE = reflect::when("shape", TerrainPlantShape::CAPSULE);
    return reflect::type<Colliding>(
        "TerrainPlantColliding", {.display_name = "Collision"},
        reflect::field<&Colliding::shape>("shape", {.tooltip = "Capsule is fast and fits trunks. Model collides with "
                                                               "every triangle and fits rocks"}),
        reflect::field<&Colliding::radius>("radius", {.display_range = {0.01f, 20.0f},
                                                      .display_step = 0.01f,
                                                      .display_format = "%.2f m",
                                                      .shown_when = CAPSULE}),
        reflect::field<&Colliding::height>(
            "height",
            {.display_range = {0.1f, 100.0f}, .display_step = 0.1f, .display_format = "%.1f m", .shown_when = CAPSULE}),
        reflect::field<&Colliding::material>("material"));
}

}
