#pragma once

#include <pico/audio/sound.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <string_view>

namespace pico
{

class FileSystem;

namespace reflect
{
struct TypeInfo;
}

[[nodiscard]] PICO_API const reflect::TypeInfo& sound_settings_type();
[[nodiscard]] PICO_API const reflect::TypeInfo& sound_variation_type();
[[nodiscard]] PICO_API Result<Sound> read_sound(const FileSystem& files, std::string_view virtual_path);
[[nodiscard]] PICO_API Result<> write_sound(FileSystem& files, std::string_view virtual_path, const Sound& sound);

}
