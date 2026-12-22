#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/settings/render_settings_categories.hpp>
#include <pico/math/types.hpp>
#include <pico/reflection/describe.hpp>

#include <cstdint>

namespace pico
{

inline constexpr std::uint32_t CSM_CASCADE_COUNT = 4;
inline constexpr std::uint32_t CSM_CASCADE_RESOLUTION = 2048;
inline constexpr std::uint32_t CSM_ATLAS_RESOLUTION = CSM_CASCADE_RESOLUTION * 2;

inline constexpr std::uint32_t LOCAL_SHADOW_TILE_RESOLUTION = 1024;
inline constexpr std::uint32_t LOCAL_SHADOW_TILES_PER_ROW = 4;
inline constexpr std::uint32_t MAX_LOCAL_SHADOW_TILES = LOCAL_SHADOW_TILES_PER_ROW * LOCAL_SHADOW_TILES_PER_ROW;
inline constexpr std::uint32_t LOCAL_SHADOW_ATLAS_RESOLUTION =
    LOCAL_SHADOW_TILE_RESOLUTION * LOCAL_SHADOW_TILES_PER_ROW;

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
    float shadow_distance = 80.0f;
    float shadow_bias = 0.0005f;
    float shadow_normal_bias = 1.5f;
    RenderLayerMask layers = DEFAULT_RENDER_LAYERS;
};

struct PointLightDesc
{
    Vec3 position{0.0f};
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 20.0f;
    float range = 10.0f;
    bool cast_shadows = false;
    float shadow_bias = 0.0005f;
    float shadow_normal_bias = 1.5f;
    RenderLayerMask layers = DEFAULT_RENDER_LAYERS;
};

struct SpotLightDesc
{
    Vec3 position{0.0f};
    Vec3 direction{0.0f, -1.0f, 0.0f};
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 30.0f;
    float range = 15.0f;
    float inner_cone_angle = 0.34906585f;
    float outer_cone_angle = 0.61086524f;
    bool cast_shadows = false;
    float shadow_bias = 0.0005f;
    float shadow_normal_bias = 1.5f;
    RenderLayerMask layers = DEFAULT_RENDER_LAYERS;
};

struct AmbientLight
{
    Vec3 sky_color{0.20f, 0.28f, 0.42f};
    Vec3 ground_color{0.10f, 0.08f, 0.07f};
    float intensity = 0.35f;
    bool operator==(const AmbientLight&) const = default;
};

struct SkySettings
{
    bool enabled = false;
    Vec3 zenith_color{0.07f, 0.22f, 0.58f};
    Vec3 horizon_color{0.55f, 0.70f, 0.88f};
    Vec3 ground_color{0.11f, 0.10f, 0.09f};
    float intensity = 1.0f;
    float sun_disk_intensity = 12.0f;
    float sun_disk_size = 0.025f;
    bool operator==(const SkySettings&) const = default;
};

constexpr auto describe(reflect::TypeTag<AmbientLight>)
{
    return reflect::type<AmbientLight>(
        "AmbientLight", {.category = render_settings_categories::ENVIRONMENT},
        reflect::field<&AmbientLight::sky_color>("sky_color", {.color = true}),
        reflect::field<&AmbientLight::ground_color>("ground_color", {.color = true}),
        reflect::field<&AmbientLight::intensity>("intensity", {.display_range = {0.0f, 2.0f}}));
}

constexpr auto describe(reflect::TypeTag<SkySettings>)
{
    return reflect::type<SkySettings>(
        "SkySettings", {.display_name = "Sky", .category = render_settings_categories::ENVIRONMENT},
        reflect::field<&SkySettings::enabled>("enabled"),
        reflect::field<&SkySettings::zenith_color>("zenith_color", {.color = true}),
        reflect::field<&SkySettings::horizon_color>("horizon_color", {.color = true}),
        reflect::field<&SkySettings::ground_color>("ground_color", {.color = true}),
        reflect::field<&SkySettings::intensity>("intensity", {.display_range = {0.0f, 4.0f}}),
        reflect::field<&SkySettings::sun_disk_intensity>("sun_disk_intensity", {.display_range = {0.0f, 50.0f}}),
        reflect::field<&SkySettings::sun_disk_size>("sun_disk_size",
                                                    {.display_range = {0.001f, 0.1f}, .display_format = "%.3f"}));
}

}
