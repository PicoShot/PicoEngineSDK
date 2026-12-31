#pragma once

#include <pico/core/api.hpp>
#include <pico/game/player_graphics_choice.hpp>
#include <pico/project/project_graphics_settings.hpp>

#include <functional>
#include <optional>
#include <type_traits>

namespace pico
{

class Renderer;

class PICO_API GameGraphics
{
public:
    using ChoiceChanged = std::function<void(const GameGraphics&)>;

    GameGraphics(const ProjectGraphicsSettings& project, ChoiceChanged choice_changed);

    GameGraphics(const GameGraphics&) = delete;
    GameGraphics& operator=(const GameGraphics&) = delete;

    [[nodiscard]] const GraphicsQuality& quality() const noexcept;
    void set_quality(const GraphicsQuality& quality);
    void use_project_quality();

    [[nodiscard]] const std::optional<AntiAliasingOptions>& anti_aliasing() const noexcept;
    void set_anti_aliasing(const AntiAliasingOptions& options);
    void use_camera_anti_aliasing();

    [[nodiscard]] const UpscalingOptions& upscaling() const noexcept;
    void set_upscaling(const UpscalingOptions& options);
    void use_project_upscaling();

    [[nodiscard]] FrameGenerationMode frame_generation() const noexcept;
    void set_frame_generation(FrameGenerationMode mode);
    void use_project_frame_generation();

    [[nodiscard]] WindowMode window_mode() const noexcept;
    void set_window_mode(WindowMode mode);
    void use_project_window_mode();

    [[nodiscard]] bool vsync() const noexcept;
    void set_vsync(bool enabled);
    void use_project_vsync();

    [[nodiscard]] bool low_latency() const noexcept;
    void set_low_latency(bool enabled);
    void use_project_low_latency();

    [[nodiscard]] const PlayerGraphicsChoice& player_choice() const noexcept { return player_choice_; }
    void restore_player_choice(const PlayerGraphicsChoice& choice) noexcept { player_choice_ = choice; }

private:
    template <class Option>
    void choose(std::optional<Option> PlayerGraphicsChoice::* option,
                const std::type_identity_t<std::optional<Option>>& value);

    const ProjectGraphicsSettings& project_;
    ChoiceChanged choice_changed_;
    PlayerGraphicsChoice player_choice_;
};

PICO_API void apply_game_rendering(Renderer& renderer, const GameGraphics& graphics);

}
