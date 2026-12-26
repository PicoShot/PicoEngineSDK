#pragma once

#include <pico/audio/audio_clip.hpp>
#include <pico/audio/compressed_audio.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <cstddef>
#include <string_view>
#include <vector>

namespace pico
{

inline constexpr std::string_view COOKED_AUDIO_EXTENSION = ".paudio";

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const AudioClip& clip);
[[nodiscard]] PICO_API std::vector<std::byte> serialize(const AudioClip& clip, const CompressedAudio& compressed);
[[nodiscard]] PICO_API Result<AudioClip> read_audio_clip(File file);

}
