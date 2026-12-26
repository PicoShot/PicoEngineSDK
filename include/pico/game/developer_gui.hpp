#pragma once

#include <pico/core/api.hpp>
#include <pico/debug_ui/gui_surface.hpp>
#include <pico/events/event.hpp>
#include <pico/graphics/texture/render_texture.hpp>
#include <pico/platform/event_filter.hpp>

#include <functional>

namespace pico
{

class Application;
class GameRuntime;
class InputSystem;
class Platform;

class PICO_API DeveloperGui final : private detail::EventFilter
{
public:
    using FindGame = std::function<GameRuntime*()>;

    DeveloperGui(Application& app, InputSystem& game_input, FindGame find_game);
    ~DeveloperGui() override;

    DeveloperGui(const DeveloperGui&) = delete;
    DeveloperGui& operator=(const DeveloperGui&) = delete;

    void filter_window_events();
    [[nodiscard]] bool handle_event(const Event& event);
    void set_active(bool active);
    void set_pointer_inside(bool inside) { surface_.set_pointer_inside(inside); }

    void update();
    void draw(const GuiArea& area, RenderTextureRef target);

    [[nodiscard]] bool available() const;
    [[nodiscard]] bool visible() const { return visible_ && available(); }

private:
    [[nodiscard]] bool captures(const Event& event) override { return handle_event(event); }
    [[nodiscard]] bool is_toggle(const Event& event) const;
    [[nodiscard]] bool keeps_from_game(const Event& event) const;

    Application& app_;
    InputSystem& game_input_;
    FindGame find_game_;
    GuiSurface surface_;
    Platform* filtered_ = nullptr;
    bool active_ = true;
    bool visible_ = false;
    bool was_visible_ = false;
};

}
