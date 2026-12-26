#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/events/event.hpp>
#include <pico/graphics/texture/render_texture.hpp>
#include <pico/math/types.hpp>

#include <functional>
#include <memory>

namespace pico
{

class FileSystem;
class Renderer;
class Window;

namespace detail
{
class GuiContext;
class SystemCursors;
}

struct GuiArea
{
    Vec2 origin{0.0f};
    Vec2 size{0.0f};
    Size pixel_size{};
};

class PICO_API GuiSurface
{
public:
    GuiSurface(Window& window, Renderer& renderer, const FileSystem& files);
    ~GuiSurface();

    GuiSurface(const GuiSurface&) = delete;
    GuiSurface& operator=(const GuiSurface&) = delete;

    void handle_event(const Event& event);
    void set_pointer_inside(bool inside);
    void release_controls();

    void draw(const GuiArea& area, RenderTextureRef target, float delta_seconds,
              const std::function<void()>& draw_content);

    [[nodiscard]] bool wants_mouse() const noexcept { return wants_mouse_; }
    [[nodiscard]] bool wants_text() const noexcept { return wants_text_; }

private:
    void begin_frame(const GuiArea& area, float delta_seconds);
    void follow_wishes();
    void set_wants_text(bool wants);

    Window& window_;
    Renderer& renderer_;
    std::unique_ptr<detail::GuiContext> context_;
    std::unique_ptr<detail::SystemCursors> cursors_;
    Vec2 origin_{0.0f};
    bool pointer_inside_ = true;
    bool wants_mouse_ = false;
    bool wants_text_ = false;
};

}
