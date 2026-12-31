#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/outline.hpp>
#include <pico/math/coordinate_system.hpp>
#include <pico/math/pose.hpp>
#include <pico/math/types.hpp>
#include <pico/world/detail/component_access.hpp>
#include <pico/world/scene_id.hpp>

#include <entt/entity/entity.hpp>

#include <string_view>

namespace pico
{

class World;

namespace detail
{
struct WorldAccess;
}

class PICO_API Entity
{
public:
    Entity() = default;

    [[nodiscard]] bool valid() const noexcept;
    explicit operator bool() const noexcept { return valid(); }
    bool operator==(const Entity&) const = default;
    [[nodiscard]] bool is_missing() const noexcept { return handle_ != entt::null && !valid(); }

    [[nodiscard]] World& world() const noexcept { return *world_; }
    [[nodiscard]] entt::entity handle() const noexcept { return handle_; }

    template <class T, class... Args> detail::access<T>& add(Args&&... args);
    template <class T> [[nodiscard]] detail::access<T>& get();
    template <class T> [[nodiscard]] const T& get() const;
    template <class T> [[nodiscard]] detail::access<T>* try_get();
    template <class T> [[nodiscard]] const T* try_get() const;
    template <class T> [[nodiscard]] bool has() const;
    template <class T> void remove();
    template <class T, class Edit> void patch(Edit&& edit);
    template <class T> void replace(T value);

    [[nodiscard]] std::string_view name() const;

    [[nodiscard]] bool enabled() const noexcept;
    [[nodiscard]] bool enabled_in_hierarchy() const noexcept;
    void set_enabled(bool enabled);

    [[nodiscard]] OutlineStyle outline() const noexcept;
    void set_outline(OutlineStyle style);

    [[nodiscard]] const Transform& transform() const;
    void set_transform(const Transform& transform);
    void set_position(const Vec3& position);
    void set_rotation(const Quat& rotation);
    void set_scale(const Vec3& scale);

    [[nodiscard]] Pose world_pose() const;
    [[nodiscard]] Vec3 world_position() const;
    [[nodiscard]] Quat world_rotation() const;
    [[nodiscard]] Vec3 forward() const { return Pose{.rotation = world_rotation()}.forward(); }
    [[nodiscard]] Vec3 right() const { return Pose{.rotation = world_rotation()}.right(); }
    [[nodiscard]] Vec3 up() const { return Pose{.rotation = world_rotation()}.up(); }
    void set_world_position(const Vec3& position);
    void set_world_rotation(const Quat& rotation);
    void set_world_pose(const Vec3& position, const Quat& rotation);
    void move_by(const Vec3& offset);
    void rotate_by(const Quat& rotation);
    void look_at(const Vec3& target, const Vec3& up = WORLD_UP);

    void reset_interpolation();
    [[nodiscard]] Pose interpolated_pose() const;
    [[nodiscard]] const Mat4& world_matrix() const;
    [[nodiscard]] Mat4 interpolated_world_matrix() const;

    [[nodiscard]] Entity parent() const;
    [[nodiscard]] bool has_children() const;
    void set_parent(Entity parent, bool keep_world_transform = true);
    template <class Visit> void for_each_child(Visit&& visit) const;
    [[nodiscard]] Entity find_child(std::string_view name) const;
    template <class T> [[nodiscard]] Entity find_in_children() const;
    template <class T> [[nodiscard]] Entity find_in_parents() const;

    [[nodiscard]] SceneId scene() const;
    void move_to_scene(SceneId scene);
    [[nodiscard]] bool awake() const;

    void destroy();
    void destroy_after(float seconds);

private:
    friend class World;
    friend struct detail::WorldAccess;
    template <class Match> [[nodiscard]] Entity find_below(Match&& matches) const;
    Entity(World* world, entt::entity handle) noexcept : world_(world), handle_(handle) {}

    World* world_ = nullptr;
    entt::entity handle_ = entt::null;
};

}
