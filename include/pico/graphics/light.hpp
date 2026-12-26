#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t MAX_SHADOW_CASCADES = 4;
inline constexpr float DEFAULT_SHADOW_DEPTH_BIAS = 2.0f;
inline constexpr float DEFAULT_SHADOW_NORMAL_BIAS = 1.5f;

inline constexpr float DEFAULT_SUN_SHADOW_DISTANCE = 300.0f;
inline constexpr float SUN_ANGULAR_SIZE = 0.00925f;

inline constexpr std::uint32_t MAX_LOCAL_SHADOW_TILES = 64;

inline constexpr std::uint32_t CLUSTER_GRID_X = 16;
inline constexpr std::uint32_t CLUSTER_GRID_Y = 9;
inline constexpr std::uint32_t CLUSTER_GRID_Z = 24;
inline constexpr std::uint32_t CLUSTER_COUNT = CLUSTER_GRID_X * CLUSTER_GRID_Y * CLUSTER_GRID_Z;
inline constexpr std::uint32_t MAX_LIGHTS_PER_CLUSTER = 128;
inline constexpr float CLUSTER_Z_NEAR = 0.1f;
inline constexpr float CLUSTER_Z_FAR = 250.0f;

struct DirectionalLightDesc
{
    Vec3 direction{0.0f, -1.0f, 0.0f};
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 3.0f;
    bool cast_shadows = true;
    float shadow_distance = DEFAULT_SUN_SHADOW_DISTANCE;
    float angular_size = SUN_ANGULAR_SIZE;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
    RenderLayerMask layers = ALL_GAME_LAYERS;
};

struct PointLightDesc
{
    std::uint64_t id = 0;
    Vec3 position{0.0f};
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 20.0f;
    float range = 10.0f;
    bool cast_shadows = false;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
    RenderLayerMask layers = ALL_GAME_LAYERS;
};

struct SpotLightDesc
{
    std::uint64_t id = 0;
    Vec3 position{0.0f};
    Vec3 direction{0.0f, -1.0f, 0.0f};
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 30.0f;
    float range = 15.0f;
    float inner_cone_angle = 0.34906585f;
    float outer_cone_angle = 0.61086524f;
    bool cast_shadows = false;
    float shadow_depth_bias = DEFAULT_SHADOW_DEPTH_BIAS;
    float shadow_normal_bias = DEFAULT_SHADOW_NORMAL_BIAS;
    RenderLayerMask layers = ALL_GAME_LAYERS;
};

struct AmbientLight
{
    Vec3 sky_color{0.20f, 0.28f, 0.42f};
    Vec3 ground_color{0.10f, 0.08f, 0.07f};
    float intensity = 0.35f;
    bool operator==(const AmbientLight&) const = default;
};

constexpr auto describe(reflect::TypeTag<AmbientLight>)
{
    return reflect::type<AmbientLight>(
        "AmbientLight", {.category = render_settings_categories::ENVIRONMENT},
        reflect::field<&AmbientLight::sky_color>("sky_color", {.color = true}),
        reflect::field<&AmbientLight::ground_color>("ground_color", {.color = true}),
        reflect::field<&AmbientLight::intensity>("intensity", {.display_range = {0.0f, 2.0f}}));
}

}
