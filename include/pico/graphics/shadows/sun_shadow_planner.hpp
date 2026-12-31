#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/shadows/cascade_pages.hpp>
#include <pico/graphics/shadows/shadow_cascades.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>
#include <pico/graphics/shadows/shadow_raster.hpp>

#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

inline constexpr std::uint32_t CACHED_CASCADES = 2;

struct SunShadowView
{
    std::uint32_t index = 0;
    Camera camera;
    float aspect = 1.0f;
    ShadowLightSetup light;
    RenderLayerMask casters = ALL_GAME_LAYERS;
    bool only_still_casters = false;
    bool lights_unseen_places = false;
};

struct SunShadowPlan
{
    ShadowRasterRange atlas;
    std::array<ShadowRasterRange, CACHED_CASCADES> far_updates{};
    std::uint32_t far_count = 0;
    CascadeAtlas layout;
};

class SunShadowPlanner
{
public:
    PICO_API void plan(const SunShadowView& view, const ShadowCasters& casters, bool can_cache, ShadowRasters& rasters,
                       std::span<GpuShadowCascade> cascades, SunShadowPlan& plan);
    PICO_API void forget() noexcept;

private:
    struct CachedCascade
    {
        CascadePages pages;
        std::uint32_t frames_behind = 0;
        bool is_used = false;
    };

    [[nodiscard]] static bool is_reached_by_moving_casters(const CascadePages& pages, const ShadowCasters& casters);
    [[nodiscard]] std::uint32_t cascade_to_turn(const Vec3& light_direction, std::uint32_t count) const noexcept;
    void plan_cached(const SunShadowView& view, const ShadowCasters& casters, std::uint32_t first_cached,
                     ShadowRasters& rasters, std::span<GpuShadowCascade> cascades, SunShadowPlan& plan);

    std::array<CachedCascade, CACHED_CASCADES> cached_;
};

[[nodiscard]] PICO_API std::uint32_t first_cached_cascade(const Camera& camera, std::uint32_t cascade_count) noexcept;

}
