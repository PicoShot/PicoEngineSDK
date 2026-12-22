#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>
#include <pico/world/components.hpp>

#include <entt/entity/entity.hpp>

#include <string_view>
#include <type_traits>

namespace pico
{

class World;

namespace detail
{
template <class T> inline constexpr bool engine_managed = false;
template <> inline constexpr bool engine_managed<Transform> = true;

template <class T> inline constexpr bool change_tracked = false;
template <> inline constexpr bool change_tracked<MeshRenderer> = true;
template <> inline constexpr bool change_tracked<MaterialOverride> = true;
template <> inline constexpr bool change_tracked<RigidBody> = true;
template <> inline constexpr bool change_tracked<BoxCollider> = true;
template <> inline constexpr bool change_tracked<SphereCollider> = true;
template <> inline constexpr bool change_tracked<CapsuleCollider> = true;

template <class T> inline constexpr bool read_only = engine_managed<T> || change_tracked<T>;
template <class T> using access = std::conditional_t<read_only<T>, const T, T>;
}

class PICO_API Entity
{
public:
    Entity() = default;

    [[nodiscard]] bool valid() const noexcept;
    explicit operator bool() const noexcept { return valid(); }
    bool operator==(const Entity&) const = default;

    [[nodiscard]] World& world() const noexcept { return *world_; }
    [[nodiscard]] entt::entity handle() const noexcept { return handle_; }

    template <class T, class... Args> detail::access<T>& add(Args&&... args);
    template <class T> [[nodiscard]] T& get();
    template <class T> [[nodiscard]] const T& get() const;
    template <class T> [[nodiscard]] T* try_get();
    template <class T> [[nodiscard]] bool has() const;
    template <class T> void remove();
    template <class T, class Edit> void patch(Edit&& edit);
    template <class T> void replace(T value);

    [[nodiscard]] std::string_view name() const;

    [[nodiscard]] bool enabled() const noexcept;
    [[nodiscard]] bool enabled_in_hierarchy() const noexcept;
    void set_enabled(bool enabled);

    [[nodiscard]] bool outlined() const noexcept;
    void set_outlined(bool outlined);

    [[nodiscard]] const Transform& transform() const;
    void set_transform(const Transform& transform);
    void set_position(const Vec3& position);
    void set_rotation(const Quat& rotation);
    void set_scale(const Vec3& scale);
    void set_world_pose(const Vec3& position, const Quat& rotation);
    void reset_interpolation();
    [[nodiscard]] const Mat4& world_matrix() const;
    [[nodiscard]] Mat4 interpolated_world_matrix() const;

    [[nodiscard]] Entity parent() const;
    [[nodiscard]] bool has_children() const;
    void set_parent(Entity parent, bool keep_world_transform = true);
    template <class Visit> void for_each_child(Visit&& visit) const;

    void destroy();

private:
    friend class World;
    Entity(World* world, entt::entity handle) noexcept : world_(world), handle_(handle) {}

    World* world_ = nullptr;
    entt::entity handle_ = entt::null;
};

}
