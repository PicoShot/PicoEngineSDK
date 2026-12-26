#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/audio/audio_buses.hpp>
#include <pico/core/api.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

namespace detail
{
class BusControl;
class Mixer;
class PlayingSounds;
}

struct BusLevel
{
    float left = 0.0f;
    float right = 0.0f;
};

enum class SoundStatus : std::uint8_t
{
    LOADING,
    HEARD,
    PAUSED,
    MUTED,
    OUT_OF_RANGE,
    TOO_QUIET,
    LEFT_OUT,
};

struct PlayingSoundInfo
{
    AssetId sound;
    AudioBusId bus;
    SoundStatus status = SoundStatus::LOADING;
    float volume = 0.0f;
    bool blocked = false;
};

class PICO_API AudioMonitor
{
public:
    AudioMonitor(detail::BusControl& buses, detail::Mixer& mixer, detail::PlayingSounds& sounds) noexcept
        : buses_(buses), mixer_(mixer), sounds_(sounds)
    {
    }

    [[nodiscard]] BusLevel take_level(AudioBusId bus);
    [[nodiscard]] float take_limiter_gain();
    [[nodiscard]] std::vector<PlayingSoundInfo> playing_sounds() const;

    [[nodiscard]] bool muted(AudioBusId bus) const;
    void set_muted(AudioBusId bus, bool muted);
    [[nodiscard]] bool soloed(AudioBusId bus) const;
    void set_soloed(AudioBusId bus, bool soloed);
    void clear_mutes();

private:
    detail::BusControl& buses_;
    detail::Mixer& mixer_;
    detail::PlayingSounds& sounds_;
};

}
