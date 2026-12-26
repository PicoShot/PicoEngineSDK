#pragma once

#include <pico/audio/detail/mixer/bus_mixer.hpp>
#include <pico/audio/detail/mixer/mix_messages.hpp>
#include <pico/audio/detail/mixer/spsc_queue.hpp>
#include <pico/audio/detail/mixer/triple_buffer.hpp>
#include <pico/audio/detail/mixer/voice.hpp>
#include <pico/core/api.hpp>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace pico::detail
{

class PICO_API Mixer
{
public:
    static constexpr std::size_t BLOCK_FRAMES = BusMixer::BLOCK_FRAMES;

    void publish(const MixSnapshot& snapshot) noexcept { snapshots_.publish(snapshot); }
    void send(const MixCommand& command) noexcept;
    [[nodiscard]] std::optional<std::uint32_t> take_finished_voice() noexcept { return finished_.pop(); }
    [[nodiscard]] std::uint64_t frame_of(std::uint32_t voice) const noexcept;

    [[nodiscard]] MixMeters& meters() noexcept { return buses_.meters(); }

    void render(std::span<float> output) noexcept;

private:
    void run_commands() noexcept;
    void render_block(std::span<float> output) noexcept;

    TripleBuffer<MixSnapshot> snapshots_;
    SpscQueue<MixCommand, std::bit_ceil(MAX_VOICES * 4)> commands_;
    SpscQueue<std::uint32_t, std::bit_ceil(MAX_VOICES * 2)> finished_;
    std::array<std::atomic<std::uint64_t>, MAX_VOICES> frames_{};
    std::array<Voice, MAX_VOICES> voices_;
    BusMixer buses_;
};

}
