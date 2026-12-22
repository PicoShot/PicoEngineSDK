#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/shader/shader_reflection.hpp>
#include <pico/graphics/texture_format.hpp>

#include <optional>
#include <string_view>

namespace pico
{

[[nodiscard]] PICO_API std::optional<std::string_view> describe_texture_usage_mismatch(ShaderTextureUsage expected,
                                                                                       TextureFormat format) noexcept;

}
