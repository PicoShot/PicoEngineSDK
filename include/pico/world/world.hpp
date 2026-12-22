#pragma once

#include <pico/core/api.hpp>
#include <pico/core/assert.hpp>
#include <pico/world/components.hpp>
#include <pico/world/detail/fixed_step_interpolator.hpp>
#include <pico/world/detail/world_components.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/system.hpp>
#include <pico/profiling/zone_site_registry.hpp>

#include <entt/core/type_info.hpp>
#include <entt/entity/registry.hpp>

#include <array>
#include <cstddef>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace pico
{

namespace detail
{
struct WorldAccess;
}

struct WorldDesc
{
    float fixed_delta_seconds = 1.0f / 60.0f;
    std::uint32_t max_fixed_steps = 4;
};

class PICO_API World
{
public:
    explicit World(const WorldDesc& desc = {});
    ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    Entity create_entity(std::string_view name = {});
    Entity restore_entity(entt::entity handle);
    void destroy(Entity entity);
    [[nodiscard]] Entity find(std::string_view name);
    [[nodiscard]] Entity from_handle(entt::entity handle) noexcept;
    [[nodiscard]] std::size_t entity_count() const noexcept;
    [[nodiscard]] std::uint64_t hierarchy_revision() const noexcept { return hierarchy_revision_; }
    void clear();
    void remove_scene_systems();

    template <class... Components, class Visit> void each(Visit&& visit);

    template <class T, class... Args> T& add_system(SystemPhase phase, Args&&... args);
    template <class T, class... Args> T& add_persistent_system(SystemPhase phase, Args&&... args);

    [[nodiscard]] float fixed_delta_seconds() const noexcept { return desc_.fixed_delta_seconds; }
    void update(float delta_seconds);
    void step_once();
    void maintenance_update();
    void pre_render();
    void update_transforms();

private:
    friend class Entity;
    friend struct detail::WorldAccess;

    template <class T> using view_type = detail::access<T>;

    struct ScheduledSystem
    {
        std::unique_ptr<System> system;
        const profiler::ZoneSite* zone_site;
    };

    struct PhaseSystems
    {
        std::vector<ScheduledSystem> persistent;
        std::vector<ScheduledSystem> scene;
    };

    template <class T, class... Args> static T& schedule_system(std::vector<ScheduledSystem>& systems, Args&&... args);

    Entity initialize_entity(entt::entity handle, std::string_view name);
    void run_fixed_step();
    void run_frame_phases(float delta_seconds);
    void run_phase(SystemPhase phase, float delta_seconds);
    void run_systems(const std::vector<ScheduledSystem>& systems, float delta_seconds);
    void apply_pending_changes();
    void write_transform(entt::entity entity, const Transform& transform);
    void flush_destroyed();
    void detach(entt::entity entity);
    void attach(entt::entity entity, entt::entity parent);
    void mark_dirty(entt::entity entity);
    void propagate_enabled(entt::entity root);

    entt::registry registry_;
    WorldDesc desc_;
    float accumulator_ = 0.0f;
    float last_delta_ = 0.0f;
    std::uint64_t hierarchy_revision_ = 0;
    detail::FixedStepInterpolator interpolator_;
    std::array<PhaseSystems, SYSTEM_PHASE_COUNT> systems_;
    std::vector<entt::entity> scratch_;
    std::vector<entt::entity> stack_;
};

template <class... Components, class Visit> void World::each(Visit&& visit)
{
    registry_.view<view_type<Components>...>().each([&](entt::entity entity, auto&... components)
                                                    { visit(Entity(this, entity), components...); });
}

template <class T, class... Args> T& World::add_system(SystemPhase phase, Args&&... args)
{
    return schedule_system<T>(systems_[static_cast<std::size_t>(phase)].scene, std::forward<Args>(args)...);
}

template <class T, class... Args> T& World::add_persistent_system(SystemPhase phase, Args&&... args)
{
    return schedule_system<T>(systems_[static_cast<std::size_t>(phase)].persistent, std::forward<Args>(args)...);
}

template <class T, class... Args> T& World::schedule_system(std::vector<ScheduledSystem>& systems, Args&&... args)
{
    static_assert(std::is_base_of_v<System, T>, "Systems derive from pico::System");
    auto system = std::make_unique<T>(std::forward<Args>(args)...);
    auto& result = *system;
    systems.push_back({std::move(system),
                       &profiler::permanent_zone_site(profiler::unqualified_type_name(entt::type_name<T>::value()))});
    return result;
}

template <class T, class... Args> detail::access<T>& Entity::add(Args&&... args)
{
    static_assert(!detail::engine_managed<T>, "This component is managed by the engine");
    PICO_ASSERT(valid() && !has<T>(), "Entity is invalid or already has this component");
    return world_->registry_.emplace<T>(handle_, std::forward<Args>(args)...);
}

template <class T> T& Entity::get()
{
    static_assert(!detail::engine_managed<T>, "Use the const overload or the Entity setters");
    static_assert(!detail::change_tracked<T>, "Use the const overload, or patch() to change it");
    PICO_ASSERT(has<T>(), "Entity does not have this component");
    return world_->registry_.get<T>(handle_);
}

template <class T> const T& Entity::get() const
{
    PICO_ASSERT(has<T>(), "Entity does not have this component");
    return std::as_const(world_->registry_).get<T>(handle_);
}

template <class T> T* Entity::try_get()
{
    static_assert(!detail::read_only<T>, "Use the const get(), or the Entity setters or patch() to change it");
    return valid() ? world_->registry_.try_get<T>(handle_) : nullptr;
}

template <class T> bool Entity::has() const
{
    return valid() && world_->registry_.all_of<T>(handle_);
}

template <class T> void Entity::remove()
{
    static_assert(!detail::engine_managed<T>, "This component is managed by the engine");
    if (valid())
    {
        world_->registry_.remove<T>(handle_);
    }
}

template <class T, class Edit> void Entity::patch(Edit&& edit)
{
    static_assert(!detail::engine_managed<T>, "Use the Entity setters to change engine-managed components");
    PICO_ASSERT(has<T>(), "Entity does not have this component");
    world_->registry_.patch<T>(handle_, std::forward<Edit>(edit));
}

template <class T> void Entity::replace(T value)
{
    static_assert(!detail::engine_managed<T>, "Use the Entity setters to change engine-managed components");
    PICO_ASSERT(has<T>(), "Entity does not have this component");
    world_->registry_.replace<T>(handle_, std::move(value));
}

template <class Visit> void Entity::for_each_child(Visit&& visit) const
{
    auto child = world_->registry_.get<detail::Hierarchy>(handle_).first_child;
    while (child != entt::null)
    {
        const auto next = world_->registry_.get<detail::Hierarchy>(child).next_sibling;
        visit(Entity(world_, child));
        child = next;
    }
}

}
