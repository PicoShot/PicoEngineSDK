#pragma once

#include <pico/graphics/render_graph/render_graph.hpp>

#include <array>

namespace pico::detail
{

struct VisibleSurfaces
{
    RgTexture color_and_shade;
    RgTexture normal_and_light;
    RgTexture ground_normal_and_metal;
    RgTexture scattering;
    RgTexture emission;
    RgTexture normal_roughness;
    RgTexture depth;

    [[nodiscard]] bool valid() const noexcept { return color_and_shade.valid(); }
    [[nodiscard]] std::array<RgTexture, 5> stored() const noexcept
    {
        return {color_and_shade, normal_and_light, ground_normal_and_metal, scattering, emission};
    }
    void read_by(RgBuilder& builder) const
    {
        if (!valid())
        {
            return;
        }
        for (const auto texture : stored())
        {
            if (texture.valid())
            {
                builder.read(texture);
            }
        }
        builder.read(normal_roughness);
        builder.read(depth);
    }
};

}
