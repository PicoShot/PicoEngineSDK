#pragma once

#include <pico/math/types.hpp>

#include <cstdint>
#include <limits>

namespace pico::detail
{

inline constexpr std::uint32_t NO_BATCH = std::numeric_limits<std::uint32_t>::max();

inline constexpr std::uint32_t OBJECT_ALPHA_MASK_BITS = 3u;
inline constexpr std::uint32_t OBJECT_ALPHA_OPAQUE = 0u;
inline constexpr std::uint32_t OBJECT_ALPHA_MASK = 1u;
inline constexpr std::uint32_t OBJECT_ALPHA_DITHERED = 2u;
inline constexpr std::uint32_t OBJECT_ALPHA_BLEND = 3u;
inline constexpr std::uint32_t OBJECT_FLAG_DOUBLE_SIDED = 4u;
inline constexpr std::uint32_t OBJECT_FLAG_HAS_PBR_SURFACE = 8u;
inline constexpr std::uint32_t OBJECT_FLAG_SAMPLES_PBR_NORMAL_MAP = 16u;
inline constexpr std::uint32_t OBJECT_FLAG_SAMPLES_PBR_METALLIC_ROUGHNESS_MAP = 32u;
inline constexpr std::uint32_t OBJECT_FLAG_NOT_PICKABLE = 64u;
inline constexpr std::uint32_t OBJECT_FLAG_OUTLINED = 128u;
inline constexpr std::uint32_t OBJECT_RENDER_LAYER_SHIFT = 24u;

struct GpuViewData
{
    Mat4 view;
    Mat4 projection;
    Mat4 view_projection;
    Mat4 prev_view_projection;
    Mat4 unjittered_view_projection;
    Vec4 position;
    Vec4 viewport;
    Vec4 jitter;
    std::uint32_t debug_mode = 0;
    std::uint32_t layer_mask = 0;
    std::uint32_t padding1 = 0;
    std::uint32_t padding2 = 0;
};

struct GpuObjectData
{
    Mat4 world;
    Mat4 prev_world;
    std::uint32_t material = 0;
    std::uint32_t mesh = 0;
    std::uint32_t batch = NO_BATCH;
    std::uint32_t flags = 0;
};

inline constexpr std::uint32_t PICO_OBJECT_LOD_SHIFT = 29u;
inline constexpr std::uint32_t PICO_OBJECT_INDEX_MASK = (1u << PICO_OBJECT_LOD_SHIFT) - 1u;

struct GpuMeshData
{
    std::uint32_t first_index = 0;
    std::uint32_t index_count = 0;
    std::uint32_t first_vertex = 0;
    std::uint32_t lod_count = 1;
    Vec4 bounds_center{0.0f};
    Vec4 bounds_extent{0.0f};
    Vec4 lod_errors_0{0.0f};
    Vec4 lod_errors_1{0.0f};
};

struct GpuDrawCommand
{
    std::uint32_t index_count = 0;
    std::uint32_t instance_count = 0;
    std::uint32_t first_index = 0;
    std::int32_t base_vertex = 0;
    std::uint32_t first_instance = 0;
};

inline constexpr std::uint32_t LOCAL_LIGHT_POINT = 0;
inline constexpr std::uint32_t LOCAL_LIGHT_SPOT = 1;

struct GpuDirectionalLight
{
    Vec3 direction{0.0f, 1.0f, 0.0f};
    float intensity = 0.0f;
    Vec3 color{1.0f, 1.0f, 1.0f};
    std::int32_t shadow_index = -1;
    std::uint32_t layer_mask = 0;
    std::uint32_t padding0 = 0;
    std::uint32_t padding1 = 0;
    std::uint32_t padding2 = 0;
};

struct GpuLocalLight
{
    Vec3 position{0.0f};
    float inv_range = 0.0f;
    Vec3 color{1.0f, 1.0f, 1.0f};
    float intensity = 0.0f;
    Vec3 direction{0.0f, -1.0f, 0.0f};
    float spot_scale = 0.0f;
    float spot_offset = 1.0f;
    std::uint32_t type = LOCAL_LIGHT_POINT;
    std::int32_t shadow_index = -1;
    std::uint32_t layer_mask = 0;
};

struct GpuShadowCascade
{
    Mat4 view_projection{1.0f};
    Vec4 atlas_bounds{0.0f, 0.0f, 0.5f, 0.5f};
    float split_depth = 0.0f;
    float texel_size = 0.0f;
    float normal_bias = 1.5f;
    float depth_bias = 0.0005f;
};

struct GpuLocalShadow
{
    Mat4 view_projection{1.0f};
    Vec4 atlas_bounds{0.0f, 0.0f, 0.25f, 0.25f};
    float texel_size_at_unit_dist = 0.0f;
    float normal_bias = 1.5f;
    float depth_bias = 0.0005f;
    float padding = 0.0f;
};

static_assert(sizeof(GpuViewData) == 384);
static_assert(sizeof(GpuObjectData) == 144);
static_assert(sizeof(GpuMeshData) == 80);
static_assert(sizeof(GpuDrawCommand) == 20);
static_assert(sizeof(GpuDirectionalLight) == 48);
static_assert(sizeof(GpuLocalLight) == 64);
static_assert(sizeof(GpuShadowCascade) == 96);
static_assert(sizeof(GpuLocalShadow) == 96);

}
