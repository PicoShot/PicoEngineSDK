#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/shadow_settings.hpp>

#include <cstdint>

namespace pico
{

class Renderer;

struct GraphicsQuality
{
    TextureSize texture_size = TextureSize::UNLIMITED;
    TextureFiltering texture_filtering = TextureFiltering::X16;
    bool shadows = true;
    ShadowResolution shadow_resolution = ShadowResolution::SIZE_2048;
    ShadowCascades shadow_cascades = ShadowCascades::FOUR;
    ShadowFiltering shadow_filtering = ShadowFiltering::STANDARD;
    LocalShadowResolution local_shadow_resolution = LocalShadowResolution::SIZE_1024;
    std::uint32_t max_shadow_distance = UNLIMITED_SHADOW_DISTANCE;
    bool contact_shadows = true;
    AmbientOcclusionQuality ambient_occlusion = AmbientOcclusionQuality::MEDIUM;
    IndirectLightQuality indirect_light = IndirectLightQuality::MEDIUM;
    ReflectionQuality reflections = ReflectionQuality::MEDIUM;
    CloudQuality clouds = CloudQuality::HIGH;
    ReflectionProbeSize max_reflection_probe_size = ReflectionProbeSize::SIZE_512;
    TerrainQuality terrain = TerrainQuality::HIGH;
    VegetationDistance vegetation_distance = VegetationDistance::HIGH;
    GrassQuality grass = GrassQuality::HIGH;

    bool operator==(const GraphicsQuality&) const = default;
};

[[nodiscard]] PICO_API ShadowSettings shadow_settings_for(const GraphicsQuality& quality) noexcept;

PICO_API void apply_graphics_quality(Renderer& renderer, const GraphicsQuality& quality);

}
