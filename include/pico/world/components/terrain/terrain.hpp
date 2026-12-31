#pragma once

#include <pico/assets/asset_ref.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/reflection/describe.hpp>
#include <pico/terrain/loaded_terrain.hpp>
#include <pico/world/components/component_categories.hpp>
#include <pico/world/components/physics/collider_hints.hpp>

namespace pico
{

struct TerrainColliding
{
    bool enabled = true;
    CollisionLayer layer;
    bool report_contacts = false;
    bool everywhere = false;
    float distance = 512.0f;
    float plant_distance = 64.0f;

    bool operator==(const TerrainColliding&) const = default;
};

constexpr auto describe(reflect::TypeTag<TerrainColliding>)
{
    using Colliding = TerrainColliding;
    return reflect::type<Colliding>(
        "TerrainColliding", {.display_name = "Collision"}, reflect::field<&Colliding::enabled>("enabled"),
        reflect::field<&Colliding::layer>("layer", {.shown_when = reflect::when("enabled")}),
        reflect::field<&Colliding::report_contacts>("report_contacts",
                                                    {.tooltip = collider_hints::REPORT_CONTACTS_TOOLTIP}),
        reflect::field<&Colliding::everywhere>(
            "everywhere", {.tooltip = "Keeps the whole terrain solid. Uses about 0.2 MB of memory for each 128 x 128 "
                                      "samples, so use it only for small terrains"}),
        reflect::field<&Colliding::distance>(
            "distance", {.display_range = {32.0f, 2048.0f},
                         .display_step = 1.0f,
                         .display_format = "%.0f m",
                         .shown_when = reflect::when_not("everywhere"),
                         .tooltip = "How far from cameras physics raycasts can hit the ground. The ground under "
                                    "moving bodies is always solid"}),
        reflect::field<&Colliding::plant_distance>(
            "plant_distance", {.display_range = {0.0f, 512.0f},
                               .display_step = 1.0f,
                               .display_format = "%.0f m",
                               .shown_when = reflect::when_not("everywhere"),
                               .tooltip = "How far from cameras physics raycasts can hit plants with collision. Plants "
                                          "near moving bodies are always solid"}));
}

struct Terrain
{
    bool enabled = true;
    AssetRef<TerrainDocument> asset;
    TerrainRef data;
    bool cast_shadows = true;
    RenderLayer layer{};
    TerrainColliding collision;
};

constexpr auto describe(reflect::TypeTag<Terrain>)
{
    return reflect::type<Terrain>(
        "Terrain", {.display_name = "Terrain", .category = component_categories::ENVIRONMENT},
        reflect::field<&Terrain::enabled>("enabled"), reflect::field<&Terrain::asset>("asset"),
        reflect::field<&Terrain::cast_shadows>("cast_shadows"), reflect::field<&Terrain::collision>("collision"));
}

}
