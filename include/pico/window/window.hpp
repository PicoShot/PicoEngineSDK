#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/window/window_types.hpp>

#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>

namespace pico
{

namespace sdl
{
struct WindowAccess;
}

class PICO_API Window
{
public:
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    [[nodiscard]] WindowId id() const noexcept { return id_; }
    [[nodiscard]] const WindowMetrics& metrics() const noexcept { return metrics_; }
    [[nodiscard]] bool is_focused() const noexcept { return focused_; }
    [[nodiscard]] bool is_minimized() const noexcept { return minimized_; }
    [[nodiscard]] Result<Size> display_usable_size() const;

    [[nodiscard]] Result<> set_size(Size size);
    [[nodiscard]] Result<> set_mode(WindowMode mode, std::optional<DisplayId> display = std::nullopt);
    [[nodiscard]] Result<> set_text_input(bool enabled);
    [[nodiscard]] Result<> set_title(std::string_view title);
    [[nodiscard]] Result<> maximize();
    [[nodiscard]] Result<> restore();
    [[nodiscard]] Result<> center();
    void show_open_folder_dialog(std::string_view default_location,
                                 std::function<void(std::optional<std::filesystem::path>)> on_complete);

private:
    friend class WindowSystem;
    friend struct sdl::WindowAccess;

    struct DestroyHandle
    {
        PICO_API void operator()(void* handle) const noexcept;
    };
    struct Position
    {
        int x;
        int y;
    };

    explicit Window(void* handle) noexcept;
    void refresh() noexcept;

    std::unique_ptr<void, DestroyHandle> handle_;
    WindowId id_{};
    WindowMetrics metrics_;
    bool focused_ = false;
    bool minimized_ = false;
    std::optional<Position> restore_position_;
};

}
