#pragma once

#include <pico/core/api.hpp>
#include <pico/world/detail/prefab_components.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/prefab/prefab.hpp>

#include <optional>
#include <vector>

namespace pico
{

class PICO_API PrefabLinks
{
public:
    [[nodiscard]] static PrefabLinks of(Entity root);
    void restore() const;

private:
    struct Link
    {
        Entity entity;
        EntityId id;
        std::optional<detail::PrefabInstance> instance;
        std::optional<detail::PrefabMember> member;
    };

    std::vector<Link> links_;
};

PICO_API void link_to_prefab(Entity root, AssetId prefab);
PICO_API void link_to_copy(Entity added, Entity root);
PICO_API void unlink_from_prefab(Entity root, const Prefab* prefab);
PICO_API void turn_into_prefab_content(Entity root, const Prefab& prefab);

}
