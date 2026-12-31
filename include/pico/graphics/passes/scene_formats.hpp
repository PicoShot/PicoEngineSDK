#pragma once

#include <pico/graphics/texture_format.hpp>

namespace pico::detail
{

inline constexpr TextureFormat SCENE_COLOR_FORMAT = TextureFormat::R11G11B10_FLOAT;
inline constexpr TextureFormat SCENE_DEPTH_FORMAT = TextureFormat::D32_FLOAT;
inline constexpr TextureFormat SCENE_VELOCITY_FORMAT = TextureFormat::RG16_FLOAT;
inline constexpr TextureFormat SCENE_NORMAL_ROUGHNESS_FORMAT = TextureFormat::RGB10A2_UNORM;
inline constexpr TextureFormat SURFACE_COLOR_FORMAT = TextureFormat::RGBA16_UNORM;
inline constexpr TextureFormat SURFACE_NORMAL_FORMAT = TextureFormat::RGBA16_UNORM;
inline constexpr TextureFormat GROUND_NORMAL_FORMAT = TextureFormat::RGB10A2_UNORM;
inline constexpr TextureFormat SCATTERING_FORMAT = TextureFormat::RGBA16_UNORM;
inline constexpr TextureFormat EMISSION_FORMAT = TextureFormat::R11G11B10_FLOAT;
inline constexpr TextureFormat SURFACE_SLOT_FORMAT = TextureFormat::D16_UNORM;
inline constexpr TextureFormat TRIANGLE_ID_FORMAT = TextureFormat::RG32_UINT;
inline constexpr TextureFormat VIEW_TARGET_FORMAT = TextureFormat::RGBA8_UNORM;
inline constexpr TextureFormat SHADOW_DEPTH_FORMAT = TextureFormat::D16_UNORM;

}
