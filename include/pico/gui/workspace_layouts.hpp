#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{
class FileSystem;

namespace gui
{
using OpenPanels = std::vector<std::string>;

class PICO_API WorkspaceLayouts
{
public:
    WorkspaceLayouts(FileSystem& files, std::string path);
    ~WorkspaceLayouts();

    WorkspaceLayouts(const WorkspaceLayouts&) = delete;
    WorkspaceLayouts& operator=(const WorkspaceLayouts&) = delete;

    void draw_menu();
    bool update(bool reset = false, OpenPanels* open_panels = nullptr);

    Result<> save(std::string_view name, const OpenPanels* open_panels = nullptr, bool replace = false);
    Result<std::optional<OpenPanels>> load(std::string_view name);
    Result<> remove(std::string_view name);
    [[nodiscard]] std::string_view active() const { return active_; }
    [[nodiscard]] size_t count() const { return layouts_.size(); }

    void toggle_maximized(std::string_view dockspace, std::string_view window);
    void replace_maximized(std::string_view window);
    void request_restore();
    [[nodiscard]] bool is_maximized() const noexcept { return maximized_.has_value(); }
    [[nodiscard]] bool shows_window(std::string_view window) const noexcept;

private:
    struct Layout
    {
        std::string name;
        std::string settings;
        std::optional<OpenPanels> open_panels;
    };

    struct MaximizedWindow
    {
        std::string dockspace;
        std::string window;
        std::string restore_settings;
        const char* suspended_ini_filename = nullptr;
    };

    struct MaximizeRequest
    {
        std::string dockspace;
        std::string window;
    };

    enum class Action
    {
        None,
        SaveAs,
        Replace,
        Load,
        Delete,
        Reset
    };
    Result<> read();
    Result<> store(std::vector<Layout> layouts);
    const Layout* find(std::string_view name) const;
    std::string_view validation_error(std::string_view name) const;
    void save_dialog(const OpenPanels* open_panels);
    [[nodiscard]] std::string arrangement_settings() const;
    void apply_maximize_request();
    void maximize(const MaximizeRequest& request);
    void restore_maximized();
    void discard_maximized();

    FileSystem& files_;
    std::string path_;
    std::vector<Layout> layouts_;
    std::string active_;
    std::string selected_;
    std::string draft_;
    std::string confirmation_;
    std::string error_;
    Action action_ = Action::None;
    std::optional<MaximizedWindow> maximized_;
    std::optional<MaximizeRequest> maximize_request_;
    bool restore_requested_ = false;
};
}
}
