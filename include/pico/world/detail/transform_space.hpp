#pragma once

#include <pico/math/pose.hpp>
#include <pico/world/components/core/transform.hpp>

namespace pico::detail
{

[[nodiscard]] inline Pose pose_in_parent(const Transform& parent, const Pose& child) noexcept
{
    return {.position = parent.position + parent.rotation * (parent.scale * child.position),
            .rotation = parent.rotation * child.rotation};
}

}
