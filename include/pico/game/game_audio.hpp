#pragma once

#include <pico/core/api.hpp>
#include <pico/game/player_audio_choice.hpp>
#include <pico/project/project_audio_settings.hpp>

#include <functional>
#include <string_view>

namespace pico
{

class PICO_API GameAudio
{
public:
    using ChoiceChanged = std::function<void(const GameAudio&)>;

    GameAudio(const ProjectAudioSettings& project, ChoiceChanged choice_changed);

    GameAudio(const GameAudio&) = delete;
    GameAudio& operator=(const GameAudio&) = delete;

    [[nodiscard]] float volume(std::string_view bus) const;
    void set_volume(std::string_view bus, float volume);
    void reset_volumes();

    [[nodiscard]] const PlayerAudioChoice& player_choice() const noexcept { return player_choice_; }
    void restore_player_choice(const PlayerAudioChoice& choice) { player_choice_ = choice; }

private:
    [[nodiscard]] const AudioBus* find_bus(std::string_view name) const;
    void choose(PlayerAudioChoice choice);

    const ProjectAudioSettings& project_;
    ChoiceChanged choice_changed_;
    PlayerAudioChoice player_choice_;
};

}
