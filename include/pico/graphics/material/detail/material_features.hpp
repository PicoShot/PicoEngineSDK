#pragma once

#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/texture/builtin_texture.hpp>

namespace pico
{
class TextureLibrary;
}

namespace pico::detail
{

class MaterialValues;

[[nodiscard]] BuiltinTexture default_builtin_texture(const ShaderResource& resource) noexcept;
[[nodiscard]] ShaderFeatureMask resolve_material_features(const ShaderReflection& reflection,
                                                          const MaterialValues& values,
                                                          const TextureLibrary& textures) noexcept;

}
