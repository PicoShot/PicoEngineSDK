#pragma once

#include <pico/audio/audio_buses.hpp>
#include <pico/audio/detail/mixer/mix_messages.hpp>

#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <utility>

namespace pico::detail
{

class BusControl
{
public:
    void set_buses(const AudioBuses& buses);
    void set_player_volumes(std::map<AudioBusId, float> volumes) { player_volumes_ = std::move(volumes); }
    void set_output_muted(bool muted) noexcept { output_muted_ = muted; }

    [[nodiscard]] bool muted(AudioBusId bus) const { return muted_.contains(bus); }
    void set_muted(AudioBusId bus, bool muted);
    [[nodiscard]] bool soloed(AudioBusId bus) const { return soloed_.contains(bus); }
    void set_soloed(AudioBusId bus, bool soloed);
    void clear_mutes();

    [[nodiscard]] std::uint32_t index_of(AudioBusId bus) const noexcept;
    [[nodiscard]] bool pauses_with_game(AudioBusId bus) const noexcept;
    [[nodiscard]] bool silenced_by_solo(AudioBusId bus) const noexcept;
    [[nodiscard]] bool can_be_heard(AudioBusId bus) const;

    void note_heard(AudioBusId bus) noexcept { heard_[index_of(bus)] = true; }
    [[nodiscard]] BusMix mix(float delta_seconds);

private:
    [[nodiscard]] AudioBusId known(AudioBusId bus) const noexcept;
    template <class Matches> [[nodiscard]] bool any_up_to_master(AudioBusId bus, Matches matches) const;
    [[nodiscard]] float chosen_volume(const AudioBus& bus) const;
    [[nodiscard]] bool is_heard_in(AudioBusId bus) const;
    [[nodiscard]] float lowered_volume(const AudioBus& bus, float& current, float delta_seconds) const;
    void sort_children_first();

    AudioBuses buses_;
    std::map<AudioBusId, float> player_volumes_;
    std::set<AudioBusId> muted_;
    std::set<AudioBusId> soloed_;
    std::map<AudioBusId, float> lowered_volumes_;
    std::array<bool, MAX_AUDIO_BUSES> heard_{};
    std::array<std::uint32_t, MAX_AUDIO_BUSES> children_first_{};
    bool sorted_ = false;
    bool output_muted_ = false;
};

}
