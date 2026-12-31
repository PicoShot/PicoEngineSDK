#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/reflection/type_info.hpp>
#include <pico/serialization/json/json_reader.hpp>
#include <pico/serialization/json/json_writer.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <span>
#include <string>
#include <vector>

namespace pico::detail
{

struct UnreadField
{
    std::string name;
    std::string json;
};

struct UnreadLink
{
    Entity* field = nullptr;
    EntityId target;
    bool cleared = false;
};

void replace_links(std::vector<SceneBlueprint::Link>& links, const ComponentInfo& component, const void* value,
                   std::span<const UnreadLink> unread);

[[nodiscard]] bool is_missing_link(const JsonValue& saved);
[[nodiscard]] Result<> write_field(JsonWriter& json, const reflect::FieldInfo& field, const void* object);
[[nodiscard]] PICO_API Result<> write_fields(JsonWriter& json, const reflect::TypeInfo& type, const void* value);
[[nodiscard]] PICO_API Result<> read_fields(const reflect::TypeInfo& type, void* value, const JsonValue& json,
                                            std::vector<UnreadField>* unread = nullptr,
                                            std::vector<UnreadLink>* links = nullptr);

}
