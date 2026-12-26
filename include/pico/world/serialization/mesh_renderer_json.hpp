#pragma once

#include <pico/core/result.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/serialization/json/json_reader.hpp>
#include <pico/serialization/json/json_writer.hpp>
#include <pico/world/serialization/mesh_renderer_reference.hpp>

namespace pico::detail
{

struct MeshRendererRecord
{
    MeshRendererReference reference;
    bool enabled = true;
    RenderLayer layer{};

    bool operator==(const MeshRendererRecord&) const = default;
};

void write_mesh_renderer(JsonWriter& json, const MeshRendererRecord& record);
void write_mesh_renderer_changes(JsonWriter& json, const MeshRendererRecord& base, const MeshRendererRecord& changed);
[[nodiscard]] Result<MeshRendererRecord> read_mesh_renderer(const JsonObject& json, MeshRendererRecord base = {});

}
