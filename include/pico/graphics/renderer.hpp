#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/frame_clock.hpp>
#include <pico/graphics/anti_aliasing.hpp>
#include <pico/graphics/ao.hpp>
#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/bloom.hpp>
#include <pico/graphics/camera.hpp>
#include <pico/graphics/debug_view.hpp>
#include <pico/graphics/gi.hpp>
#include <pico/graphics/gpu_memory.hpp>
#include <pico/graphics/graphics_api.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/lod.hpp>
#include <pico/graphics/low_latency.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/material/material_library.hpp>
#include <pico/graphics/mesh/mesh_library.hpp>
#include <pico/graphics/model/model_library.hpp>
#include <pico/graphics/render_graph/render_graph.hpp>
#include <pico/graphics/render_stats.hpp>
#include <pico/graphics/scene/render_scene.hpp>
#include <pico/graphics/shader/shader_reload.hpp>
#include <pico/graphics/shapes/scene_canvas.hpp>
#include <pico/graphics/ssr.hpp>
#include <pico/graphics/texture/texture_library.hpp>
#include <pico/graphics/texture_capture.hpp>
#include <pico/graphics/tone_map.hpp>
#include <pico/graphics/upscaling.hpp>
#include <pico/graphics/view_effects.hpp>
#include <pico/graphics/volumetric_fog.hpp>

#include <deque>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

struct ImDrawData;

namespace pico
{

class FileSystem;
class Window;

namespace detail
{
class RenderDevice;
struct FrameResources;
}

struct RendererDesc
{
    bool vsync = false;
    bool allow_capture = false;
};

struct PickResult
{
    std::uint64_t token = 0;
    std::uint32_t pick_id = 0;
    bool hit = false;
    Vec3 position{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
};

class PICO_API Renderer
{
public:
    static constexpr std::size_t MAX_VIEWS = 16;
    static constexpr std::size_t MAX_DIRECTIONAL_LIGHTS = 16;

    [[nodiscard]] static Result<std::unique_ptr<Renderer>> create(GraphicsApi api, const Window& window,
                                                                  const FileSystem& files, const RendererDesc& desc);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    [[nodiscard]] GraphicsApi graphics_api() const noexcept { return api_; }
    [[nodiscard]] bool vsync() const noexcept { return vsync_; }
    void set_vsync(bool enabled) noexcept { vsync_ = enabled; }
    [[nodiscard]] LowLatencyBackend low_latency_backend() const noexcept;
    [[nodiscard]] double total_blocked_seconds() const noexcept { return total_blocked_seconds_; }
    [[nodiscard]] bool low_latency_supported() const noexcept
    {
        return low_latency_backend() != LowLatencyBackend::NONE;
    }
    [[nodiscard]] const LowLatencySettings& low_latency_settings() const noexcept { return low_latency_settings_; }
    void set_low_latency_settings(const LowLatencySettings& settings) noexcept { low_latency_settings_ = settings; }
    [[nodiscard]] bool occlusion_culling() const noexcept { return occlusion_culling_; }
    void set_occlusion_culling(bool enabled) noexcept { occlusion_culling_ = enabled; }
    [[nodiscard]] const LodSettings& lod_settings() const noexcept { return lod_settings_; }
    void set_lod_settings(const LodSettings& lod) noexcept { lod_settings_ = lod; }
    [[nodiscard]] bool shadows_enabled() const noexcept { return shadows_enabled_; }
    void set_shadows_enabled(bool enabled) noexcept { shadows_enabled_ = enabled; }
    [[nodiscard]] bool contact_shadows_enabled() const noexcept { return contact_shadows_enabled_; }
    void set_contact_shadows_enabled(bool enabled) noexcept { contact_shadows_enabled_ = enabled; }
    [[nodiscard]] DebugViewMode debug_view() const noexcept { return debug_view_; }
    void set_debug_view(DebugViewMode mode) noexcept { debug_view_ = mode; }
    [[nodiscard]] ToneMapMode tone_map_mode() const noexcept { return tone_map_mode_; }
    void set_tone_map_mode(ToneMapMode mode) noexcept { tone_map_mode_ = mode; }
    [[nodiscard]] float exposure() const noexcept { return exposure_; }
    void set_exposure(float exposure) noexcept { exposure_ = exposure > 0.0f ? exposure : 0.0f; }
    [[nodiscard]] const AutoExposureSettings& auto_exposure_settings() const noexcept
    {
        return auto_exposure_settings_;
    }
    void set_auto_exposure_settings(const AutoExposureSettings& settings) noexcept
    {
        auto_exposure_settings_ = settings;
    }
    [[nodiscard]] const BloomSettings& bloom_settings() const noexcept { return bloom_settings_; }
    void set_bloom_settings(const BloomSettings& bloom) noexcept { bloom_settings_ = bloom; }
    [[nodiscard]] const AmbientOcclusionSettings& ao_settings() const noexcept { return ao_settings_; }
    void set_ao_settings(const AmbientOcclusionSettings& ao) noexcept { ao_settings_ = ao; }
    [[nodiscard]] const SsrSettings& ssr_settings() const noexcept { return ssr_settings_; }
    void set_ssr_settings(const SsrSettings& ssr) noexcept { ssr_settings_ = ssr; }
    [[nodiscard]] const SsilvbSettings& ssilvb_settings() const noexcept { return ssilvb_settings_; }
    void set_ssilvb_settings(const SsilvbSettings& ssilvb) noexcept { ssilvb_settings_ = ssilvb; }
    [[nodiscard]] const VctSettings& vct_settings() const noexcept { return vct_settings_; }
    void set_vct_settings(const VctSettings& vct) noexcept { vct_settings_ = vct; }
    [[nodiscard]] const VolumetricFogSettings& volumetric_fog_settings() const noexcept
    {
        return volumetric_fog_settings_;
    }
    void set_volumetric_fog_settings(const VolumetricFogSettings& fog) noexcept { volumetric_fog_settings_ = fog; }
    [[nodiscard]] const AntiAliasingSettings& anti_aliasing_settings() const noexcept { return aa_settings_; }
    void set_anti_aliasing_settings(const AntiAliasingSettings& aa) noexcept { aa_settings_ = aa; }
    [[nodiscard]] bool upscaling_supported() const noexcept;
    [[nodiscard]] std::span<const std::string> available_upscaler_versions() const noexcept;
    [[nodiscard]] std::string_view active_upscaler_version() const noexcept;
    [[nodiscard]] const UpscalingSettings& upscaling_settings() const noexcept { return upscaling_settings_; }
    void set_upscaling_settings(const UpscalingSettings& upscaling) noexcept { upscaling_settings_ = upscaling; }
    [[nodiscard]] const AmbientLight& ambient_light() const noexcept { return ambient_light_; }
    void set_ambient_light(const AmbientLight& ambient) noexcept { ambient_light_ = ambient; }
    [[nodiscard]] const SkySettings& sky_settings() const noexcept { return sky_settings_; }
    void set_sky_settings(const SkySettings& sky) noexcept { sky_settings_ = sky; }

    [[nodiscard]] const ShapeViewSettings& shape_settings() const noexcept { return shape_settings_; }
    void set_shape_settings(const ShapeViewSettings& shapes) noexcept { shape_settings_ = shapes; }

    [[nodiscard]] SceneCanvas& canvas() noexcept { return canvas_; }
    [[nodiscard]] TextureLibrary& textures() noexcept { return *textures_; }
    [[nodiscard]] MaterialLibrary& materials() noexcept { return *materials_; }
    [[nodiscard]] MeshLibrary& meshes() noexcept { return *meshes_; }
    [[nodiscard]] ModelLibrary& models() noexcept { return *models_; }
    [[nodiscard]] RenderScene& scene() noexcept { return *scene_; }
    [[nodiscard]] Result<RenderTextureRef> create_render_texture(std::string name, Size size);
    ShaderReloadReport reload_changed_project_shaders();
    [[nodiscard]] const ShaderReloadFailure* find_shader_reload_failure(std::string_view shader) const noexcept;

    [[nodiscard]] ViewEffects default_view_effects() const noexcept;

    void submit_view(const Camera& camera);
    void submit_view(const Camera& camera, const ViewEffects& effects);
    void submit_view(const Camera& camera, const ViewEffects& effects, DebugViewMode debug_view);
    void submit_directional_light(const DirectionalLightDesc& light);
    void submit_point_light(const PointLightDesc& light);
    void submit_spot_light(const SpotLightDesc& light);

    [[nodiscard]] const RenderGraph& render_graph() const noexcept;
    std::uint64_t request_pick(const RenderTexture* target, Vec2 uv);
    [[nodiscard]] std::optional<PickResult> poll_pick_result();
    [[nodiscard]] Result<> request_texture_capture(std::span<const std::string> names);
    [[nodiscard]] Result<std::vector<CapturedTexture>> read_captured_textures();
    [[nodiscard]] Result<> request_frame_capture();
    [[nodiscard]] Result<std::vector<std::uint8_t>> read_frame_rgb8();

    [[nodiscard]] const RenderStats& stats() const noexcept { return stats_; }
    [[nodiscard]] const GpuAdapterInfo& gpu_adapter() const noexcept;
    [[nodiscard]] GpuMemoryReport measure_gpu_memory() const;
    void request_gpu_pass_times() noexcept { gpu_pass_times_requested_ = true; }

private:
    friend class Application;
    friend class DebugUi;

    Renderer(GraphicsApi api, const Window& window, const RendererDesc& desc);

    void begin_input_frame();
    void mark_low_latency(LowLatencyMarker marker);
    [[nodiscard]] Result<bool> begin_frame(const FrameClock& clock);
    [[nodiscard]] Result<> end_frame();
    [[nodiscard]] Result<> upload_frame_geometry();
    void submit_commands();
    void submit_debug_ui(ImDrawData* draw_data) noexcept { debug_ui_ = draw_data; }
    template <class Wait> decltype(auto) measure_blocking(Wait&& wait);

    GraphicsApi api_;
    const Window& window_;
    bool vsync_;
    bool allow_capture_;
    LowLatencySettings low_latency_settings_;
    bool occlusion_culling_ = true;
    LodSettings lod_settings_;
    bool shadows_enabled_ = true;
    bool contact_shadows_enabled_ = true;
    DebugViewMode debug_view_ = DebugViewMode::LIT;
    ToneMapMode tone_map_mode_ = ToneMapMode::AGX;
    float exposure_ = 1.0f;
    AutoExposureSettings auto_exposure_settings_;
    BloomSettings bloom_settings_;
    AmbientOcclusionSettings ao_settings_;
    SsrSettings ssr_settings_;
    SsilvbSettings ssilvb_settings_;
    VctSettings vct_settings_;
    VolumetricFogSettings volumetric_fog_settings_;
    AntiAliasingSettings aa_settings_;
    UpscalingSettings upscaling_settings_;
    AmbientLight ambient_light_;
    SkySettings sky_settings_;
    ShapeViewSettings shape_settings_;
    SceneCanvas canvas_;
    RenderStats stats_;
    bool gpu_pass_times_requested_ = false;
    std::vector<ShaderReloadFailure> shader_reload_failures_;
    ImDrawData* debug_ui_ = nullptr;
    struct SubmittedView
    {
        Camera camera;
        ViewEffects effects;
        DebugViewMode debug_view = DebugViewMode::LIT;
    };

    struct PendingPick
    {
        const RenderTexture* target = nullptr;
        Vec2 uv{0.5f};
        std::uint64_t token = 0;
    };

    std::vector<SubmittedView> views_;
    std::optional<PendingPick> pending_pick_;
    std::uint64_t next_pick_token_ = 1;
    double total_blocked_seconds_ = 0.0;
    std::deque<PickResult> completed_picks_;
    std::vector<DirectionalLightDesc> directional_lights_;
    std::vector<PointLightDesc> point_lights_;
    std::vector<SpotLightDesc> spot_lights_;
    std::unique_ptr<detail::RenderDevice> device_;
    std::unique_ptr<detail::FrameResources> frames_;
    std::unique_ptr<TextureLibrary> textures_;
    std::unique_ptr<MaterialLibrary> materials_;
    std::unique_ptr<MeshLibrary> meshes_;
    std::unique_ptr<ModelLibrary> models_;
    std::unique_ptr<RenderScene> scene_;
};

}
