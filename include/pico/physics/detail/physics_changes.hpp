#pragma once

#include <entt/entity/registry.hpp>

#include <vector>

namespace pico::detail
{

class PhysicsChanges
{
public:
    explicit PhysicsChanges(entt::registry& registry);
    ~PhysicsChanges();

    PhysicsChanges(const PhysicsChanges&) = delete;
    PhysicsChanges& operator=(const PhysicsChanges&) = delete;

    [[nodiscard]] bool empty() const noexcept
    {
        return restructured_.empty() && adjusted_.empty() && mesh_changed_.empty();
    }
    void mark_restructured(entt::entity entity) { mark(restructured_, entity); }

    void take_restructured(std::vector<entt::entity>& entities);
    void take_adjusted(std::vector<entt::entity>& bodies);
    void take_mesh_changed(std::vector<entt::entity>& colliders);

private:
    void on_restructured(entt::registry& registry, entt::entity entity);
    void on_adjusted(entt::registry& registry, entt::entity entity);
    void on_mesh_changed(entt::registry& registry, entt::entity entity);
    void on_wheel_updated(entt::registry& registry, entt::entity entity);
    void on_reparented(entt::registry& registry, entt::entity entity);
    void on_moved_to_scene(entt::registry& registry, entt::entity entity);
    void mark(std::vector<entt::entity>& marked, entt::entity entity);
    void remove_duplicates(std::vector<entt::entity>& marked) const;
    void add_descendants(std::vector<entt::entity>& entities) const;

    entt::registry& registry_;
    std::vector<entt::entity> restructured_;
    std::vector<entt::entity> adjusted_;
    std::vector<entt::entity> mesh_changed_;
};

}
