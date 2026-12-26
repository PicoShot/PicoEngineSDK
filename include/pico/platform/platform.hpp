#pragma once

#include <pico/core/api.hpp>
#include <pico/core/layer_stack.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/graphics_api.hpp>
#include <pico/input/detail/input_backend.hpp>
#include <pico/input/input_system.hpp>
#include <pico/platform/event_filter.hpp>
#include <pico/window/window_system.hpp>

#include <chrono>
#include <memory>
#include <vector>

namespace pico
{

class PICO_API Platform
{
public:
    [[nodiscard]] static Result<std::unique_ptr<Platform>> create(GraphicsApi graphics_api);
    ~Platform();

    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;

    [[nodiscard]] WindowSystem& windows() noexcept { return windows_; }
    [[nodiscard]] const WindowSystem& windows() const noexcept { return windows_; }
    [[nodiscard]] InputSystem& input() noexcept { return input_; }
    [[nodiscard]] const InputSystem& input() const noexcept { return input_; }
    [[nodiscard]] GraphicsApi graphics_api() const noexcept { return windows_.graphics_api(); }

    void pump_events(LayerStack& layers);
    void wait_for_events(std::chrono::milliseconds timeout);
    void add_event_filter(detail::EventFilter& filter);
    void remove_event_filter(detail::EventFilter& filter);

private:
    struct SdlSession
    {
        SdlSession() = default;
        PICO_API ~SdlSession();
        SdlSession(const SdlSession&) = delete;
        SdlSession& operator=(const SdlSession&) = delete;
        bool active = false;
    };

    explicit Platform(GraphicsApi graphics_api);

    [[nodiscard]] bool captured_by_filters(const Event& event);

    SdlSession sdl_;
    WindowSystem windows_;
    std::unique_ptr<detail::InputBackend> input_backend_;
    InputSystem input_;
    std::vector<detail::EventFilter*> filters_;
};

}
