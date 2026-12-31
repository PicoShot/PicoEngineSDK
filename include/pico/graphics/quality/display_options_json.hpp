#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/display_options.hpp>
#include <pico/window/window_types.hpp>

namespace pico
{

class JsonValue;
class JsonWriter;

[[nodiscard]] bool has_anti_aliasing(const JsonValue& json);
PICO_API void write_anti_aliasing(JsonWriter& json, const AntiAliasingOptions& options);
PICO_API void read_anti_aliasing(const JsonValue& json, AntiAliasingOptions& options);

[[nodiscard]] bool has_upscaling(const JsonValue& json);
void write_upscaling(JsonWriter& json, const UpscalingOptions& options);
void read_upscaling(const JsonValue& json, UpscalingOptions& options);

[[nodiscard]] bool has_frame_generation(const JsonValue& json);
void write_frame_generation(JsonWriter& json, FrameGenerationMode mode);
void read_frame_generation(const JsonValue& json, FrameGenerationMode& mode);

[[nodiscard]] bool has_window_mode(const JsonValue& json);
void write_window_mode(JsonWriter& json, WindowMode mode);
void read_window_mode(const JsonValue& json, WindowMode& mode);

}
