#pragma once

#include <pico/core/api.hpp>
#include <pico/core/layer_stack.hpp>
#include <pico/assets/asset_manager.hpp>
#include <pico/assets/package/asset_package.hpp>
#include <pico/audio/audio.hpp>
#include <pico/core/result.hpp>
#include <pico/core/time.hpp>
#include <pico/debug_ui/debug_ui.hpp>
#include <pico/filesystem/file_system.hpp>
#include <pico/filesystem/organization.hpp>
#include <pico/graphics/renderer.hpp>
#include <pico/graphics/settings/render_settings_registry.hpp>
#include <pico/input/input_system.hpp>
#include <pico/jobs/job_system.hpp>
#include <pico/physics/physics.hpp>
#include <pico/platform/platform.hpp>
#include <pico/reflection/type_registry.hpp>
#include <pico/terrain/terrains.hpp>
#include <pico/window/window.hpp>
#include <pico/window/window_types.hpp>
#include <pico/world/component_registry.hpp>
#include <pico/world/world.hpp>

#include <memory>
#include <optional>
#include <string>

namespace pico
{

class LogSink;
class SkyTextureAssets;
class TextureStreamer;

namespace detail
{
class WorldRenderBridge;
}

struct ApplicationDesc
{
    std::string organization{DEFAULT_ORGANIZATION};
    std::string name = "PicoApp";
    WindowDesc window;
    std::optional<GraphicsApi> graphics_api;
    RendererDesc renderer;
    float max_delta_seconds = 0.1f;
    bool freeze_time = false;
    WorldDesc world;
    PhysicsDesc physics;
    AudioDesc audio;
    bool scene_driven_effects = false;
    bool submit_world_cameras = true;
    bool simulation_paused = false;
    std::string engine_assets = "engine";
    std::string project_assets;
    std::string editor_assets;
    bool remember_layout = true;
    std::optional<AssetPackage> asset_package;
    std::string log_file;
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
    [[nodiscard]] TextureStreamer& texture_streamer() noexcept;
    [[nodiscard]] Physics& physics() noexcept;
    [[nodiscard]] Terrains& terrains() noexcept;
    [[nodiscard]] Audio& audio() noexcept;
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
    virtual void on_configure_graphics(WindowDesc& window, RendererDesc& renderer)
    {
        (void)window;
        (void)renderer;
    }
    virtual Result<> on_init() { return {}; }
    virtual void on_shutdown() {}

private:
    [[nodiscard]] Result<> start();
    [[nodiscard]] Result<> open_log_file();
    [[nodiscard]] Result<> start_graphics();
    [[nodiscard]] Result<> open_graphics(GraphicsApi api);
    void close_graphics();
    void run_frames();
    void update_audio(float delta_seconds, bool minimized);
    [[nodiscard]] Result<> render_frame();
    void reload_changed_shaders();
    void stop();

    ApplicationDesc desc_;
    JobSystem jobs_;
    FileSystem files_;
    std::shared_ptr<LogSink> log_file_;
    AssetManager asset_manager_{files_, jobs_};
    reflect::TypeRegistry types_;
    ComponentRegistry components_{types_};
    RenderSettingsRegistry render_settings_{types_};
    std::unique_ptr<Platform> platform_;
    Window* window_ = nullptr;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<TextureStreamer> texture_streamer_;
    std::unique_ptr<SkyTextureAssets> sky_textures_;
    std::unique_ptr<DebugUi> debug_ui_;
    std::unique_ptr<World> world_;
    std::unique_ptr<Terrains> terrains_;
    Physics* physics_ = nullptr;
    std::unique_ptr<detail::WorldRenderBridge> world_bridge_;
    std::unique_ptr<Audio> audio_;
    LayerStack layers_;
    bool running_ = false;
    bool simulation_paused_ = false;
    std::uint64_t observed_asset_revision_ = 0;
    Time time_;
    int exit_code_ = 0;
};

}
