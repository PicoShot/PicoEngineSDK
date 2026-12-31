#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/shadows/light_space_view.hpp>
#include <pico/graphics/shadows/shadow_cascades.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>
#include <pico/graphics/shadows/shadow_raster.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstdint>
#include <optional>
#include <span>

namespace pico::detail
{

struct CascadeRegion
{
    Vec3 center{0.0f};
    Vec3 light_direction{0.0f, -1.0f, 0.0f};
    float radius = 0.0f;
    std::uint32_t resolution = 0;
    RenderLayerMask layers = ALL_GAME_LAYERS;
};

class CascadePages
{
public:
    static constexpr std::int32_t PAGES_PER_ROW = 16;

    PICO_API void aim(const CascadeRegion& region) noexcept;
    PICO_API void invalidate(std::span<const ShadowCasterChange> changes) noexcept;
    PICO_API void add_outdated_to(ShadowRasters& rasters, const std::optional<SightLimit>& sight) noexcept;
    void forget() noexcept { valid_rows_.fill(0); }

    [[nodiscard]] PICO_API GpuShadowCascade cascade(float depth_bias, float normal_bias) const noexcept;
    [[nodiscard]] PICO_API bool is_reached_by(const Vec4& sphere) const noexcept;

    [[nodiscard]] const Vec3& light_direction() const noexcept { return region_.light_direction; }
    [[nodiscard]] float texel_size() const noexcept;
    [[nodiscard]] RenderLayerMask layers() const noexcept { return region_.layers; }
    [[nodiscard]] const Mat4& view_projection() const noexcept { return view_projection_; }

private:
    using Rows = std::array<std::uint16_t, PAGES_PER_ROW>;

    struct Block
    {
        std::int32_t left = 0;
        std::int32_t top = 0;
        std::int32_t right = 0;
        std::int32_t bottom = 0;
    };

    [[nodiscard]] Vec2 page_position(const Vec3& point) const noexcept;
    [[nodiscard]] Block pages_under(const Vec4& sphere) const noexcept;
    [[nodiscard]] float page_size() const noexcept;
    void scroll_to(std::int32_t left, std::int32_t top) noexcept;
    void update_matrix() noexcept;
    void invalidate(const ShadowCaster& caster) noexcept;
    [[nodiscard]] Rows missing_pages() const noexcept;
    [[nodiscard]] Rows pages_in(const LightSpaceView& view) const noexcept;
    [[nodiscard]] static Block first_block(const Rows& pages) noexcept;
    [[nodiscard]] static Block enclosing_block(const Rows& pages) noexcept;
    static void remove(Rows& pages, const Block& block) noexcept;
    void add_seen_to(ShadowRasters& rasters, Rows missing) noexcept;
    void add_unseen_to(ShadowRasters& rasters, const Rows& missing) noexcept;
    void draw(ShadowRasters& rasters, const Block& block) noexcept;
    void add_block_to(ShadowRasters& rasters, const Block& block) const;

    CascadeRegion region_;
    LightAxes axes_;
    Mat4 view_projection_{1.0f};
    Rows valid_rows_{};
    std::int32_t left_ = 0;
    std::int32_t top_ = 0;
    std::int32_t storage_left_ = 0;
    std::int32_t storage_top_ = 0;
    float near_depth_ = 0.0f;
    float depth_range_ = 1.0f;
};

}
