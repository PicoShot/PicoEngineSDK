#pragma once

#include <pico/core/api.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/prefab/placed_copy.hpp>
#include <pico/world/prefab/prefab_changes.hpp>

#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class ComponentRegistry;

enum class PrefabChangeKind : std::uint8_t
{
    ENABLED,
    COMPONENT,
    ADDED_COMPONENT,
    REMOVED_COMPONENT,
    ADDED_ENTITY,
    REMOVED_ENTITY,
};

struct PrefabChange
{
    PrefabChangeKind kind = PrefabChangeKind::ENABLED;
    EntityId entity;
    std::string component;
    std::string field;

    bool operator==(const PrefabChange&) const = default;
};

[[nodiscard]] PICO_API std::vector<PrefabChange> list_changes(const PrefabChanges& changes, const PlacedCopy& copy);
[[nodiscard]] PICO_API std::vector<std::string> list_changed_fields(const ComponentChange& change);
[[nodiscard]] PICO_API PrefabChanges select_changes(const PrefabChanges& changes, std::span<const PrefabChange> chosen);
[[nodiscard]] PICO_API PrefabChanges drop_changes(const PrefabChanges& changes, std::span<const PrefabChange> chosen);
[[nodiscard]] PICO_API PrefabChanges drop_missing_links(const PrefabChanges& changes,
                                                        const ComponentRegistry& registry);

}
