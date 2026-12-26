#pragma once

#include <pico/core/api.hpp>
#include <pico/reflection/describe.hpp>

#include <compare>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace pico
{

inline constexpr std::size_t MAX_AUDIO_BUSES = 32;
inline constexpr float MAX_BUS_VOLUME = 2.0f;

struct AudioBusId
{
    std::uint32_t value = 0;

    auto operator<=>(const AudioBusId&) const = default;
};

inline constexpr AudioBusId MASTER_BUS{0};
inline constexpr AudioBusId MUSIC_BUS{1};
inline constexpr AudioBusId EFFECTS_BUS{2};
inline constexpr AudioBusId AMBIENCE_BUS{3};
inline constexpr AudioBusId UI_BUS{4};
inline constexpr AudioBusId VOICE_BUS{5};

constexpr auto describe(reflect::TypeTag<AudioBusId>)
{
    return reflect::type<AudioBusId>("AudioBusId", {.display_name = "Bus"}, reflect::field<&AudioBusId::value>("id"));
}

struct AudioBus
{
    AudioBusId id;
    std::string name;
    AudioBusId parent = MASTER_BUS;
    float volume = 1.0f;
    bool pauses_with_game = true;
    std::optional<AudioBusId> lowered_by;
    float lowered_to = 0.4f;

    bool operator==(const AudioBus&) const = default;
};

class PICO_API AudioBuses
{
public:
    AudioBuses();
    [[nodiscard]] static AudioBuses restore(std::span<const AudioBus> saved, std::uint32_t next_id);

    [[nodiscard]] std::span<const AudioBus> all() const noexcept { return buses_; }
    [[nodiscard]] const AudioBus* find(AudioBusId id) const noexcept;
    [[nodiscard]] const AudioBus* find(std::string_view name) const noexcept;
    [[nodiscard]] bool is_inside(AudioBusId bus, AudioBusId ancestor) const noexcept;
    [[nodiscard]] bool are_related(AudioBusId first, AudioBusId second) const noexcept;
    [[nodiscard]] bool full() const noexcept { return buses_.size() == MAX_AUDIO_BUSES; }
    [[nodiscard]] std::uint32_t next_id() const noexcept { return next_id_; }

    std::optional<AudioBusId> add(std::string_view name);
    bool change(const AudioBus& changed);
    void remove(AudioBusId id);

    bool operator==(const AudioBuses&) const = default;

private:
    explicit AudioBuses(std::vector<AudioBus> buses) : buses_(std::move(buses)) {}

    [[nodiscard]] AudioBus* find_mutable(AudioBusId id) noexcept;
    void remove_impossible_links();

    std::vector<AudioBus> buses_;
    std::uint32_t next_id_ = 1;
};

}
