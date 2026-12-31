#pragma once

#include <pico/math/types.hpp>

#include <glm/ext/matrix_float3x4.hpp>
#include <glm/matrix.hpp>

namespace pico::detail
{

struct GpuTransform
{
    glm::mat3x4 rows{1.0f};
    bool operator==(const GpuTransform&) const = default;
};

[[nodiscard]] inline GpuTransform pack_transform(const Mat4& matrix) noexcept
{
    return {.rows = glm::mat3x4(glm::transpose(matrix))};
}

[[nodiscard]] inline Mat4 unpack_transform(const GpuTransform& transform) noexcept
{
    return glm::transpose(Mat4(transform.rows));
}

static_assert(sizeof(GpuTransform) == 48);

}
