#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/frame_clock.hpp>
#include <pico/graphics/frame_generation.hpp>
#include <pico/graphics/anti_aliasing.hpp>
#include <pico/graphics/ao.hpp>
#include <pico/graphics/auto_exposure.hpp>
#include <pico/graphics/bloom.hpp>
#include <pico/graphics/color_grading.hpp>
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
#include <pico/graphics/material/material_pipelines.hpp>
#include <pico/graphics/mesh/mesh_library.hpp>
#include <pico/graphics/model/model_library.hpp>
#include <pico/graphics/quality/effect_quality.hpp>
#include <pico/graphics/quality/landscape_quality.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/graphics/quality/graphics_options.hpp>
#include <pico/graphics/reflection_probes/reflection_probes.hpp>
#include <pico/graphics/render_graph/render_graph.hpp>
#include <pico/graphics/render_stats.hpp>
#include <pico/graphics/scene/render_scene.hpp>
#include <pico/graphics/shader/shader_reload.hpp>
#include <pico/graphics/shadow_settings.hpp>
#include <pico/graphics/shapes/scene_canvas.hpp>
#include <pico/graphics/sky/sky.hpp>
#include <pico/graphics/ssr.hpp>
#include <pico/graphics/terrain/erosion/terrain_eroder.hpp>
#include <pico/graphics/terrain/scene_terrains.hpp>
#include <pico/graphics/vegetation/plant_pressing.hpp>
#include <pico/graphics/water/scene_waters.hpp>
#include <pico/graphics/texture_detail.hpp>
#include <pico/graphics/texture/texture_library.hpp>
#include <pico/graphics/texture_capture.hpp>
#include <pico/graphics/tone_map.hpp>
#include <pico/graphics/upscaling.hpp>
#include <pico/graphics/view_effects.hpp>
#include <pico/graphics/volumetric_fog.hpp>

#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

struct ImDrawData;
struct ImTextureData;

namespace pico
{

class FileSystem;
class JobSystem;
class SkyTextureSource;
class Window;

namespace detail
{
class FsrFrameGeneration;
class RenderDevice;
struct FrameLoad;
struct FramePacingPlan;
struct FramePacingState;
struct FrameResources;
struct FrameLook;
class VegetationSystem;
}

struct RendererDesc
{
    bool vsync = false;
    bool allow_capture = false;
    bool wait_for_pipelines = false;
};

struct PickResult
{
    std::uint64_t token = 0;
    std::uint32_t pick_id = 0;
    bool hit = false;
    Vec3 position{0.0f};
    Vec3 normal{0.0f, 1.0f, 0.0f};
};

using PickReceiver = std::function<void(const PickResult& result)>;

struct RegionPickResult
{
    std::uint64_t token = 0;
    std::vector<std::uint32_t> pick_ids;
};

class PICO_API Renderer
{
public:
    static constexpr std::size_t MAX_VIEWS = 16;
    static constexpr std::size_t MAX_DIRECTIONAL_LIGHTS = 16;

    [[nodiscard]] static Result<std::unique_ptr<Renderer>> create(GraphicsApi api, const Window& window,
                                                                  const FileSystem& files, JobSystem& jobs,
                                                                  const RendererDesc& desc);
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
    [[nodiscard]] const ShadowSettings& shadow_settings() const noexcept { return shadow_settings_; }
    void set_shadow_settings(const ShadowSettings& shadows) noexcept { shadow_settings_ = clamped(shadows); }
    [[nodiscard]] TextureFiltering texture_filtering() const noexcept { return texture_filtering_; }
    void set_texture_filtering(TextureFiltering filtering) noexcept;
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
    [[nodiscard]] const ColorGradingSettings& color_grading_settings() const noexcept
    {
        return color_grading_settings_;
    }
    void set_color_grading_settings(const ColorGradingSettings& grading) noexcept { color_grading_settings_ = grading; }
    [[nodiscard]] const EffectQuality& effect_quality() const noexcept { return effect_quality_; }
    void set_effect_quality(const EffectQuality& quality) noexcept { effect_quality_ = quality; }
    [[nodiscard]] const LandscapeQuality& landscape_quality() const noexcept { return landscape_quality_; }
    void set_landscape_quality(const LandscapeQuality& quality) noexcept { landscape_quality_ = quality; }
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
    void override_anti_aliasing(const AntiAliasingSettings& settings) noexcept
    {
        aa_settings_ = settings;
        overrides_camera_aa_ = true;
    }
    void use_camera_anti_aliasing() noexcept { overrides_camera_aa_ = false; }
    [[nodiscard]] const RenderLayers& render_layers() const noexcept { return render_layers_; }
    void set_render_layers(const RenderLayers& layers) { render_layers_ = layers; }
    [[nodiscard]] bool is_upscaler_available(UpscalerMode mode) const noexcept;
    void set_fsr_allowed(bool allowed) noexcept { fsr_allowed_ = allowed; }
    [[nodiscard]] std::span<const std::string> available_upscaler_versions() const noexcept;
    [[nodiscard]] std::string_view active_upscaler_version() const noexcept;
    [[nodiscard]] const UpscalingSettings& upscaling_settings() const noexcept { return upscaling_settings_; }
    void set_upscaling_settings(const UpscalingSettings& upscaling);
    [[nodiscard]] UpscalingSettings active_upscaling_settings() const noexcept;
    [[nodiscard]] bool is_frame_generation_available() const noexcept;
    [[nodiscard]] std::span<const std::string> available_frame_generation_versions() const noexcept;
    [[nodiscard]] std::string_view active_frame_generation_version() const noexcept;
    [[nodiscard]] const FrameGenerationSettings& frame_generation_settings() const noexcept
    {
        return frame_generation_settings_;
    }
    void set_frame_generation_settings(const FrameGenerationSettings& settings);
    [[nodiscard]] bool is_generating_frames() const noexcept;
    [[nodiscard]] std::uint64_t displayed_frame_count() const noexcept;
    [[nodiscard]] float displayed_fps() const noexcept;
    [[nodiscard]] const AmbientLight& ambient_light() const noexcept { return ambient_light_; }
    void set_ambient_light(const AmbientLight& ambient) noexcept { ambient_light_ = ambient; }
    [[nodiscard]] const WindSettings& wind_settings() const noexcept { return wind_settings_; }
    void set_wind_settings(const WindSettings& wind) noexcept { wind_settings_ = wind; }
    [[nodiscard]] const SkySettings& sky_settings() const noexcept { return sky_settings_; }
    void set_sky_settings(const SkySettings& sky) noexcept { sky_settings_ = sky; }
    void set_sky_textures(SkyTextureSource* textures) noexcept { sky_textures_ = textures; }

    [[nodiscard]] const ShapeViewSettings& shape_settings() const noexcept { return shape_settings_; }
    void set_shape_settings(const ShapeViewSettings& shapes) noexcept { shape_settings_ = shapes; }

    [[nodiscard]] SceneCanvas& canvas() noexcept { return canvas_; }
    [[nodiscard]] TextureLibrary& textures() noexcept { return *textures_; }
    [[nodiscard]] MaterialLibrary& materials() noexcept { return *materials_; }
    [[nodiscard]] MaterialPipelines& material_pipelines() noexcept { return *material_pipelines_; }
    [[nodiscard]] MeshLibrary& meshes() noexcept { return *meshes_; }
    [[nodiscard]] ModelLibrary& models() noexcept { return *models_; }
    [[nodiscard]] ReflectionProbes& reflection_probes() noexcept { return *reflection_probes_; }
    [[nodiscard]] SceneTerrains& terrains() noexcept { return *terrains_; }
    [[nodiscard]] SceneWaters& waters() noexcept { return *waters_; }
    [[nodiscard]] PlantPressing& plant_pressing() noexcept { return *plant_pressing_; }
    [[nodiscard]] TerrainEroder& terrain_eroder() noexcept { return *terrain_eroder_; }
    [[nodiscard]] RenderScene& scene() noexcept { return *scene_; }
    [[nodiscard]] Result<RenderTextureRef> create_render_texture(std::string name, Size size);
    void reload_changed_shaders();
    [[nodiscard]] const ShaderReloadReport& last_shader_reload() const noexcept { return last_shader_reload_; }
    [[nodiscard]] const ShaderReloadFailure* find_shader_reload_failure(std::string_view shader) const noexcept;

    [[nodiscard]] ViewEffects default_view_effects() const noexcept;

    void forget_previous_frames() noexcept;
    void submit_view(const Camera& camera);
    void submit_view(const Camera& camera, const ViewEffects& effects);
    void submit_view(const Camera& camera, const ViewEffects& effects, DebugViewMode debug_view);
    void submit_directional_light(const DirectionalLightDesc& light);
    void submit_point_light(const PointLightDesc& light);
    void submit_spot_light(const SpotLightDesc& light);

    [[nodiscard]] const RenderGraph& render_graph() const noexcept;
    std::uint64_t request_pick(const RenderTexture* target, Vec2 uv, PickReceiver receiver = {});
    [[nodiscard]] std::optional<PickResult> poll_pick_result();
    std::uint64_t request_region_pick(const RenderTexture* target, Vec2 uv_min, Vec2 uv_max);
    [[nodiscard]] std::optional<RegionPickResult> poll_region_pick_result();
    [[nodiscard]] Result<> request_texture_capture(std::span<const TextureCaptureRequest> textures);
    [[nodiscard]] Result<std::vector<CapturedTexture>> read_captured_textures();
    [[nodiscard]] Result<> request_frame_capture();
    [[nodiscard]] Result<std::vector<std::uint8_t>> read_frame_rgb8();
    void cancel_captures() noexcept;
    void set_capture_allowed(bool allowed) noexcept { allow_capture_ = allowed; }

    [[nodiscard]] const RenderStats& stats() const noexcept { return stats_; }
    [[nodiscard]] const GpuAdapterInfo& gpu_adapter() const noexcept;
    [[nodiscard]] GpuMemoryReport measure_gpu_memory() const;
    [[nodiscard]] TextureDetailReport measure_texture_detail() const;
    void request_texture_detail() noexcept { texture_detail_requested_ = true; }
    void request_gpu_pass_times() noexcept { gpu_pass_times_requested_ = true; }
    void request_draw_stats() noexcept { draw_stats_requested_ = true; }
    void request_gpu_work() noexcept { gpu_work_requested_ = true; }

private:
    friend class Application;
    friend class DebugUi;
    friend class GuiSurface;

    Renderer(GraphicsApi api, const Window& window, const RendererDesc& desc);

    void begin_input_frame();
    [[nodiscard]] detail::FrameLoad frame_load() const noexcept;
    [[nodiscard]] LowLatencySettings low_latency_for_frame() const noexcept;
    [[nodiscard]] detail::FramePacingPlan plan_frame() const noexcept;
    void update_frame_pacing(float delta_seconds);
    void wait_for_gpu(std::uint32_t frames_allowed);
    void mark_low_latency(LowLatencyMarker marker);
    [[nodiscard]] Result<bool> begin_frame(const FrameClock& clock);
    [[nodiscard]] Result<> end_frame();
    [[nodiscard]] Result<> upload_frame_geometry(const detail::FrameLook& look, float delta_seconds);
    [[nodiscard]] Result<> press_plants(const detail::FrameLook& look, bool is_shown);
    void collect_lights();
    [[nodiscard]] detail::FrameLook collect_submitted_views();
    void find_sky_images(detail::FrameLook& look);
    void update_reflection_probes(const detail::FrameLook& look);
    [[nodiscard]] Result<> capture_probes_before_showing(const detail::FrameLook& look);
    [[nodiscard]] Result<> draw_and_submit(const detail::FrameLook& look, bool is_shown);
    [[nodiscard]] Result<> render_frame(const detail::FrameLook& look, bool is_shown);
    [[nodiscard]] Result<> record_passes(const detail::FrameLook& look, bool is_shown);
    [[nodiscard]] Result<> set_up_passes(const detail::FrameLook& look, bool is_shown);
    void add_interface_to(RenderGraph& graph, RgTexture back_buffer);
    void wait_for_frame_slot();
    void submit_commands(bool is_shown);
    void release_unused_resources();
    [[nodiscard]] Result<bool> prepare_swapchain();
    [[nodiscard]] bool wants_generated_frames() const noexcept;
    [[nodiscard]] bool needs_generated_frames() const noexcept;
    void connect_frame_generation();
    void update_texture_memory();
    void submit_debug_ui(ImDrawData* draw_data) noexcept { debug_ui_ = draw_data; }
    void submit_gui(ImDrawData& draw_data, RenderTextureRef target);
    void release_gui_texture(ImTextureData& texture);
    template <class Wait> decltype(auto) measure_blocking(Wait&& wait);

    GraphicsApi api_;
    const Window& window_;
    bool vsync_;
    bool allow_capture_;
    LowLatencySettings low_latency_settings_;
    bool occlusion_culling_ = true;
    LodSettings lod_settings_;
    ShadowSettings shadow_settings_;
    TextureFiltering texture_filtering_ = TextureFiltering::X16;
    DebugViewMode debug_view_ = DebugViewMode::LIT;
    ToneMapMode tone_map_mode_ = ToneMapMode::AGX;
    float exposure_ = 1.0f;
    AutoExposureSettings auto_exposure_settings_;
    BloomSettings bloom_settings_;
    ColorGradingSettings color_grading_settings_;
    AmbientOcclusionSettings ao_settings_;
    EffectQuality effect_quality_;
    LandscapeQuality landscape_quality_;
    SsrSettings ssr_settings_;
    SsilvbSettings ssilvb_settings_;
    VctSettings vct_settings_;
    VolumetricFogSettings volumetric_fog_settings_;
    RenderLayers render_layers_;
    AntiAliasingSettings aa_settings_;
    bool overrides_camera_aa_ = false;
    UpscalingSettings upscaling_settings_;
    FrameGenerationSettings frame_generation_settings_;
    bool fsr_allowed_ = true;
    AmbientLight ambient_light_;
    WindSettings wind_settings_;
    SkySettings sky_settings_;
    SkyTextureSource* sky_textures_ = nullptr;
    std::uint64_t rejected_sky_revision_ = 0;
    ShapeViewSettings shape_settings_;
    SceneCanvas canvas_;
    RenderStats stats_;
    bool gpu_pass_times_requested_ = false;
    bool draw_stats_requested_ = false;
    bool gpu_work_requested_ = false;
    bool texture_detail_requested_ = false;
    ShaderReloadReport last_shader_reload_;
    std::vector<ShaderReloadFailure> shader_reload_failures_;
    struct SubmittedGui
    {
        ImDrawData* draw_data = nullptr;
        RenderTextureRef target;
    };
    std::vector<SubmittedGui> guis_;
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
        PickReceiver receiver;
    };

    struct PendingRegionPick
    {
        const RenderTexture* target = nullptr;
        Vec2 uv_min{0.0f};
        Vec2 uv_max{1.0f};
        std::uint64_t token = 0;
    };

    [[nodiscard]] std::optional<std::uint32_t> pick_id_of(std::uint32_t object_slot) const;
    void read_picks(std::uint64_t completed_frame);
    void deliver_pick(const PickResult& result);

    std::vector<SubmittedView> views_;
    std::optional<PendingPick> pending_pick_;
    std::optional<PendingRegionPick> pending_region_pick_;
    std::uint64_t next_pick_token_ = 1;
    double total_blocked_seconds_ = 0.0;
    std::deque<PickResult> completed_picks_;
    std::map<std::uint64_t, PickReceiver> pick_receivers_;
    std::deque<RegionPickResult> completed_region_picks_;
    std::vector<DirectionalLightDesc> directional_lights_;
    std::vector<PointLightDesc> point_lights_;
    std::vector<SpotLightDesc> spot_lights_;
    std::unique_ptr<detail::RenderDevice> device_;
    std::unique_ptr<detail::FramePacingState> pacing_;
    std::unique_ptr<detail::FsrFrameGeneration> frame_generation_;
    std::unique_ptr<detail::FrameResources> frames_;
    std::unique_ptr<TextureLibrary> textures_;
    std::unique_ptr<MaterialLibrary> materials_;
    std::unique_ptr<MaterialPipelines> material_pipelines_;
    std::unique_ptr<MeshLibrary> meshes_;
    std::unique_ptr<ModelLibrary> models_;
    std::unique_ptr<ReflectionProbes> reflection_probes_;
    std::unique_ptr<SceneTerrains> terrains_;
    std::unique_ptr<SceneWaters> waters_;
    std::unique_ptr<PlantPressing> plant_pressing_;
    std::unique_ptr<detail::VegetationSystem> vegetation_;
    std::unique_ptr<TerrainEroder> terrain_eroder_;
    std::unique_ptr<RenderScene> scene_;
};

}
