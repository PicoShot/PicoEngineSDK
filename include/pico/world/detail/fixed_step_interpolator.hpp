#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/world/components/core/transform.hpp>
#include <pico/world/entity.hpp>

#include <entt/entity/registry.hpp>

#include <vector>

namespace pico::detail
{

struct FixedStepMotion
{
    Transform previous;
    bool moved_this_step = false;
};

struct SpawnedInFixedStep
{
};

struct InterpolatedWorldTransform
{
    Mat4 matrix{1.0f};
};

template <> inline constexpr bool engine_managed<FixedStepMotion> = true;
template <> inline constexpr bool engine_managed<SpawnedInFixedStep> = true;
template <> inline constexpr bool engine_managed<InterpolatedWorldTransform> = true;

class PICO_API FixedStepInterpolator
{
public:
    void begin_step(entt::registry& registry);
    void end_step(entt::registry& registry);
    [[nodiscard]] bool stepping() const noexcept { return stepping_; }

    void set_blend(float blend) noexcept;
    void show_latest_step() noexcept { blend_ = 1.0f; }

    void record_spawn(entt::registry& registry, entt::entity entity) const;
    void record_write(entt::registry& registry, entt::entity entity, const Transform& next) const;
    void snap(entt::registry& registry, entt::entity entity) const;

    void resolve(entt::registry& registry);
    [[nodiscard]] Mat4 interpolated_world_matrix(const entt::registry& registry, entt::entity entity) const;

private:
    void resolve_subtree(entt::registry& registry, entt::entity root);
    [[nodiscard]] Transform interpolated_local_transform(const entt::registry& registry, entt::entity entity) const;

    std::vector<entt::entity> traversal_;
    float blend_ = 1.0f;
    bool stepping_ = false;
};

[[nodiscard]] PICO_API const Mat4& rendered_world_matrix(const entt::registry& registry, entt::entity entity);

}
