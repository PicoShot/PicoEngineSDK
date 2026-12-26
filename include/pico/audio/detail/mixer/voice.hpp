#pragma once

#include <pico/audio/detail/mixer/clip_reader.hpp>
#include <pico/audio/detail/mixer/gain_ramp.hpp>
#include <pico/audio/detail/mixer/low_pass.hpp>
#include <pico/audio/detail/mixer/mix_messages.hpp>
#include <pico/audio/detail/mixer/stream_reader.hpp>

#include <cstdint>
#include <span>
#include <variant>

namespace pico::detail
{

struct VoiceOutput
{
    std::span<float> direct;
    std::span<float> reverb;
};

class Voice
{
public:
    void start(const VoiceStart& start) noexcept;
    void stop() noexcept { stopping_ = true; }
    void mix_into(const VoiceOutput& output, const VoiceSettings& settings) noexcept;

    [[nodiscard]] bool active() const noexcept { return active_; }
    [[nodiscard]] std::uint64_t frame() const noexcept;

private:
    template <class Reader>
    void mix_from(Reader& reader, const VoiceOutput& output, const VoiceSettings& settings) noexcept;
    void wait_for_data() noexcept;
    void follow_gains(const VoiceSettings& settings) noexcept;

    std::variant<ClipReader, StreamReader> reader_;
    GainRamp left_;
    GainRamp right_;
    GainRamp reverb_;
    LowPass low_pass_;
    double step_ = 1.0;
    bool active_ = false;
    bool stopping_ = false;
    bool starting_ = false;
    bool starts_inside_clip_ = false;
};

}
