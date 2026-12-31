#pragma once

#include <pico/graphics/material/detail/material_values.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>

#include <cstddef>

namespace pico
{
class TextureLibrary;
}

namespace pico::detail
{

[[nodiscard]] bool uniform_differs_from_default(const MaterialValues& values, std::size_t index) noexcept;

template <class TextureDiffers>
[[nodiscard]] ShaderFeatureMask resolve_features(const MaterialValues& values, TextureDiffers&& texture_differs)
{
    const auto& block = values.block();
    ShaderFeatureMask features = 0;
    for (std::size_t i = 0; i < block.uniforms.size(); ++i)
    {
        const auto feature = block.uniforms[i].feature_mask;
        if ((feature & ~features) != 0 && uniform_differs_from_default(values, i))
        {
            features |= feature;
        }
    }
    for (std::size_t i = 0; i < block.resources.size(); ++i)
    {
        const auto feature = block.resources[i].feature_mask;
        if ((feature & ~features) != 0 && texture_differs(i))
        {
            features |= feature;
        }
    }
    return features;
}

[[nodiscard]] ShaderFeatureMask resolve_material_features(const MaterialValues& values,
                                                          const TextureLibrary& textures) noexcept;

}
