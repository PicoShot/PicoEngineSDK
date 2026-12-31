#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/texture/texture.hpp>

namespace pico
{
class TextureLibrary;
}

namespace pico::detail
{

[[nodiscard]] Result<TextureRef> create_soft_noise_map(TextureLibrary& textures);

}
