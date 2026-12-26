#pragma once

#include <pico/math/types.hpp>

#include <glm/geometric.hpp>

#include <array>

namespace pico::detail
{

[[nodiscard]] inline bool sphere_in_frustum(const Mat4& view_projection, const Vec4& sphere) noexcept
{
    const auto row = [&](int i)
    { return Vec4(view_projection[0][i], view_projection[1][i], view_projection[2][i], view_projection[3][i]); };
    const Vec4 r0 = row(0);
    const Vec4 r1 = row(1);
    const Vec4 r2 = row(2);
    const Vec4 r3 = row(3);
    const std::array<Vec4, 6> planes{r3 + r0, r3 - r0, r3 + r1, r3 - r1, r2, r3 - r2};
    for (const Vec4& plane : planes)
    {
        const float length = glm::length(Vec3(plane));
        if (length > 0.0f && (glm::dot(Vec3(plane), Vec3(sphere)) + plane.w) / length < -sphere.w)
        {
            return false;
        }
    }
    return true;
}

}
