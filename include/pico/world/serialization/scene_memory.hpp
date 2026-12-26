#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/world/components/core/transform.hpp>
#include <pico/world/entity_id.hpp>

#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace pico
{

class ComponentRegistry;
struct SceneBlueprint;

struct ComponentMemory
{
    std::string name;
    std::optional<std::string> json;

    bool operator==(const ComponentMemory&) const = default;
};

struct EntityMemory
{
    bool enabled = true;
    bool detached = false;
    bool transform_remembered = false;
    std::optional<Transform> transform;
    std::vector<ComponentMemory> components;
};

struct SceneMemory
{
    std::set<EntityId> gone;
    std::map<EntityId, EntityMemory> entities;
};

class PICO_API SceneMemories
{
public:
    [[nodiscard]] std::shared_ptr<const SceneMemory> find(AssetId scene) const;
    void store(AssetId scene, SceneMemory memory);
    bool forget(AssetId scene) { return scenes_.erase(scene) != 0; }
    void clear() noexcept { scenes_.clear(); }
    [[nodiscard]] bool empty() const noexcept { return scenes_.empty(); }

private:
    std::map<AssetId, std::shared_ptr<const SceneMemory>> scenes_;
};

PICO_API void apply_memory(SceneBlueprint& blueprint, const SceneMemory& memory, const ComponentRegistry& components);

}
