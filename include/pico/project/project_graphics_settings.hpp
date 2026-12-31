#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/display_options.hpp>
#include <pico/graphics/quality/graphics_quality.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/window/window_types.hpp>

namespace pico
{

class Renderer;

inline constexpr int MIN_TEXTURE_MEMORY_PERCENT = 10;
inline constexpr int MAX_TEXTURE_MEMORY_PERCENT = 100;

struct ProjectGraphicsSettings
{
    GraphicsQuality quality;
    RenderLayers render_layers;
    WindowMode window_mode = WindowMode::WINDOWED;
    bool vsync = true;
    bool low_latency = false;
    bool occlusion_culling = true;
    bool include_fsr = false;
    UpscalingOptions upscaling;
    FrameGenerationMode frame_generation = FrameGenerationMode::OFF;
    bool lod_enabled = true;
    float lod_pixel_error = 1.5f;
    int texture_memory_percent = MAX_TEXTURE_MEMORY_PERCENT;

    bool operator==(const ProjectGraphicsSettings&) const = default;
};

PICO_API void apply_project_graphics_settings(Renderer& renderer, const ProjectGraphicsSettings& graphics);

}
