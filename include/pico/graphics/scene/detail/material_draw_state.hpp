#pragma once

#include <pico/graphics/scene/detail/draw_batches.hpp>

#include <cstdint>

namespace pico
{
class Material;
}

namespace pico::detail
{

struct MaterialDrawState
{
    std::uint32_t object_flags = 0;
    RenderBucket bucket = RenderBucket::OPAQUE;
    bool double_sided = false;
};

struct PbrMaps
{
    bool is_pbr = false;
    bool normal = false;
    bool metallic_roughness = false;
    bool occlusion = false;
};

[[nodiscard]] PbrMaps resolve_pbr_maps(const Material& material) noexcept;
[[nodiscard]] MaterialDrawState resolve_draw_state(const Material& material) noexcept;

}
