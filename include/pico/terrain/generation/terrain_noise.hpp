#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

enum class TerrainNoiseShape : std::uint8_t
{
    HILLS,
    MOUNTAINS,
    PLATEAUS,
    DUNES,
};

struct TerrainNoise
{
    TerrainNoiseShape shape = TerrainNoiseShape::MOUNTAINS;
    std::uint32_t seed = 1;
    float ground_level = 0.0f;
    float height = 160.0f;
    float size = 500.0f;
    float roughness = 0.45f;
    float distortion = 0.3f;
    float edge_falloff = 0.0f;

    bool operator==(const TerrainNoise&) const = default;
};

[[nodiscard]] PICO_API float terrain_noise_height(const TerrainNoise& noise, const Vec2& position,
                                                  const Vec2& terrain_size) noexcept;

constexpr auto describe(reflect::TypeTag<TerrainNoiseShape>)
{
    using enum TerrainNoiseShape;
    return reflect::enumeration<TerrainNoiseShape>(
        "TerrainNoiseShape", {{HILLS, "Hills"}, {MOUNTAINS, "Mountains"}, {PLATEAUS, "Plateaus"}, {DUNES, "Dunes"}});
}

constexpr auto describe(reflect::TypeTag<TerrainNoise>)
{
    using Noise = TerrainNoise;
    return reflect::type<Noise>(
        "TerrainNoise", {.display_name = "Terrain Noise"}, reflect::field<&Noise::shape>("shape"),
        reflect::field<&Noise::seed>("seed", {.tooltip = "Another number makes another landscape"}),
        reflect::field<&Noise::ground_level>("ground_level", {.display_format = "%.1f m"}),
        reflect::field<&Noise::height>("height", {.display_range = {0.0f, 2000.0f}, .display_format = "%.0f m"}),
        reflect::field<&Noise::size>("size", {.display_range = {20.0f, 5000.0f},
                                              .display_format = "%.0f m",
                                              .tooltip = "How far it is from one large hill to the next"}),
        reflect::field<&Noise::roughness>("roughness", {.display_range = {0.0f, 0.7f}}),
        reflect::field<&Noise::distortion>("distortion", {.display_range = {0.0f, 1.0f}}),
        reflect::field<&Noise::edge_falloff>(
            "edge_falloff",
            {.display_range = {0.0f, 1.0f}, .tooltip = "Sinks the ground towards the border, which makes an island"}));
}

}
