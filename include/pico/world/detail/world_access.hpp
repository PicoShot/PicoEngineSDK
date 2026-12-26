#pragma once

#include <pico/world/detail/prefab_components.hpp>
#include <pico/world/world.hpp>

namespace pico::detail
{

struct WorldAccess
{
    static constexpr entt::entity NEVER_CREATED{entt::entt_traits<entt::entity>::entity_mask - 1};

    [[nodiscard]] static entt::registry& registry(World& world) noexcept { return world.registry_; }
    [[nodiscard]] static bool any_scene_asleep(const World& world) { return world.any_scene_asleep_; }
    [[nodiscard]] static bool is_awake(const World& world, entt::entity entity) { return world.is_awake(entity); }
    [[nodiscard]] static EntityId saved_id(World& world, Entity entity)
    {
        const auto* saved = world.registry_.try_get<SavedIdentity>(entity.handle());
        return saved ? saved->id : EntityId{};
    }
    static void set_saved_id(World& world, Entity entity, EntityId id)
    {
        world.registry_.emplace_or_replace<SavedIdentity>(entity.handle(), id);
    }
    [[nodiscard]] static EntityId make_saved_id(World& world, Entity entity)
    {
        const auto* member = world.registry_.try_get<PrefabMember>(entity.handle());
        if (!member || member->root == entity.handle() || !world.registry_.valid(member->root))
        {
            return EntityId::generate();
        }
        return EntityId::derive(ensure_saved_id(world, {&world, member->root}), member->source);
    }
    [[nodiscard]] static EntityId ensure_saved_id(World& world, Entity entity)
    {
        auto id = saved_id(world, entity);
        if (!id)
        {
            id = make_saved_id(world, entity);
            set_saved_id(world, entity, id);
        }
        return id;
    }
    [[nodiscard]] static Entity entity(World& world, entt::entity handle) noexcept { return {&world, handle}; }
    [[nodiscard]] static Entity missing_entity(World& world) noexcept { return {&world, NEVER_CREATED}; }
    static void move_behind_siblings(World& world, Entity entity)
    {
        const auto parent = entity.parent();
        world.detach(entity.handle());
        world.attach(entity.handle(), parent.handle());
    }
    static void apply_pending_changes(World& world) { world.apply_pending_changes(); }
    static void interpolate_fixed_steps(World& world, JobSystem& jobs)
    {
        world.interpolator_.resolve(world.registry_, jobs);
    }
};

}
