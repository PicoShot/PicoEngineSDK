#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/physics/ball_joint_pose.hpp>
#include <pico/physics/character_ground.hpp>
#include <pico/physics/collider_shapes.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/physics/physics_events.hpp>
#include <pico/physics/physics_queries.hpp>
#include <pico/physics/wheel_motion.hpp>
#include <pico/world/entity.hpp>
#include <pico/world/system.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace pico
{

class JobSystem;
class PhysicsMaterialSource;

namespace detail
{
class PhysicsScene;
}

struct PhysicsDesc
{
    Vec3 gravity{0.0f, -9.81f, 0.0f};
    std::uint32_t substeps = 4;
    std::uint32_t max_workers = 8;
    float min_impact_speed = 1.0f;
    CollisionLayers layers;
};

struct PhysicsStats
{
    std::size_t bodies = 0;
    std::size_t awake_bodies = 0;
    std::size_t contacts = 0;
    std::size_t joints = 0;
};

class PICO_API Physics final : public System
{
public:
    static Physics& add_to(World& world, JobSystem& jobs, const PhysicsDesc& desc = {});

    Physics(World& world, JobSystem& jobs, const PhysicsDesc& desc = {});
    ~Physics() override;

    void update(World& world, float delta_seconds) override;
    void prepare_sleeping_scenes();

    [[nodiscard]] Vec3 gravity() const;
    void set_gravity(const Vec3& gravity);

    [[nodiscard]] const CollisionLayers& layers() const;
    void set_layers(const CollisionLayers& layers);

    void set_materials(PhysicsMaterialSource* materials);

    [[nodiscard]] PhysicsEvents events() const;
    [[nodiscard]] std::span<const Entity> bodies_in(Entity trigger) const;
    [[nodiscard]] bool is_occupied(Entity trigger, Entity ignored = {}) const;

    [[nodiscard]] std::optional<QueryHit> raycast(const Vec3& origin, const Vec3& direction, float max_distance,
                                                  const QueryFilter& filter = {});
    void raycast_all(const Vec3& origin, const Vec3& direction, float max_distance, std::vector<QueryHit>& hits,
                     const QueryFilter& filter = {});

    [[nodiscard]] std::optional<QueryHit> sweep(const BoxShape& shape, const Vec3& direction, float max_distance,
                                                const QueryFilter& filter = {});
    [[nodiscard]] std::optional<QueryHit> sweep(const SphereShape& shape, const Vec3& direction, float max_distance,
                                                const QueryFilter& filter = {});
    [[nodiscard]] std::optional<QueryHit> sweep(const CapsuleShape& shape, const Vec3& direction, float max_distance,
                                                const QueryFilter& filter = {});

    void overlap(const BoxShape& shape, std::vector<Entity>& bodies, const QueryFilter& filter = {});
    void overlap(const SphereShape& shape, std::vector<Entity>& bodies, const QueryFilter& filter = {});
    void overlap(const CapsuleShape& shape, std::vector<Entity>& bodies, const QueryFilter& filter = {});

    [[nodiscard]] bool has_body(Entity entity);
    [[nodiscard]] float mass(Entity entity);
    [[nodiscard]] Vec3 center_of_mass(Entity entity);
    [[nodiscard]] bool is_sleeping(Entity entity);
    void wake(Entity entity);

    [[nodiscard]] Vec3 linear_velocity(Entity entity);
    [[nodiscard]] Vec3 angular_velocity(Entity entity);
    [[nodiscard]] Vec3 velocity_at(Entity entity, const Vec3& world_point);
    void set_linear_velocity(Entity entity, const Vec3& velocity);
    void set_angular_velocity(Entity entity, const Vec3& radians_per_second);

    [[nodiscard]] std::optional<CharacterGround> character_ground(Entity entity);
    [[nodiscard]] std::optional<float> hinge_angle(Entity entity);
    [[nodiscard]] std::optional<float> slider_position(Entity entity);
    [[nodiscard]] std::optional<BallJointPose> ball_joint_pose(Entity entity);

    void set_wheel_controls(Entity entity, const WheelControls& controls);
    [[nodiscard]] std::optional<WheelMotion> wheel_motion(Entity entity);

    void add_force(Entity entity, const Vec3& force);
    void add_force_at(Entity entity, const Vec3& force, const Vec3& world_point);
    void add_torque(Entity entity, const Vec3& torque);
    void add_impulse(Entity entity, const Vec3& impulse);
    void add_impulse_at(Entity entity, const Vec3& impulse, const Vec3& world_point);
    void add_angular_impulse(Entity entity, const Vec3& impulse);

    [[nodiscard]] PhysicsStats stats() const;

private:
    std::unique_ptr<detail::PhysicsScene> scene_;
};

}
