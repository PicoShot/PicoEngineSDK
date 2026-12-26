#pragma once

#include <pico/audio/audio_buses.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <map>
#include <string_view>

namespace pico
{

class FileSystem;

struct PlayerAudioChoice
{
    std::map<AudioBusId, float> volumes;

    bool operator==(const PlayerAudioChoice&) const = default;
};

[[nodiscard]] PICO_API Result<PlayerAudioChoice> load_audio_choice(const FileSystem& files, std::string_view path);
[[nodiscard]] PICO_API Result<> save_audio_choice(FileSystem& files, std::string_view path,
                                                  const PlayerAudioChoice& choice);

}
