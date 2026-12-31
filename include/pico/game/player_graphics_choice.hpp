#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/quality/display_options.hpp>
#include <pico/graphics/quality/graphics_quality.hpp>
#include <pico/window/window_types.hpp>

#include <optional>
#include <string_view>

namespace pico
{

class FileSystem;
struct ProjectGraphicsSettings;

struct PlayerGraphicsChoice
{
    std::optional<GraphicsQuality> quality;
    std::optional<AntiAliasingOptions> anti_aliasing;
    std::optional<UpscalingOptions> upscaling;
    std::optional<FrameGenerationMode> frame_generation;
    std::optional<WindowMode> window_mode;
    std::optional<bool> vsync;
    std::optional<bool> low_latency;

    bool operator==(const PlayerGraphicsChoice&) const = default;
};

[[nodiscard]] PICO_API Result<PlayerGraphicsChoice> load_graphics_choice(const FileSystem& files, std::string_view path,
                                                                         const ProjectGraphicsSettings& project);
[[nodiscard]] PICO_API Result<> save_graphics_choice(FileSystem& files, std::string_view path,
                                                     const PlayerGraphicsChoice& choice);

}
