#pragma once

#include <pico/core/api.hpp>
#include <pico/core/layer_stack.hpp>
#include <pico/assets/asset_manager.hpp>
#include <pico/core/result.hpp>
#include <pico/core/time.hpp>
#include <pico/debug_ui/debug_ui.hpp>
#include <pico/filesystem/file_system.hpp>
#include <pico/graphics/renderer.hpp>
#include <pico/graphics/settings/render_settings_registry.hpp>
#include <pico/input/input_system.hpp>
#include <pico/jobs/job_system.hpp>
#include <pico/physics/physics.hpp>
#include <pico/platform/platform.hpp>
#include <pico/reflection/type_registry.hpp>
#include <pico/window/window.hpp>
#include <pico/window/window_types.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/world.hpp>

#include <memory>
#include <optional>
#include <string>

namespace pico
{

namespace detail
{
class WorldRenderBridge;
}

struct ApplicationDesc
{
    std::string name = "PicoApp";
    WindowDesc window;
    GraphicsApi graphics_api = DEFAULT_GRAPHICS_API;
    RendererDesc renderer;
    float max_delta_seconds = 0.1f;
    bool freeze_time = false;
    WorldDesc world;
    PhysicsDesc physics;
    bool scene_driven_effects = false;
    bool submit_world_cameras = true;
    bool simulation_paused = false;
    std::string engine_assets = "engine";
    std::string project_assets;
    std::string editor_assets;
    std::string asset_package;
};

class PICO_API Application
{
public:
    explicit Application(ApplicationDesc desc);
    virtual ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    [[nodiscard]] int run();
    void quit(int exit_code = 0) noexcept;

    [[nodiscard]] Platform& platform() noexcept;
    [[nodiscard]] Window& window() noexcept;
    [[nodiscard]] Renderer& renderer() noexcept;
    [[nodiscard]] World& world() noexcept;
    [[nodiscard]] Physics& physics() noexcept;
    [[nodiscard]] InputSystem& input() noexcept;
    [[nodiscard]] DebugUi& debug_ui() noexcept;
    [[nodiscard]] JobSystem& jobs() noexcept { return jobs_; }
    [[nodiscard]] FileSystem& files() noexcept { return files_; }
    [[nodiscard]] AssetManager& asset_manager() noexcept { return asset_manager_; }
    [[nodiscard]] LayerStack& layers() noexcept { return layers_; }
    [[nodiscard]] reflect::TypeRegistry& types() noexcept { return types_; }
    [[nodiscard]] ComponentRegistry& components() noexcept { return components_; }
    [[nodiscard]] RenderSettingsRegistry& render_settings() noexcept { return render_settings_; }
    void set_simulation_paused(bool paused) noexcept { simulation_paused_ = paused; }
    [[nodiscard]] bool simulation_paused() const noexcept { return simulation_paused_; }
    [[nodiscard]] Time& time() noexcept { return time_; }
    [[nodiscard]] const Time& time() const noexcept { return time_; }

protected:
    virtual Result<> on_prepare_assets() { return {}; }
    virtual Result<> on_init() { return {}; }
    virtual void on_shutdown() {}

private:
    [[nodiscard]] Result<> start();
    void run_frames();
    [[nodiscard]] Result<> render_frame();
    void reload_changed_project_shaders();
    void stop();

    ApplicationDesc desc_;
    JobSystem jobs_;
    FileSystem files_;
    AssetManager asset_manager_{files_, jobs_};
    reflect::TypeRegistry types_;
    ComponentRegistry components_{types_};
    RenderSettingsRegistry render_settings_{types_};
    std::unique_ptr<Platform> platform_;
    Window* window_ = nullptr;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<DebugUi> debug_ui_;
    std::unique_ptr<World> world_;
    Physics* physics_ = nullptr;
    std::unique_ptr<detail::WorldRenderBridge> world_bridge_;
    LayerStack layers_;
    bool running_ = false;
    bool simulation_paused_ = false;
    std::uint64_t observed_asset_revision_ = 0;
    Time time_;
    int exit_code_ = 0;
};

}
