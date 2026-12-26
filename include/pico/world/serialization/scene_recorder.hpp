#pragma once

#include <pico/core/api.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/entity_id.hpp>
#include <pico/world/scene_id.hpp>
#include <pico/world/serialization/scene_memory.hpp>

#include <vector>

namespace pico
{

class ComponentRegistry;
struct ComponentInfo;
class World;

struct RecordedEntity
{
    EntityId id;
    Entity entity;
    Entity parent;
};

class PICO_API SceneRecorder
{
public:
    SceneRecorder() = default;
    explicit SceneRecorder(std::vector<RecordedEntity> entities) noexcept : entities_(std::move(entities)) {}
    [[nodiscard]] static SceneRecorder of_open_scene(World& world, SceneId scene, const ComponentRegistry& components);

    [[nodiscard]] bool empty() const noexcept { return entities_.empty(); }
    [[nodiscard]] SceneMemory record(World& world, SceneId scene, const ComponentRegistry& components,
                                     const SceneMemory* earlier) const;

private:
    std::vector<RecordedEntity> entities_;
};

[[nodiscard]] PICO_API bool is_remembered(const ComponentInfo& component);

}
