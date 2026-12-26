#pragma once

#include <pico/graphics/render_layers.hpp>
#include <pico/serialization/json/json_reader.hpp>
#include <pico/serialization/json/json_writer.hpp>

#include <string_view>

namespace pico
{

void write_render_layers(JsonWriter& json, std::string_view name, const RenderLayers& layers);
void read_render_layers(const JsonValue& json, RenderLayers& layers);

}
