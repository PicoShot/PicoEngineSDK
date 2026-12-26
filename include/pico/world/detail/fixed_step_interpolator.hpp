#pragma once

#include <pico/core/api.hpp>
#include <pico/math/pose.hpp>
#include <pico/math/types.hpp>
#include <pico/world/components/core/transform.hpp>
#include <pico/world/entity.hpp>

#include <entt/entity/registry.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pico
{
class JobSystem;
}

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
    std::uint64_t resolved_at = 0;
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

    void resolve(entt::registry& registry, JobSystem& jobs);
    [[nodiscard]] Mat4 interpolated_world_matrix(const entt::registry& registry, entt::entity entity) const;
    [[nodiscard]] Pose interpolated_world_pose(const entt::registry& registry, entt::entity entity) const;

private:
    void collect_moving(entt::registry& registry);
    void collect_subtree(entt::registry& registry, entt::entity root);
    void remove_settled(entt::registry& registry);
    void compute_matrices(entt::registry& registry, JobSystem& jobs) const;
    [[nodiscard]] Transform interpolated_local_transform(const entt::registry& registry, entt::entity entity) const;

    std::vector<entt::entity> moving_;
    std::vector<std::size_t> subtree_starts_;
    std::vector<entt::entity> scratch_;
    std::uint64_t resolve_count_ = 0;
    float blend_ = 1.0f;
    bool stepping_ = false;
};

[[nodiscard]] PICO_API const Mat4& rendered_world_matrix(const entt::registry& registry, entt::entity entity);

}
