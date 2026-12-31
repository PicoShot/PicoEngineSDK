#pragma once

#include <pico/math/types.hpp>
#include <pico/terrain/terrain_ground.hpp>
#include <pico/terrain/terrain_layout.hpp>

#include <cstdint>

namespace pico::detail
{

inline constexpr std::uint32_t MAX_TERRAINS = 4;

struct GpuTerrain
{
    Vec3 origin{0.0f};
    float spacing = 1.0f;
    float height_range = 0.0f;
    std::uint32_t tiles_x = 0;
    std::uint32_t tiles_z = 0;
    std::uint32_t first_node = 0;
    std::uint32_t object = 0;
    std::uint32_t heights = 0;
    std::uint32_t ground = 0;
    std::uint32_t normals = 0;
};

inline constexpr std::uint32_t TERRAIN_NODE_PAGE_MASK = 0xFFFFu;
inline constexpr std::uint32_t TERRAIN_NODE_HAS_PAGE = 1u << 16u;
inline constexpr std::uint32_t TERRAIN_NODE_HAS_CHILDREN = 1u << 17u;
inline constexpr std::uint32_t TERRAIN_NODE_HAS_PARENT = 1u << 18u;
inline constexpr std::uint32_t TERRAIN_NODE_HAS_HOLES = 1u << 19u;
inline constexpr std::uint32_t TERRAIN_NODE_FINEST_LEVEL_SHIFT = 20u;
inline constexpr std::uint32_t TERRAIN_NODE_COARSEST_LEVEL_SHIFT = 23u;

[[nodiscard]] constexpr std::uint32_t pack_terrain_page(std::uint32_t terrain, const TerrainTileId& tile) noexcept
{
    return terrain | tile.level << 2u | tile.x << 5u | tile.z << 11u;
}

struct GpuTerrainNode
{
    std::uint32_t page_and_flags = 0;
    std::uint32_t sample_range = 0;
    float error = 0.0f;
};

inline constexpr std::uint32_t TERRAIN_LAYER_HAS_MATERIAL = 1u;
inline constexpr std::uint32_t TERRAIN_LAYER_HAS_NORMAL_MAP = 1u << 1u;
inline constexpr std::uint32_t TERRAIN_LAYER_HAS_METALLIC_ROUGHNESS_MAP = 1u << 2u;
inline constexpr std::uint32_t TERRAIN_LAYER_HAS_OCCLUSION_MAP = 1u << 3u;
inline constexpr std::uint32_t TERRAIN_LAYER_HAS_HEIGHT_MAP = 1u << 4u;
inline constexpr std::uint32_t TERRAIN_LAYER_PROJECTS_ON_CLIFFS = 1u << 5u;

struct GpuTerrainLayer
{
    std::uint32_t material = 0;
    std::uint32_t flags = 0;
    float repeats_per_metre = 1.0f;
    float blend_sharpness = 0.0f;
    std::uint32_t height_map = 0;
    float patch_strength = 0.0f;
    float patches_per_metre = 1.0f;
    float relief = 0.0f;

    bool operator==(const GpuTerrainLayer&) const = default;
};

inline constexpr std::uint32_t TERRAIN_PATCH_HAS_HOLES = 1u;

struct GpuTerrainPatch
{
    std::uint32_t sample_range = 0;
    std::uint32_t flags = 0;
};

struct GpuTerrainPageUpload
{
    std::uint32_t page = 0;
    std::uint32_t first_height = 0;
    std::uint32_t first_ground = 0;
    std::uint32_t first_normal = 0;
    std::uint32_t has_normals = 0;
    float slope_scale = 0.0f;
};

static_assert(sizeof(GpuTerrain) == 48);
static_assert(sizeof(GpuTerrainNode) == 12);
static_assert(sizeof(GpuTerrainLayer) == 32);
static_assert(sizeof(GpuTerrainPatch) == 8);
static_assert(sizeof(GpuTerrainPageUpload) == 24);

}
