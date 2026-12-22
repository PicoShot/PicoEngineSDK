#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/events/event.hpp>
#include <pico/graphics/graphics_api.hpp>
#include <pico/window/display.hpp>
#include <pico/window/window.hpp>

#include <memory>
#include <vector>

namespace pico
{

class PICO_API WindowSystem
{
public:
    ~WindowSystem();

    WindowSystem(const WindowSystem&) = delete;
    WindowSystem& operator=(const WindowSystem&) = delete;

    [[nodiscard]] Result<std::vector<Display>> displays() const;
    [[nodiscard]] Result<DisplayInfo> display_info(DisplayId id) const;
    [[nodiscard]] Result<Window*> create_window(const WindowDesc& desc = {});
    void destroy_window(WindowId id);
    [[nodiscard]] Window* find_window(WindowId id) noexcept;
    [[nodiscard]] const Window* find_window(WindowId id) const noexcept;
    [[nodiscard]] GraphicsApi graphics_api() const noexcept { return graphics_api_; }

private:
    friend class Platform;

    explicit WindowSystem(GraphicsApi graphics_api) : graphics_api_(graphics_api) {}
    void handle_event(const Event& event);

    GraphicsApi graphics_api_;
    std::vector<std::unique_ptr<Window>> windows_;
};

}
