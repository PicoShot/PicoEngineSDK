#pragma once

#include <pico/audio/audio_buses.hpp>
#include <pico/core/api.hpp>
#include <pico/physics/collision_layers.hpp>

namespace pico
{

class Audio;

struct ProjectAudioSettings
{
    AudioBuses buses;
    LayerMask blocking_layers;
    bool mute_when_minimized = true;

    bool operator==(const ProjectAudioSettings&) const = default;
};

PICO_API void apply_project_audio_settings(Audio& audio, const ProjectAudioSettings& settings);

}
