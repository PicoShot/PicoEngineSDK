#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/debug_ui/detail/debug_ui_fonts.hpp>
#include <pico/gui/external_file_drag.hpp>
#include <pico/platform/event_filter.hpp>

#include <memory>
#include <optional>
#include <string>

namespace pico
{

class FileSystem;
class InputSystem;
class Renderer;
class Window;

class PICO_API DebugUi final : private detail::EventFilter
{
public:
    ~DebugUi() override;

    DebugUi(const DebugUi&) = delete;
    DebugUi& operator=(const DebugUi&) = delete;

    [[nodiscard]] bool visible() const noexcept { return visible_; }
    void set_visible(bool visible) noexcept { visible_ = visible; }

private:
    friend class Application;

    [[nodiscard]] static Result<std::unique_ptr<DebugUi>> create(Window& window, Renderer& renderer,
                                                                 const InputSystem& input, const FileSystem& files);
    DebugUi(Window& window, Renderer& renderer, const InputSystem& input) noexcept
        : window_(window), renderer_(renderer), input_(input)
    {
    }

    [[nodiscard]] bool begin_frame();
    void end_frame();
    void apply_display_scale(float scale);

    void observe(const SDL_Event& event) override;
    void observe_file_drop(const SDL_Event& event);
    [[nodiscard]] bool captures(const Event& event) const override;

    struct PendingMouseWarp
    {
        float target_x = 0.0f;
        int remaining_frames = 0;
    };

    Window& window_;
    Renderer& renderer_;
    const InputSystem& input_;
    std::string ini_path_;
    detail::DebugUiFonts fonts_;
    std::optional<PendingMouseWarp> pending_warp_;
    gui::ExternalFileDrag external_file_drag_;
    float display_scale_ = 0.0f;
    bool visible_ = true;
    bool in_frame_ = false;
};

}
