#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>

#include <cstdint>

namespace pico::detail
{

struct LocalShadowLight
{
    std::uint64_t id = 0;
    Vec3 position{0.0f};
    Vec3 direction{0.0f, -1.0f, 0.0f};
    float range = 1.0f;
    float outer_cone_angle = 0.0f;
    float depth_bias = 0.0f;
    float normal_bias = 0.0f;
    RenderLayerMask layers = ALL_GAME_LAYERS;
    bool is_point = false;

    [[nodiscard]] std::uint32_t face_count() const noexcept { return is_point ? 6u : 1u; }
};

struct LocalShadowProjection
{
    Mat4 view_projection{1.0f};
    float texel_size_at_unit_distance = 0.0f;
};

[[nodiscard]] PICO_API LocalShadowProjection local_shadow_projection(const LocalShadowLight& light, std::uint32_t face,
                                                                     std::uint32_t tile_size) noexcept;

}
