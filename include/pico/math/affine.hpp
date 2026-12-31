#pragma once

#include <pico/math/types.hpp>

#include <glm/geometric.hpp>

#include <optional>

namespace pico
{

[[nodiscard]] inline Mat4 multiply_affine(const Mat4& parent, const Mat4& local) noexcept
{
    return {parent[0] * local[0].x + parent[1] * local[0].y + parent[2] * local[0].z,
            parent[0] * local[1].x + parent[1] * local[1].y + parent[2] * local[1].z,
            parent[0] * local[2].x + parent[1] * local[2].y + parent[2] * local[2].z,
            parent[0] * local[3].x + parent[1] * local[3].y + parent[2] * local[3].z + parent[3]};
}

[[nodiscard]] inline Vec3 transform_point(const Mat4& matrix, const Vec3& point) noexcept
{
    return Vec3(matrix * Vec4(point, 1.0f));
}

[[nodiscard]] inline Vec3 forward_axis(const Mat4& matrix) noexcept
{
    return glm::normalize(Vec3(matrix[2]));
}

[[nodiscard]] inline std::optional<Vec3> inverse_transform_point(const Mat4& matrix, const Vec3& point) noexcept
{
    const Vec3 x(matrix[0]);
    const Vec3 y(matrix[1]);
    const Vec3 z(matrix[2]);
    const Vec3 across_x = glm::cross(y, z);
    const float volume = glm::dot(x, across_x);
    if (volume == 0.0f)
    {
        return std::nullopt;
    }
    const Vec3 offset = point - Vec3(matrix[3]);
    return Vec3(glm::dot(across_x, offset), glm::dot(glm::cross(z, x), offset), glm::dot(glm::cross(x, y), offset)) /
           volume;
}

}
