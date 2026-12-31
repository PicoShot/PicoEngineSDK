#pragma once

#include <pico/math/aabb.hpp>
#include <pico/math/types.hpp>

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>

#include <array>

namespace pico::detail
{

class Frustum
{
public:
    Frustum() = default;
    explicit Frustum(const Mat4& view_projection) noexcept
    {
        const Mat4 rows = glm::transpose(view_projection);
        planes_ = {rows[3] + rows[0], rows[3] - rows[0], rows[3] + rows[1],
                   rows[3] - rows[1], rows[2],           rows[3] - rows[2]};
        for (auto& plane : planes_)
        {
            const float length = glm::length(Vec3(plane));
            plane = length > 0.0f ? plane / length : Vec4(0.0f);
        }
    }

    [[nodiscard]] bool touches(const Vec4& sphere) const noexcept
    {
        const Vec4 center(Vec3(sphere), 1.0f);
        for (const auto& plane : planes_)
        {
            if (glm::dot(plane, center) < -sphere.w)
            {
                return false;
            }
        }
        return true;
    }

    [[nodiscard]] bool touches(const Aabb& box) const noexcept
    {
        const Vec4 center((box.min + box.max) * 0.5f, 1.0f);
        const Vec3 reach = (box.max - box.min) * 0.5f;
        for (const auto& plane : planes_)
        {
            if (glm::dot(plane, center) < -glm::dot(glm::abs(Vec3(plane)), reach))
            {
                return false;
            }
        }
        return true;
    }

private:
    std::array<Vec4, 6> planes_{};
};

}
