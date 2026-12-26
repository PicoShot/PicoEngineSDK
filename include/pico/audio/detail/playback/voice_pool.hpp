#pragma once

#include <pico/audio/detail/mixer/mix_messages.hpp>

#include <array>
#include <cstdint>
#include <memory>
#include <optional>

namespace pico::detail
{

class AudioStream;
class Mixer;
class StreamThread;

struct VoiceRequest
{
    std::shared_ptr<const AudioClip> clip;
    std::uint64_t first_frame = 0;
    bool loop = false;
    std::uint32_t owner = 0;
};

class VoicePool
{
public:
    VoicePool(Mixer& mixer, StreamThread& streams) noexcept : mixer_(mixer), streams_(streams) {}

    [[nodiscard]] std::optional<std::uint32_t> start(VoiceRequest request, const VoiceSettings& settings);
    void set(std::uint32_t voice, const VoiceSettings& settings) noexcept { snapshot_.voices[voice] = settings; }
    void stop(std::uint32_t voice) noexcept;
    [[nodiscard]] std::uint64_t frame_of(std::uint32_t voice) const noexcept;

    [[nodiscard]] std::optional<std::uint32_t> take_ended_owner() noexcept;
    void send_changes(const BusMix& buses, const ReverbSettings& reverb) noexcept;

private:
    enum class State : std::uint8_t
    {
        FREE,
        STARTING,
        PLAYING,
        STOP_REQUESTED,
        STOPPING,
    };

    struct Entry
    {
        VoiceRequest request;
        std::shared_ptr<AudioStream> stream;
        State state = State::FREE;
    };

    [[nodiscard]] std::shared_ptr<AudioStream> open_stream(const VoiceRequest& request);
    static void release(Entry& entry) noexcept;

    Mixer& mixer_;
    StreamThread& streams_;
    std::array<Entry, MAX_VOICES> voices_;
    MixSnapshot snapshot_;
};

}
