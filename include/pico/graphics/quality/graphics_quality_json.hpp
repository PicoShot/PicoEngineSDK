#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/quality/graphics_quality.hpp>

#include <string_view>

namespace pico
{

class JsonValue;
class JsonWriter;

PICO_API void write_graphics_quality(JsonWriter& json, std::string_view name, const GraphicsQuality& quality);
PICO_API void read_graphics_quality(const JsonValue& json, GraphicsQuality& quality);

}
