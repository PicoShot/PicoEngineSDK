#pragma once

#include <pico/graphics/detail/gpu_transform.hpp>
#include <pico/graphics/mesh/vertex_grid.hpp>
#include <pico/math/types.hpp>

#include <array>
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
inline constexpr std::uint32_t OBJECT_FLAG_NOT_PICKABLE = 64u;
inline constexpr std::uint32_t OBJECT_FLAG_OUTLINED = 128u;
inline constexpr std::uint32_t OBJECT_FLAG_SECONDARY_OUTLINE = 256u;
inline constexpr std::uint32_t OBJECT_FLAG_MOVING = 512u;
inline constexpr std::uint32_t OBJECT_SURFACE_REACH_SHIFT = 10u;
inline constexpr std::uint32_t OBJECT_FLAG_ANIMATED_SURFACE = 1u << 26u;
inline constexpr std::uint32_t OBJECT_RENDER_LAYER_SHIFT = 27u;

inline constexpr std::uint32_t SCREEN_EFFECT_AMBIENT_OCCLUSION = 1u;
inline constexpr std::uint32_t SCREEN_EFFECT_REFLECTIONS = 2u;
inline constexpr std::uint32_t SCREEN_EFFECT_INDIRECT_DIFFUSE = 4u;
inline constexpr std::uint32_t SCREEN_EFFECT_VOXEL_CONES = 8u;
inline constexpr std::uint32_t SCREEN_EFFECT_VOLUMETRIC_FOG = 16u;
inline constexpr std::uint32_t SCREEN_EFFECT_TEMPORAL_RESOLVE = 32u;
inline constexpr std::uint32_t SCREEN_EFFECT_DISTANCE_HAZE = 64u;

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
    std::uint32_t shadow_cascade_count = 0;
    float shadow_distance = 0.0f;
    std::uint32_t screen_effects = 0;
    std::array<std::uint32_t, 3> padding{};
};

struct GpuObjectData
{
    GpuTransform world;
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
    VertexGrid grid;
};

struct GpuDrawTemplate
{
    std::uint32_t index_count = 0;
    std::uint32_t first_index = 0;
    std::uint32_t first_instance = 0;
    std::uint32_t fills_backward = 0;
    std::uint32_t room = 0;
    std::uint32_t first_part = 0;
    std::uint32_t part_count = 0;
    Vec3 center{0.0f};
    Vec3 extent{0.0f};
};

struct GpuFirstTriangles
{
    std::uint32_t even_level = 0;
    std::uint32_t odd_level = 0;
};

struct GpuSplitObject
{
    std::uint32_t packed_object = 0;
    std::uint32_t command = 0;
    std::uint32_t list = 0;
    std::array<std::uint32_t, 2> parts{};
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
    float cloud_shadow_strength = 0.0f;
    std::uint32_t padding0 = 0;
    std::uint32_t padding1 = 0;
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

inline constexpr std::uint32_t SUN_SHADOW_ATLAS = 0;
inline constexpr std::uint32_t SUN_SHADOW_FIRST_FAR_MAP = 1;

struct GpuShadowCascade
{
    Mat4 view_projection{1.0f};
    Vec4 bounds{0.0f, 0.0f, 0.5f, 0.5f};
    Vec4 moving_bounds{0.0f};
    float texel_size = 0.0f;
    float normal_bias = 0.0f;
    float depth_bias = 0.0f;
    float depth_range = 1.0f;
    std::uint32_t map = SUN_SHADOW_ATLAS;
    float softness = 0.0f;
    std::uint32_t padding0 = 0;
    std::uint32_t padding1 = 0;
};

struct GpuLocalShadow
{
    Mat4 view_projection{1.0f};
    Vec4 atlas_bounds{0.0f, 0.0f, 0.25f, 0.25f};
    float texel_size_at_unit_dist = 0.0f;
    float normal_bias = 0.0f;
    float depth_bias = 0.0f;
    float strength = 1.0f;
};

inline constexpr std::uint32_t SHADOW_VIEW_PERSPECTIVE = 1u;
inline constexpr std::uint32_t SHADOW_VIEW_ONLY_STILL = 2u;
inline constexpr std::uint32_t SHADOW_VIEW_ONLY_MOVING = 4u;
inline constexpr std::uint32_t SHADOW_VIEW_CAMERA_LOD = 8u;

struct GpuShadowView
{
    Mat4 view_projection{1.0f};
    Vec4 seen_from{0.0f, 1.0f, 0.0f, 0.0f};
    float texel_size = 0.0f;
    std::uint32_t flags = 0;
    std::uint32_t caster_layers = 0;
    std::uint32_t receiver_area = 0;
};

inline constexpr std::uint32_t MAX_REFLECTION_PROBES = 128;

struct GpuReflectionProbe
{
    std::array<Vec4, 3> box_from_world{};
    Vec3 half_extent{1.0f};
    float inverse_fade_distance = 0.0f;
    Vec3 captured_from{0.0f};
    std::uint32_t cubemap = 0;
    Vec3 previous_captured_from{0.0f};
    std::uint32_t previous_cubemap = 0;
    float intensity = 1.0f;
    float opacity = 1.0f;
    float previous_weight = 0.0f;
    float roughest_mip = 0.0f;
    float previous_roughest_mip = 0.0f;
    std::array<std::uint32_t, 3> padding{};
};

static_assert(sizeof(GpuViewData) == 400);
static_assert(sizeof(GpuObjectData) == 64);
static_assert(sizeof(GpuMeshData) == 112);
static_assert(sizeof(GpuDrawTemplate) == 52);
static_assert(sizeof(GpuDrawCommand) == 20);
static_assert(sizeof(GpuDirectionalLight) == 48);
static_assert(sizeof(GpuLocalLight) == 64);
static_assert(sizeof(GpuShadowCascade) == 128);
static_assert(sizeof(GpuLocalShadow) == 96);
static_assert(sizeof(GpuShadowView) == 96);
static_assert(sizeof(GpuReflectionProbe) == 128);

}
