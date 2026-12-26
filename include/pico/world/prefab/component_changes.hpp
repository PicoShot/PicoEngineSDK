#pragma once

#include <pico/core/result.hpp>
#include <pico/serialization/json/json_writer.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/prefab/placed_copy.hpp>
#include <pico/world/prefab/prefab.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>

#include <cstddef>
#include <optional>
#include <string>

namespace pico::detail
{

class ComponentComparison
{
public:
    ComponentComparison(const PlacedCopy& copy, const Prefab& prefab, const SceneBlueprint::Node& node,
                        const SceneBlueprint::Component& component) noexcept
        : copy_(copy), prefab_(prefab), node_(node), component_(component)
    {
    }

    [[nodiscard]] Result<std::optional<std::string>> find_changes(const void* current,
                                                                  const MissingComponents* missing) const;

private:
    [[nodiscard]] bool is_same(const reflect::FieldInfo& field, const void* base, const void* current) const;
    [[nodiscard]] bool is_same_object(const reflect::TypeInfo& type, const void* base, const void* current) const;
    [[nodiscard]] bool is_same_link(const void* base, const Entity& current) const;
    [[nodiscard]] bool is_same_missing_field(const MissingField& field) const;
    [[nodiscard]] std::optional<EntityId> find_link(const void* base) const;
    [[nodiscard]] Result<bool> write_changes(JsonWriter& json, const reflect::TypeInfo& type, const void* base,
                                             const void* current) const;

    const PlacedCopy& copy_;
    const Prefab& prefab_;
    const SceneBlueprint::Node& node_;
    const SceneBlueprint::Component& component_;
};

}
