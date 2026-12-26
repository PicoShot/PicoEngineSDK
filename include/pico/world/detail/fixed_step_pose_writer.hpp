#pragma once

#include <pico/math/types.hpp>
#include <pico/world/components/core/transform.hpp>
#include <pico/world/detail/fixed_step_interpolator.hpp>
#include <pico/world/detail/world_components.hpp>

#include <entt/entity/registry.hpp>

namespace pico::detail
{

class FixedStepPoseWriter
{
public:
    explicit FixedStepPoseWriter(entt::registry& registry);

    [[nodiscard]] bool try_write(entt::entity entity, const Vec3& position, const Quat& rotation) const;
    void announce_written(entt::entity entity) const;

private:
    template <class Component> using Storage = entt::storage_for_t<Component>;

    const Storage<Hierarchy>& hierarchies_;
    Storage<Transform>& transforms_;
    Storage<WorldTransform>& world_transforms_;
    Storage<FixedStepMotion>& motions_;
    Storage<TransformChanged>& changed_;
};

}
