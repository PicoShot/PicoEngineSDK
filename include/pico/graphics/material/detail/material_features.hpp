#pragma once

#include <pico/graphics/material/detail/material_values.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/texture/builtin_texture.hpp>

#include <cstddef>

namespace pico
{
class TextureLibrary;
}

namespace pico::detail
{

[[nodiscard]] BuiltinTexture default_builtin_texture(const ShaderResource& resource) noexcept;
[[nodiscard]] bool uniform_differs_from_default(const MaterialValues& values, std::size_t index) noexcept;

template <class TextureDiffers>
[[nodiscard]] ShaderFeatureMask resolve_features(const ShaderReflection& reflection, const MaterialValues& values,
                                                 TextureDiffers&& texture_differs)
{
    const auto& block = values.block();
    ShaderFeatureMask features = 0;
    for (std::size_t i = 0; i < block.uniforms.size(); ++i)
    {
        const auto bit = reflection.feature_bit(block.uniforms[i].feature);
        if (bit && !(features & *bit) && uniform_differs_from_default(values, i))
        {
            features |= *bit;
        }
    }
    for (std::size_t i = 0; i < block.resources.size(); ++i)
    {
        const auto bit = reflection.feature_bit(block.resources[i].feature);
        if (bit && !(features & *bit) && texture_differs(i))
        {
            features |= *bit;
        }
    }
    return features;
}

[[nodiscard]] ShaderFeatureMask resolve_material_features(const ShaderReflection& reflection,
                                                          const MaterialValues& values,
                                                          const TextureLibrary& textures) noexcept;

}
