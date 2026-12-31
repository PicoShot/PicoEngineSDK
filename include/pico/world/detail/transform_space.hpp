#pragma once

#include <pico/math/pose.hpp>
#include <pico/world/components/core/transform.hpp>

namespace pico::detail
{

[[nodiscard]] inline Vec3 point_in_parent(const Transform& parent, const Vec3& child) noexcept
{
    return parent.position + parent.rotation * (parent.scale * child);
}

[[nodiscard]] inline Pose pose_in_parent(const Transform& parent, const Pose& child) noexcept
{
    return {.position = point_in_parent(parent, child.position), .rotation = parent.rotation * child.rotation};
}

}
